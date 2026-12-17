#include <lua.h>

#include "quakedef.h"

void lua_const_pushmovetype(lua_State *L) {
  lua_createtable(L, 0, 11);

  lua_pushnumber(L, MOVETYPE_NONE);
  lua_setfield(L, -2, "NONE");

  lua_pushnumber(L, MOVETYPE_ANGLENOCLIP);
  lua_setfield(L, -2, "ANGLENOCLIP");

  lua_pushnumber(L, MOVETYPE_ANGLECLIP);
  lua_setfield(L, -2, "ANGLECLIP");

  lua_pushnumber(L, MOVETYPE_WALK);
  lua_setfield(L, -2, "WALK");

  lua_pushnumber(L, MOVETYPE_STEP);
  lua_setfield(L, -2, "STEP");

  lua_pushnumber(L, MOVETYPE_FLY);
  lua_setfield(L, -2, "FLY");

  lua_pushnumber(L, MOVETYPE_TOSS);
  lua_setfield(L, -2, "TOSS");

  lua_pushnumber(L, MOVETYPE_PUSH);
  lua_setfield(L, -2, "PUSH");

  lua_pushnumber(L, MOVETYPE_NOCLIP);
  lua_setfield(L, -2, "NOCLIP");

  lua_pushnumber(L, MOVETYPE_FLYMISSILE);
  lua_setfield(L, -2, "FLYMISSILE");

  lua_pushnumber(L, MOVETYPE_BOUNCE);
  lua_setfield(L, -2, "BOUNCE");
}

void lua_const_pushsolid(lua_State *L) {
  lua_createtable(L, 0, 5);

  lua_pushnumber(L, SOLID_NOT);
  lua_setfield(L, -2, "NOT");

  lua_pushnumber(L, SOLID_TRIGGER);
  lua_setfield(L, -2, "TRIGGER");

  lua_pushnumber(L, SOLID_BBOX);
  lua_setfield(L, -2, "BBOX");

  lua_pushnumber(L, SOLID_SLIDEBOX);
  lua_setfield(L, -2, "BSP");
}
