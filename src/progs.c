#include "quakedef.h"

void PR_LoadProgs() {
  QC_LoadProgs();
  LUA_LoadProgs();
}
