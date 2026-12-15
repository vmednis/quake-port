#include "quakedef.h"
#include "lua_entity.h"

#include <lua/lua.h>
#include <lua/lauxlib.h>
#include <string.h>

// Arguments:
// 1 self
static int lua_entity_f_new(lua_State *L) {
  // Check arguments
  luaL_checktype(L, 1, LUA_TTABLE);

  // self.__index = self
  lua_pushvalue(L, 1);
  lua_setfield(L, 1, "__index");

  // o = {}
  lua_createtable(L, 0, 0);

  // setmetatable(o, self)
  lua_pushvalue(L, 1);
  lua_setmetatable(L, -2);

  // return o
  return 1;
}

// ARGS:
// 1 self
// 2 time
static int lua_entity_f_set_next_think(lua_State *L) {
  luaL_checktype(L, 1, LUA_TTABLE);
  float time = luaL_checknumber(L, 2);

  lua_pushvalue(L, 1);
  lua_getfield(L, -1, "engine_data");
  edict_t *entity = lua_touserdata(L, -1);

  entity->v.nextthink = time;

  return 0;
}

static int lua_entity_f_set_on_spawn(lua_State *L) { return 0; }
static int lua_entity_f_set_on_think(lua_State *L) { return 0; }

void lua_entity_pushclass(lua_State *L) {
  lua_checkstack(L, 2);

  lua_createtable(L, 0, 1);

  lua_pushcfunction(L, lua_entity_f_new);
  lua_setfield(L, -2, "new");

  lua_pushcfunction(L, lua_entity_f_set_next_think);
  lua_setfield(L, -2, "set_next_think");

  lua_pushcfunction(L, lua_entity_f_set_on_spawn);
  lua_setfield(L, -2, "on_spawn");

  lua_pushcfunction(L, lua_entity_f_set_on_think);
  lua_setfield(L, -2, "on_think");
}
