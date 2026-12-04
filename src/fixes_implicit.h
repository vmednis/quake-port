#ifndef FIXES_H
#define FIXES_H

#ifndef QUAKE_GAME
#include "quakedef.h"
#endif

qboolean SV_RecursiveHullCheck (hull_t *hull, int num, float p1f, float p2f, vec3_t p1, vec3_t p2, trace_t *trace);
unsigned long inet_addr(const char *cp);

void GL_MakeAliasModelDisplayLists(model_t *m, aliashdr_t *hdr);
void GL_SubdivideSurface (msurface_t *fa);
int R_LightPoint (vec3_t p);
void R_DrawWaterSurfaces (void);
void R_RenderBrushPoly (msurface_t *fa);
void R_DrawParticles (void);
void R_RenderDlights (void);
void R_DrawWorld (void);
void V_CalcBlend (void);
void R_AnimateLight (void);
void R_DrawBrushModel (entity_t *e);
void R_InitParticles (void);
void GL_BuildLightmaps (void);
void R_ClearParticles (void);
void GL_Upload8_EXT(byte *data, int width, int height, qboolean mipmap,
                    qboolean alpha);
void R_StoreEfrags (efrag_t **ppefrag);
qboolean R_CullBox(vec3_t mins, vec3_t maxs);
void R_RotateForEntity(entity_t *e);
void R_MarkLights (dlight_t *light, int bit, mnode_t *node);
void R_DrawSkyChain (msurface_t *s);
void EmitWaterPolys (msurface_t *fa);
void EmitBothSkyLayers (msurface_t *fa);
void EmitSkyPolys (msurface_t *fa);
void GL_Set2D(void);

#endif
