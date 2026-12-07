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
#include <string.h>

viddef_t vid; // global video state

#define BASEWIDTH 640
#define BASEHEIGHT 400

SDL_Window *vid_window = NULL;
SDL_GLContext vid_gl_context = NULL;

cvar_t vid_measureframe = {"vid_measureframe", "0"};
cvar_t gl_ztrick = {"gl_ztrick", "0"};

unsigned short d_8to16table[256];
unsigned d_8to24table[256];
unsigned char d_15to8table[65536];

const char *gl_vendor;
const char *gl_renderer;
const char *gl_version;
const char *gl_extensions;

qboolean is8bit = false;
qboolean isPermedia = false;
qboolean gl_mtexable = false;

float gldepthmin, gldepthmax;

int texture_extension_number = 1;
int texture_mode = GL_LINEAR;

void VID_SetPalette(unsigned char *palette) {
  // Copied from original gl_vidlinux
  byte *pal;
  unsigned r, g, b;
  unsigned v;
  int r1, g1, b1;
  int j, k, l, m;
  unsigned short i;
  unsigned *table;
  FILE *f;
  char s[255];
  int dist, bestdist;
  static qboolean palflag = false;

  //
  // 8 8 8 encoding
  //
  pal = palette;
  table = d_8to24table;
  for (i = 0; i < 256; i++) {
    r = pal[0];
    g = pal[1];
    b = pal[2];
    pal += 3;

    v = (255 << 24) + (r << 0) + (g << 8) + (b << 16);
    *table++ = v;
  }
  d_8to24table[255] &= 0xffffff; // 255 is transparent

  // JACK: 3D distance calcs - k is last closest, l is the distance.
  for (i = 0; i < (1 << 15); i++) {
    /* Maps
    000000000000000
    000000000011111 = Red  = 0x1F
    000001111100000 = Blue = 0x03E0
    111110000000000 = Grn  = 0x7C00
    */
    r = ((i & 0x1F) << 3) + 4;
    g = ((i & 0x03E0) >> 2) + 4;
    b = ((i & 0x7C00) >> 7) + 4;
    pal = (unsigned char *)d_8to24table;
    for (v = 0, k = 0, bestdist = 10000 * 10000; v < 256; v++, pal += 4) {
      r1 = (int)r - (int)pal[0];
      g1 = (int)g - (int)pal[1];
      b1 = (int)b - (int)pal[2];
      dist = (r1 * r1) + (g1 * g1) + (b1 * b1);
      if (dist < bestdist) {
        k = v;
        bestdist = dist;
      }
    }
    d_15to8table[i] = k;
  }
}

void VID_ShiftPalette(unsigned char *palette) { VID_SetPalette(palette); }

void GL_Init(void);
void VID_Init(unsigned char *palette) {
  unsigned width = BASEWIDTH;
  unsigned height = BASEHEIGHT;

  SDL_WindowFlags win_flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;
  vid_window = SDL_CreateWindow("Quake Port", width, height, win_flags);
  if (!vid_window) {
    Sys_Error("VID: Failed to create sdl window: %s", SDL_GetError());
  }

  vid_gl_context = SDL_GL_CreateContext(vid_window);

  vid.maxwarpwidth = vid.width = vid.conwidth = width;
  vid.maxwarpheight = vid.height = vid.conheight = height;
  vid.aspect = 1.0;
  vid.numpages = 1;
  vid.colormap = host_colormap;
  vid.fullbright = 256 - LittleLong(*((int *)vid.colormap + 2048));
  vid.rowbytes = vid.conrowbytes = width;

  Cvar_RegisterVariable(&vid_measureframe);

  GL_Init();

  VID_SetPalette(palette);
}

void VID_Shutdown(void) { SDL_DestroyWindow(vid_window); }

qboolean VID_Is8bit(void) { return is8bit; }

void CheckMultiTextureExtensions(void) {
  if (SDL_GL_ExtensionSupported("GL_ARB_multitexture") && !COM_CheckParm("-nomtex")) {

    qglMultiTexCoord2fARB = (void *)SDL_GL_GetProcAddress("glMultiTexCoord2fARB");
    qglActiveTextureARB = (void *)SDL_GL_GetProcAddress("glActiveTextureARB");

    if (qglMultiTexCoord2fARB && qglActiveTextureARB) {
      Sys_Printf("Multitexture extensions found.");
      gl_mtexable = true;
    }
  }
}

void GL_Init(void) {
  gl_vendor = glGetString(GL_VENDOR);
  Con_Printf("GL_VENDOR: %s\n", gl_vendor);
  gl_renderer = glGetString(GL_RENDERER);
  Con_Printf("GL_RENDERER: %s\n", gl_renderer);

  gl_version = glGetString(GL_VERSION);
  Con_Printf("GL_VERSION: %s\n", gl_version);
  gl_extensions = glGetString(GL_EXTENSIONS);
  Con_Printf("GL_EXTENSIONS: %s\n", gl_extensions);

  //	Con_Printf ("%s %s\n", gl_renderer, gl_version);

  // TODO
  CheckMultiTextureExtensions();

  glClearColor(1, 0, 0, 0);
  glCullFace(GL_FRONT);
  glEnable(GL_TEXTURE_2D);

  glEnable(GL_ALPHA_TEST);
  glAlphaFunc(GL_GREATER, 0.666);

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glShadeModel(GL_FLAT);

  glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
}

double frameStartTime = 0.0;
double frameTimeAcc = 0.0;
unsigned int frameCount = 0;
keydest_t prev_key_dest = key_game;
void GL_BeginRendering(int *x, int *y, int *width, int *height) {
  frameStartTime = Sys_FloatTime();
  *x = 0;
  *y = 0;
  SDL_GetWindowSize(vid_window, width, height);
}

void GL_EndRendering(void) {
  glFlush();
  SDL_GL_SwapWindow(vid_window);

  // Track frame times
  double frameEndTime = Sys_FloatTime();
  frameTimeAcc += frameEndTime - frameStartTime;
  frameCount++;
  if (frameCount > 72 * 3) {
    double frameTimeAvg = frameTimeAcc / frameCount;
    if (vid_measureframe.value > 0.0) {
      Sys_Printf("VID: Average Frame Time: %.3fms", frameTimeAvg * 1000);
    }
    frameTimeAcc = 0.0;
    frameCount = 0;
  }

  // Should we capture or release the mouse?
  if (prev_key_dest != key_dest) {
    SDL_SetWindowRelativeMouseMode(vid_window, key_dest == key_game);
    prev_key_dest = key_dest;
  }
}
