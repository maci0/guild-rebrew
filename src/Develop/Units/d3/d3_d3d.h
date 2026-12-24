#ifndef D3_D3D_H
#define D3_D3D_H

/* Native pointer/scalar views; complete allocation owners remain unresolved. */
extern void* d3d_Device;
extern int d3d_LastResult;

void d3d_LogResultError(char* source, int line, char* expression);
void d3d_EndScene(void);
void d3_PrecacheObjectTextures(char* object);
#ifndef REBREW_SERVER
void d3d_SetViewportProjection(float width, float height, float x, float y, float nearClip, float farClip);
#endif

#ifdef REBREW_GOLD
struct D3D_RENDER_OPTIONS;
void d3d_ApplyRenderOptions(struct D3D_RENDER_OPTIONS* options);
void d3_PrecacheTexture(void* t);
#endif

#endif
