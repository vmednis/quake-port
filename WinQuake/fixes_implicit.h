#ifndef FIXES_H
#define FIXES_H

#ifndef QUAKE_GAME
#include "quakedef.h"
#endif

qboolean SV_RecursiveHullCheck (hull_t *hull, int num, float p1f, float p2f, vec3_t p1, vec3_t p2, trace_t *trace);
unsigned long inet_addr(const char *cp);

#endif
