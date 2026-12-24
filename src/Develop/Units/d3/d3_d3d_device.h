#ifndef D3_D3D_DEVICE_H
#define D3_D3D_DEVICE_H

/* Direct3D device state of the 1.06 client. */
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

#endif /* D3_D3D_DEVICE_H */
