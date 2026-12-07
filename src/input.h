#ifndef INPUT_H
#define INPUT_H

#include <SDL3/SDL.h>

void IN_CaptureMouse();
void IN_ReleaseMouse();
void IN_KeyboardEvent(SDL_Keycode keycode, bool isDown);
void IN_MouseButtonEvent(Uint8 button, bool isDown);
void IN_MouseMotionEvent(int dx, int dy);
void IN_Move(usercmd_t *cmd);

#endif
