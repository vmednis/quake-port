/*
Copyright (C) 1996-1997 Id Software, Inc.

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/
// vid_null.c -- null video driver to aid porting efforts

#include "quakedef.h"
#include <SDL3/SDL.h>

#include "d_local.h"

viddef_t vid; // global video state

#define BASEWIDTH 320
#define BASEHEIGHT 200

SDL_Window *vid_window = NULL;
SDL_Surface *vid_surface = NULL;
SDL_Palette *vid_palette = NULL;

int vid_scale_prev = -1;
cvar_t vid_scale = {"vid_scale", "2", true};

short zbuffer[BASEWIDTH * BASEHEIGHT];
byte surfcache[256 * 1024];

unsigned short d_8to16table[256];
unsigned d_8to24table[256];

void VID_SetPalette(unsigned char *q_palette) {
  SDL_Color colors[256];
  for (unsigned int i = 0; i < 256; i++) {
    colors[i].r = q_palette[i * 3 + 0];
    colors[i].g = q_palette[i * 3 + 1];
    colors[i].b = q_palette[i * 3 + 2];
    colors[i].a = 255;
  }

  SDL_SetPaletteColors(vid_palette, colors, 0, 256);
}

void VID_ShiftPalette(unsigned char *palette) { VID_SetPalette(palette); }

void VID_Init(unsigned char *palette) {
  unsigned width = BASEWIDTH;
  unsigned height = BASEHEIGHT;

  Cvar_RegisterVariable(&vid_scale);

  vid_window = SDL_CreateWindow("Quake Port", width, height, 0);
  if (!vid_window) {
    Sys_Error("VID: Failed to create sdl window: %s", SDL_GetError());
  }

  vid_palette = SDL_CreatePalette(256);
  if (!vid_palette) {
    Sys_Error("VID: Failed to create sdl surface: %s", SDL_GetError());
  }

  vid_surface = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_INDEX8);
  if (!vid_surface) {
    Sys_Error("VID: Failed to create sdl surface: %s", SDL_GetError());
  }
  SDL_SetSurfacePalette(vid_surface, vid_palette);
  SDL_SetSurfaceBlendMode(vid_surface, SDL_BLENDMODE_NONE);

  vid.maxwarpwidth = vid.width = vid.conwidth = width;
  vid.maxwarpheight = vid.height = vid.conheight = height;
  vid.aspect = 1.0;
  vid.numpages = 1;
  vid.colormap = host_colormap;
  vid.fullbright = 256 - LittleLong(*((int *)vid.colormap + 2048));
  vid.buffer = vid.conbuffer = vid_surface->pixels;
  vid.rowbytes = vid.conrowbytes = width;

  d_pzbuffer = zbuffer;
  D_InitCaches(surfcache, sizeof(surfcache));

  VID_SetPalette(palette);
}

void VID_Shutdown(void) {
  SDL_DestroySurface(vid_surface);
  SDL_DestroyWindow(vid_window);
}

void VID_Update(vrect_t *rects) {
  if (!vid_surface || !vid_window)
    return;

  if (vid_scale_prev != vid_scale.value) {
    if (vid_scale.value <= 0 || vid_scale.value > 4) {
      vid_scale.value = 1;
    }

    vid_scale_prev = vid_scale.value;
    int w = vid.width * vid_scale_prev;
    int h = vid.height * vid_scale_prev;
    SDL_SetWindowSize(vid_window, w, h);
  }
  SDL_Surface *win_surface = SDL_GetWindowSurface(vid_window);

  vrect_t *q_rect = rects;
  while (q_rect != NULL) {
    SDL_Rect vid_rect;
    vid_rect.x = q_rect->x;
    vid_rect.y = q_rect->y;
    vid_rect.w = q_rect->width;
    vid_rect.h = q_rect->height;

    SDL_Rect win_rect;
    win_rect.x = q_rect->x;
    win_rect.y = q_rect->y;
    win_rect.w = q_rect->width * vid_scale_prev;
    win_rect.h = q_rect->height * vid_scale_prev;

    SDL_BlitSurfaceScaled(vid_surface, &vid_rect, win_surface, &win_rect,
                          SDL_SCALEMODE_NEAREST);
    q_rect = q_rect->pnext;
  }

  SDL_UpdateWindowSurface(vid_window);
}

/*
================
D_BeginDirectRect
================
*/
void D_BeginDirectRect(int x, int y, byte *pbitmap, int width, int height) {
  if (!vid_surface)
    return;

  unsigned int screen_width = vid.width;
  for (int dy = 0; dy < height; dy++) {
    for (int dx = 0; dx < width; dx++) {
      byte *pixels = vid_surface->pixels;
      int px = x + dx;
      int py = y + dy;
      pixels[py * screen_width + px] = pbitmap[dy * width + dx];
    }
  }
}

/*
================
D_EndDirectRect
================
*/
void D_EndDirectRect(int x, int y, int width, int height) {
  vrect_t rects;
  rects.x = x;
  rects.y = y;
  rects.width = width;
  rects.height = height;
  rects.pnext = NULL;

  VID_Update(&rects);
}
