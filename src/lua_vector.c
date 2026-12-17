#include <lua/lua.h>
#include <lua/lauxlib.h>

#include "quakedef.h"
#include "lua_vector.h"

// Arguments:
// 1 Self
// 2 x
// 3 y
// 4 z
static int lua_vector_f_new(lua_State *L) {
  // Check arguments
  luaL_checktype(L, 1, LUA_TTABLE);
  float x = luaL_checknumber(L, 2);
  float y = luaL_checknumber(L, 3);
  float z = luaL_checknumber(L, 4);

  // self.__index = self
  lua_pushvalue(L, 1);
  lua_setfield(L, 1, "__index");

  // o = {}
  lua_createtable(L, 0, 0);

  // o.x = x
  lua_pushvalue(L, 2);
  lua_setfield(L, -2, "x");

  // o.y = y
  lua_pushvalue(L, 3);
  lua_setfield(L, -2, "y");

  // o.z = z
  lua_pushvalue(L, 4);
  lua_setfield(L, -2, "z");

  // setmetatable(o, self)
  lua_pushvalue(L, 1);
  lua_setmetatable(L, -2);

  // return o
  return 1;
}

// Arguments:
// 1 Self
static int lua_vector_f_zero(lua_State *L) {
  luaL_checktype(L, 1, LUA_TTABLE);

  lua_pushvalue(L, 1);
  lua_pushnumber(L, 0.0);
  lua_pushnumber(L, 0.0);
  lua_pushnumber(L, 0.0);

  lua_pushvalue(L, 1);
  lua_getfield(L, -1, "new");
  lua_call(L, 4, 1);

  return 1;
}

void lua_vector_pushclass(lua_State *L) {
  lua_checkstack(L, 2);

  lua_createtable(L, 0, 1);

  lua_pushcfunction(L, lua_vector_f_new);
  lua_setfield(L, -2, "new");

  lua_pushcfunction(L, lua_vector_f_zero);
  lua_setfield(L, -2, "zero");
}
