#include <lua/lua.h>
#include <lua/lauxlib.h>
#include <string.h>

#include "quakedef.h"
#include "lua_entity.h"

// Arguments:
// 1 self
static int lua_entity_f_get_local_time(lua_State *L) {
  luaL_checktype(L, 1, LUA_TTABLE);

  lua_pushvalue(L, 1);
  lua_getfield(L, -1, "engine_data");
  edict_t *ent = lua_touserdata(L, -1);

  lua_pushnumber(L, ent->v.ltime);

  return 1;
}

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

static int lua_entity_f_set_on_spawn(lua_State *L) { return 0; }
static int lua_entity_f_set_on_think(lua_State *L) { return 0; }

// Args:
// 1 self
// 2 model_name
static int lua_entity_f_set_model(lua_State *L) {
  luaL_checktype(L, 1, LUA_TTABLE);
  const char *model_name = luaL_checkstring(L, 2);

  lua_pushvalue(L, 1);
  lua_getfield(L, -1, "engine_data");
  edict_t *ent = lua_touserdata(L, -1);

  int idx = SV_ModelIndex(model_name);
  ent->v.modelindex = idx;
  model_t *model = sv.models[idx];

  float *min = model->mins;
  float *max = model->maxs;

  VectorCopy(min, ent->v.mins);
  VectorCopy(max, ent->v.maxs);
  VectorSubtract(max, min, ent->v.size);

  SV_LinkEdict(ent, false);

  return 0;
}

// ARGS:
// 1 self
// 2 movetype
static int lua_entity_f_set_movetype(lua_State *L) {
  luaL_checktype(L, 1, LUA_TTABLE);
  float solid_type = luaL_checknumber(L, 2);

  lua_pushvalue(L, 1);
  lua_getfield(L, -1, "engine_data");
  edict_t *entity = lua_touserdata(L, -1);

  entity->v.movetype = solid_type;

  return 0;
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

// ARGS:
// 1 self
// 2 solid
static int lua_entity_f_set_solid(lua_State *L) {
  luaL_checktype(L, 1, LUA_TTABLE);
  float solid_type = luaL_checknumber(L, 2);

  lua_pushvalue(L, 1);
  lua_getfield(L, -1, "engine_data");
  edict_t *entity = lua_touserdata(L, -1);

  entity->v.solid = solid_type;

  return 0;
}

// ARGS:
// 1 self
// 2 velocity
static int lua_entity_f_set_velocity(lua_State *L) {
  luaL_checktype(L, 1, LUA_TTABLE);
  luaL_checktype(L, 2, LUA_TTABLE);

  lua_pushvalue(L, 1);
  lua_getfield(L, -1, "engine_data");
  edict_t *entity = lua_touserdata(L, -1);

  lua_pushvalue(L, 2);
  lua_getfield(L, -1, "x");
  entity->v.velocity[0] = luaL_checknumber(L, -1);

  lua_pushvalue(L, 2);
  lua_getfield(L, -1, "y");
  entity->v.velocity[1] = luaL_checknumber(L, -1);

  lua_pushvalue(L, 2);
  lua_getfield(L, -1, "z");
  entity->v.velocity[2] = luaL_checknumber(L, -1);

  return 0;
}

void lua_entity_pushclass(lua_State *L) {
  lua_checkstack(L, 2);

  lua_createtable(L, 0, 1);

  lua_pushcfunction(L, lua_entity_f_get_local_time);
  lua_setfield(L, -2, "get_local_time");

  lua_pushcfunction(L, lua_entity_f_new);
  lua_setfield(L, -2, "new");

  lua_pushcfunction(L, lua_entity_f_set_on_spawn);
  lua_setfield(L, -2, "on_spawn");

  lua_pushcfunction(L, lua_entity_f_set_on_think);
  lua_setfield(L, -2, "on_think");

  lua_pushcfunction(L, lua_entity_f_set_model);
  lua_setfield(L, -2, "set_model");

  lua_pushcfunction(L, lua_entity_f_set_movetype);
  lua_setfield(L, -2, "set_movetype");

  lua_pushcfunction(L, lua_entity_f_set_next_think);
  lua_setfield(L, -2, "set_next_think");

  lua_pushcfunction(L, lua_entity_f_set_solid);
  lua_setfield(L, -2, "set_solid");

  lua_pushcfunction(L, lua_entity_f_set_velocity);
  lua_setfield(L, -2, "set_velocity");
}
