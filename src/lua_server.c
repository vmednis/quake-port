#include "quakedef.h"

#include <lua/lua.h>
#include <lua/lauxlib.h>
#include <stdlib.h>
#include <string.h>

// Args
// 1 name
// 2 class
static int lua_server_f_define_entity(lua_State *L) {
  const char *name = luaL_checkstring(L, 1);
  luaL_checktype(L, 2, LUA_TTABLE);

  lua_pushvalue(L, 2);
  int ref = luaL_ref(L, LUA_REGISTRYINDEX);

  LUAEntityClass *class = malloc(sizeof(LUAEntityClass));
  class->name = malloc(strlen(name));
  strcpy(class->name, name);
  class->ref = ref;
  class->next = lua_classes;
  lua_classes = class;

  return 0;
}

// Args:
// none
static int lua_server_f_get_time(lua_State *L) {
  lua_pushnumber(L, sv.time);
  return 1;
}

const luaL_Reg lua_server_lib[] = {

    {"define_entity", lua_server_f_define_entity}, {"get_time", lua_server_f_get_time}, {NULL, NULL}

};

void lua_server_pushlib(lua_State *L) {
  lua_createtable(L, 0, 0);
  luaL_setfuncs(L, lua_server_lib, 0);
}
