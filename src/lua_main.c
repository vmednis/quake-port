#include <lua/lua.h>
#include <lua/lauxlib.h>
#include <string.h>

#include "quakedef.h"
#include "lua_entity.h"
#include "lua_server.h"
#include "lua_const.h"
#include "lua_vector.h"

lua_State *lua_state = NULL;
LUAEntityClass *lua_classes = NULL;

static int lua_lib_print(lua_State *L) {
  const char *data = luaL_checkstring(L, 1);
  Sys_Printf("%s", data);
  return 0;
}

#define READER_CHUNK_SIZE 512
char readerBuf[READER_CHUNK_SIZE];
const char *ReadLUAFile(lua_State *L, void *ud, size_t *sz) {
  FILE *f = ud;

  *sz = fread(readerBuf, sizeof(char), READER_CHUNK_SIZE, f);
  if (*sz == 0)
    return NULL;

  return readerBuf;
}

void LUA_LoadProgs() {
  LUAEntityClass *class = lua_classes;
  while (class) {
    LUAEntityClass *next = class->next;

    free(class->name);
    luaL_unref(lua_state, LUA_REGISTRYINDEX, class->ref);
    free(class);

    class = next;
  }
  lua_classes = NULL;

  if (lua_state) {
    lua_close(lua_state);
    lua_state = NULL;
  }

  FILE *f;
  if (COM_FOpenFile("main.lua", &f) > 0) {
    lua_state = luaL_newstate();

    lua_pushcfunction(lua_state, lua_lib_print);
    lua_setglobal(lua_state, "print");

    lua_entity_pushclass(lua_state);
    lua_setglobal(lua_state, "Entity");

    lua_server_pushlib(lua_state);
    lua_setglobal(lua_state, "server");

    lua_const_pushmovetype(lua_state);
    lua_setglobal(lua_state, "MOVETYPE");

    lua_const_pushsolid(lua_state);
    lua_setglobal(lua_state, "SOLID");

    lua_vector_pushclass(lua_state);
    lua_setglobal(lua_state, "Vector");

    lua_load(lua_state, ReadLUAFile, f, "main.lua", NULL);
    lua_call(lua_state, 0, 0);
    // if (lua_pcall(lua_state, 0, 0, 0) != LUA_OK) {
    //   Sys_Error("Failed to run main.lua");
    // }
  }
}

int LUA_CreateEntity(edict_t *entity, const char *className, char *args) {
  LUAEntityClass *class = lua_classes;
  while (class) {
    if (!strcmp(className, class->name))
      break;
    class = class->next;
  }

  // Didn't find a class with this name
  if (!class)
    return 0;

  lua_rawgeti(lua_state, LUA_REGISTRYINDEX, class->ref);

  lua_pushvalue(lua_state, -1);
  lua_getfield(lua_state, -1, "new");

  lua_pushvalue(lua_state, -2);
  lua_call(lua_state, 1, 1);
  int ent_ref = luaL_ref(lua_state, LUA_REGISTRYINDEX);

  lua_rawgeti(lua_state, LUA_REGISTRYINDEX, ent_ref);
  lua_pushlightuserdata(lua_state, entity);
  lua_setfield(lua_state, -2, "engine_data");

  lua_rawgeti(lua_state, LUA_REGISTRYINDEX, ent_ref);
  lua_getfield(lua_state, -1, "on_spawn");
  lua_rawgeti(lua_state, LUA_REGISTRYINDEX, ent_ref);
  lua_createtable(lua_state, 0, 0);

  char *rest = args;
  while (1) {
    rest = COM_Parse(rest);

    if (com_token[0] == '{')
      continue;

    if (com_token[0] == '}')
      break;

    char key[1024];
    strcpy(key, com_token);

    char value[1024];
    rest = COM_Parse(rest);
    strcpy(value, com_token);

    lua_pushstring(lua_state, value);
    lua_setfield(lua_state, -2, key);
  }

  lua_call(lua_state, 2, 0);

  return ent_ref;
}

void LUA_CallEntityMethod(int ent_ref, const char *name) {
  lua_rawgeti(lua_state, LUA_REGISTRYINDEX, ent_ref);
  lua_getfield(lua_state, -1, name);
  lua_rawgeti(lua_state, LUA_REGISTRYINDEX, ent_ref);
  lua_call(lua_state, 1, 0);
}
