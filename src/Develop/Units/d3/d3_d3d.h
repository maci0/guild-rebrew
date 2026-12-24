#ifndef D3_D3D_H
#define D3_D3D_H

/* Native pointer/scalar views; complete allocation owners remain unresolved. */
extern void* d3d_Device;
extern int d3d_LastResult;

int d3d_LogResultError(char* source, int line, char* expression);
void d3d_EndScene(void);
void d3_PrecacheObjectTextures(char* object);
#ifndef REBREW_SERVER
void d3d_SetViewportProjection(float width, float height, float x, float y, float nearClip, float farClip);
#endif

#ifdef REBREW_GOLD
/* Transformed vertex, FVF 0x1c4. SIZE 0x20 */
typedef struct D3D_TL_VERTEX {
	float x, y, z, rhw;
	unsigned int color;
	unsigned int specular;
	float u, v;
} D3D_TL_VERTEX;

/* Attested name: the triangle drawn to load a texture. */
/* ADDRESS: GOLD 0x00fe7a20 */
extern D3D_TL_VERTEX d3d_PrecacheBuffer[3];
void d3_PrecacheTexture(void* t);

/* Render options. The error strings of d3_d3d.c name dither, subpixel and fillmode. SIZE 0xc */
typedef struct D3D_RENDER_OPTIONS {
	unsigned char antialias : 1;
	unsigned char linear : 1;
	unsigned char dither : 1;
	unsigned char perspective : 1;
	unsigned char subpixel : 1;
	int fillmode;
	int mipfilter;
} D3D_RENDER_OPTIONS;

void d3d_ApplyRenderOptions(D3D_RENDER_OPTIONS* options);
/* Options last sent to the device. */
extern D3D_RENDER_OPTIONS d3d_AppliedOptions;
extern void* d3d_D3D;      /* IDirect3D3 */
extern void* d3d_Viewport; /* IDirect3DViewport3 */
extern void* d3d_ZBuffer;  /* IDirectDrawSurface4 */
extern int d3d_UsedZBufferFormat[10];
extern int d3d_ZBufferMemoryCaps;
extern unsigned char d3d_OptionsCached;
/* Render state last sent to the device. */
extern unsigned char d3d_balpha;
extern unsigned char d3d_AdditiveBlend;
extern unsigned char d3d_ColorKeyMode;
extern unsigned char d3d_ColorKeyEnabled;
extern unsigned char d3d_AlternateBlend;
extern unsigned char d3d_BlendDisablesZWrite;
/* Viewport last sent to the device. */
extern float d3d_ViewportWidth;
extern float d3d_ViewportHeight;
extern float d3d_ViewportX;
extern float d3d_ViewportY;
extern float d3d_ViewportNearClip;
extern float d3d_ViewportFarClip;
#endif

#endif
