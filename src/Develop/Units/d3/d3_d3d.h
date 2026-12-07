#ifndef D3_D3D_H
#define D3_D3D_H

/* Native pointer/scalar views; complete allocation owners remain unresolved. */
extern void* d3d_Device;
extern int d3d_LastResult;

int d3d_LogResultError(char* source, int line, char* expression);
void d3d_EndScene(void);
void d3_PrecacheAllSceneTextures(int flag);
void d3_PrecacheObjectTextures(char* object);
#ifndef REBREW_SERVER
void d3d_SetViewportProjection(float width, float height, float x, float y, float nearClip, float farClip);
#endif

#ifdef REBREW_GOLD
/* Attested name; accessed buffer view, complete allocation/owner unresolved. */
/* ADDRESS: GOLD 0x00fe7a20 */
extern char d3d_PrecacheBuffer[];
void d3d_PrecacheTexture(void* t);
#endif

#endif
