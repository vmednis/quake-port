#include "quakedef.h"

#include <SDL3/SDL.h>

bool mouseCaptured = true;

void IN_CaptureMouse() {
  Sys_Printf("Capturing mouse");
  mouseCaptured = false;
}

void IN_ReleaseMouse() {
  Sys_Printf("Releasing mouse");
  mouseCaptured = true;
}

void IN_KeyboardEvent(SDL_Keycode keycode, bool isDown) {
  int q_key = 0;
  qboolean q_down = isDown;

  if (keycode > 32 && keycode < 127) {
    // Prtintable characters get passed as normal
    q_key = keycode;
  }

  // Would be better to do with a hashmap but oh well, too lazy for now
  if (keycode == SDLK_TAB)
    q_key = K_TAB;

  if (keycode == SDLK_RETURN)
    q_key = K_ENTER;

  if (keycode == SDLK_ESCAPE)
    q_key = K_ESCAPE;

  if (keycode == SDLK_SPACE)
    q_key = K_SPACE;

  if (keycode == SDLK_BACKSPACE)
    q_key = K_BACKSPACE;

  if (keycode == SDLK_UP)
    q_key = K_UPARROW;

  if (keycode == SDLK_DOWN)
    q_key = K_DOWNARROW;

  if (keycode == SDLK_LEFT)
    q_key = K_LEFTARROW;

  if (keycode == SDLK_RIGHT)
    q_key = K_RIGHTARROW;

  if (keycode == SDLK_LALT || keycode == SDLK_RALT)
    q_key = K_ALT;

  if (keycode == SDLK_LCTRL || keycode == SDLK_RCTRL)
    q_key = K_CTRL;

  if (keycode == SDLK_LSHIFT || keycode == SDLK_RSHIFT)
    q_key = K_SHIFT;

  if (keycode >= SDLK_F1 && keycode <= SDLK_F12) {
    int dist = keycode - SDLK_F1;
    q_key = K_F1 + dist;
  }

  if (keycode == SDLK_INSERT)
    q_key = K_INS;

  if (keycode == SDLK_DELETE)
    q_key = K_DEL;

  if (keycode == SDLK_PAGEDOWN)
    q_key = K_PGDN;

  if (keycode == SDLK_PAGEUP)
    q_key = K_PGUP;

  if (keycode == SDLK_HOME)
    q_key = K_HOME;

  if (keycode == SDLK_END)
    q_key = K_END;

  if (keycode == SDLK_PAUSE)
    q_key = K_PAUSE;

  if (q_key > 0) {
    Key_Event(q_key, q_down);
  }
}

void IN_MouseButtonEvent(Uint8 button, bool isDown) {
  int q_start = K_MOUSE1 - 1;
  qboolean q_down = isDown;

  if (button > 0 && button <= 3) {
    Key_Event(q_start + button, q_down);
  }
}

int mx, my;
void IN_MouseMotionEvent(int dx, int dy) {
  if (key_dest == key_game) {
    mx += dx;
    my += dy;
  }
}

void IN_MouseMove(usercmd_t *cmd) {
  if (key_dest != key_game)
    return;

  mx *= sensitivity.value;
  my *= sensitivity.value;

  V_StopPitchDrift();

  cl.viewangles[YAW] -= m_yaw.value * mx;
  cl.viewangles[PITCH] += m_pitch.value * my;
  if (cl.viewangles[PITCH] > 80)
    cl.viewangles[PITCH] = 80;
  if (cl.viewangles[PITCH] < -70)
    cl.viewangles[PITCH] = -70;

  mx = 0;
  my = 0;
}

void IN_Move(usercmd_t *cmd) { IN_MouseMove(cmd); }
