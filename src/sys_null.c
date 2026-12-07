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
// sys_null.h -- null system driver to aid porting efforts

#include "errno.h"
#include "quakedef.h"

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_video.h>
#include <SDL3_mixer/SDL_mixer.h>

qboolean isDedicated;

/*
===============================================================================

FILE IO

===============================================================================
*/

#define MAX_HANDLES 10
FILE *sys_handles[MAX_HANDLES];

#define MEM_SIZE 16 * 1024 * 1024
byte memory[MEM_SIZE];

int findhandle(void) {
  int i;

  for (i = 1; i < MAX_HANDLES; i++)
    if (!sys_handles[i])
      return i;
  Sys_Error("out of handles");
  return -1;
}

/*
================
filelength
================
*/
int filelength(FILE *f) {
  int pos;
  int end;

  pos = ftell(f);
  fseek(f, 0, SEEK_END);
  end = ftell(f);
  fseek(f, pos, SEEK_SET);

  return end;
}

int Sys_FileOpenRead(char *path, int *hndl) {
  FILE *f;
  int i;

  i = findhandle();

  f = fopen(path, "rb");
  if (!f) {
    *hndl = -1;
    return -1;
  }
  sys_handles[i] = f;
  *hndl = i;

  return filelength(f);
}

int Sys_FileOpenWrite(char *path) {
  FILE *f;
  int i;

  i = findhandle();

  f = fopen(path, "wb");
  if (!f)
    Sys_Error("Error opening %s: %s", path, strerror(errno));
  sys_handles[i] = f;

  return i;
}

void Sys_FileClose(int handle) {
  fclose(sys_handles[handle]);
  sys_handles[handle] = NULL;
}

void Sys_FileSeek(int handle, int position) { fseek(sys_handles[handle], position, SEEK_SET); }

int Sys_FileRead(int handle, void *dest, int count) {
  return fread(dest, 1, count, sys_handles[handle]);
}

int Sys_FileWrite(int handle, void *data, int count) {
  return fwrite(data, 1, count, sys_handles[handle]);
}

int Sys_FileTime(char *path) {
  FILE *f;

  f = fopen(path, "rb");
  if (f) {
    fclose(f);
    return 1;
  }

  return -1;
}

void Sys_mkdir(char *path) {}

/*
===============================================================================

SYSTEM IO

===============================================================================
*/

void Sys_MakeCodeWriteable(unsigned long startaddr, unsigned long length) {}

void Sys_Error(char *err, ...) {
  va_list args;

  va_start(args, err);
  SDL_LogMessageV(0, SDL_LOG_PRIORITY_ERROR, err, args);
  va_end(args);

  SDL_Quit();
  exit(1);
}

void Sys_Printf(char *fmt, ...) {
  va_list args;

  va_start(args, fmt);
  SDL_LogMessageV(0, SDL_LOG_PRIORITY_INFO, fmt, args);
  va_end(args);
}

void Sys_Quit(void) {
  SDL_Quit();
  exit(0);
}

double Sys_FloatTime(void) {
  double ticks = (double)SDL_GetTicksNS();
  return SDL_NS_TO_SECONDS(ticks);
}

char *Sys_ConsoleInput(void) {
  // Seems to be used for non-ingame console input, we don't have that
  return NULL;
}

void Sys_Sleep(void) {
  // Doesn't seem to be used anywhere?
}

void Sys_SendKeyEvents(void) {
  // Called as a place to read keyboard events and create key_events
  // handled in SDL_AppEvent instead, this seems to be permisable as
  // glquake for linux handles key events outside this too.
}

void Sys_HighFPPrecision(void) {
  // Let's assume modern systems are fast enough not to switch between
  // floating point precission modes
}

void Sys_LowFPPrecision(void) {
  // Let's assume modern systems are fast enough not to switch between
  // floating point precission modes
}

//=============================================================================
// instead of int main(int argc, char *argv[]) we are using the SDL3 callbacks

typedef struct {
  double prevTime;
} AppState;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
  // AppState setup
  *appstate = malloc(sizeof(AppState));
  AppState *state = (AppState *)*appstate;
  state->prevTime = Sys_FloatTime();

  // SDL setup
  SDL_SetAppMetadata("Quake Port", "0.0.1", "com.example.quake");

  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
    Sys_Error("Couldn't initialize SDL: %s", SDL_GetError());
  }

  if (!MIX_Init()) {
    Sys_Error("Couldn't initialize SDL_mixer: %s", SDL_GetError());
  }

  // Quake setup
  isDedicated = false; // TODO, PORT

  static quakeparms_t parms;

  // This was done with malloc before, unfortunately this old codebase
  // liberally mixes 32bit types with pointers and this sometimes resulted
  // in very far jumps that overflowed and missed. i.e. in sv_main.c use of
  // - pr_strings when loading the world
  parms.memsize = MEM_SIZE;
  parms.membase = memory;
  parms.basedir = ".";

  COM_InitArgv(argc, argv);

  parms.argc = com_argc;
  parms.argv = com_argv;

  Sys_Printf("Host_Init\n");
  Host_Init(&parms);

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
  AppState *state = (AppState *)appstate;

  float timeNow = Sys_FloatTime();
  float timeElapsed = timeNow - state->prevTime;

  Host_Frame(timeElapsed);

  state->prevTime = timeNow;

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  if (event->type == SDL_EVENT_KEY_DOWN || event->type == SDL_EVENT_KEY_UP) {
    SDL_KeyboardEvent *e = &event->key;
    IN_KeyboardEvent(e->key, e->down);
  }
  if (event->type == SDL_EVENT_MOUSE_MOTION) {
    SDL_MouseMotionEvent *e = &event->motion;
    IN_MouseMotionEvent(e->xrel, e->yrel);
  }
  if (event->type == SDL_EVENT_MOUSE_BUTTON_UP || event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
    SDL_MouseButtonEvent *e = &event->button;
    IN_MouseButtonEvent(e->button, e->down);
  }
  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
  free(appstate);

  Sys_Printf("Exiting properly");
}
