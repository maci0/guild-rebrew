#ifndef DD_DEVICE_H
#define DD_DEVICE_H

#include <windows.h>

/* Fields of D3DDEVICEDESC (DirectX 6) that dd_ExtractDeviceCaps reads; the offsets are native. */
typedef struct DD_PRIM_CAPS {
	unsigned int size;
	unsigned int misc;
	unsigned int raster;
	unsigned int zCompare;
	unsigned int srcBlend;
	unsigned int destBlend;
	unsigned int alphaCompare;
	unsigned int shade;
	unsigned int texture;
	unsigned int filter;
	unsigned int blend;
	unsigned int address;
	unsigned int stippleWidth;
	unsigned int stippleHeight;
} DD_PRIM_CAPS;

typedef struct DD_CAPS_DESC {
	unsigned int size;
	unsigned int flags;
	unsigned int colorModel;
	unsigned int deviceCaps;
	unsigned int transform[2];
	int clipping;
	unsigned int lighting[4];
	DD_PRIM_CAPS line;
	DD_PRIM_CAPS tri;
	unsigned int renderDepths;
	unsigned int zDepths;
	unsigned int maxBufferSize;
	unsigned int maxVertexCount;
	unsigned int minTextureWidth;
	unsigned int minTextureHeight;
	unsigned int maxTextureWidth;
	unsigned int maxTextureHeight;
	unsigned int limits[14];
	unsigned int textureOps;
	unsigned short blendStages;
	unsigned short simultaneousTextures;
} DD_CAPS_DESC;

/* Capability block of a device record; one fill clears its 0x2c bytes. The members of
 * info that the error strings of d3_d3d.c name keep those names; the others are inferred. */
typedef struct DD_DEVICE_CAPS {
	unsigned char alphaShade : 1;
	unsigned char stipple : 1;
	unsigned char perspective : 1;
	unsigned char transform : 1;
	unsigned char linear : 1;
	unsigned char zBuffer : 1;
	unsigned char antialias : 1;
	unsigned char dither : 1;
	unsigned char subpixel : 1;
	unsigned char multitexture : 1;
	unsigned char software : 1;
	unsigned char stippleOnly : 1;
	unsigned char wBuffer : 1;
	unsigned char vertexFog : 1;
	unsigned int minTextureWidth;
	unsigned int minTextureHeight;
	unsigned int maxTextureWidth;
	unsigned int maxTextureHeight;
	int zmode;
	int trans_destblend;
	int trans_srcblend;
	int glow_destblend;
	int glow_srcblend;
	int mipfilter;
} DD_DEVICE_CAPS;

/* Callback record, stride 0x338. Name at +0x110, description at +0x10,
 * GUID at +0. The dialog reads this layout;
 * 0x41c460 writes it.
 */
typedef struct DD_DEVICE {
	GUID guid;
	char description[256];
	char name[256];
	DD_CAPS_DESC desc;
	DD_DEVICE_CAPS info;
} DD_DEVICE;

typedef char dd_device_size_ok[(sizeof(DD_DEVICE) == 0x338) ? 1 : -1];

#ifdef REBREW_GOLD
extern DD_DEVICE dd_Devices[8];
extern int dd_DeviceCount;
/* The device in use. Attested name. */
extern DD_DEVICE d3d_UsedCard;

extern const GUID IID_IDirectDraw4;
extern const GUID IID_IDirect3D3;
extern const GUID IID_IDirect3DTexture2;
#endif

#endif /* DD_DEVICE_H */
