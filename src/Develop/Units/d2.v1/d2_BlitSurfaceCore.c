#include "Develop/Units/d8_vesa/d3d_device_view.h"

/* SIZE 0x1c */
typedef struct BlitVert {
	float x;
	float y;
	float z;
	float w;
	int color;
	float u;
	float v;
} BlitVert;

/* SIZE 0xa8 */
typedef struct BlitVerts {
	BlitVert v[6];
} BlitVerts;

/* SIZE 0xac */
typedef struct BlitQuad {
	BlitVerts vs;
	void* texture;
} BlitQuad;

/* IDirect3DTexture8 view. */
typedef struct BlitTexture BlitTexture;
typedef struct BlitTextureVtbl {
	char pad0[0x3c];
	long(__stdcall* GetSurfaceLevel)(BlitTexture*, unsigned int, void**);
} BlitTextureVtbl;
struct BlitTexture {
	BlitTextureVtbl* vtbl;
};

/* IDirect3DVertexBuffer8 view. */
typedef struct BlitVB BlitVB;
typedef struct BlitVBVtbl {
	char pad0[0x2c];
	long(__stdcall* Lock)(BlitVB*, unsigned int, unsigned int, void**, unsigned long);
	long(__stdcall* Unlock)(BlitVB*);
} BlitVBVtbl;
struct BlitVB {
	BlitVBVtbl* vtbl;
};

/* ID3DXRenderToSurface view. */
typedef struct BlitRTS BlitRTS;
typedef struct BlitRTSVtbl {
	char pad0[0x14];
	long(__stdcall* BeginScene)(BlitRTS*, void*, const float*);
	long(__stdcall* EndScene)(BlitRTS*);
} BlitRTSVtbl;
struct BlitRTS {
	BlitRTSVtbl* vtbl;
};

/* IDirect3DDevice8 view. */
typedef struct BlitDevice BlitDevice;
typedef struct BlitDeviceVtbl {
	char pad0[0x70];
	long(__stdcall* CopyRects)(BlitDevice*, void*, const int*, unsigned int, void*, const int*);
	char pad74[0x90 - 0x74];
	long(__stdcall* Clear)(BlitDevice*, unsigned long, const int*, unsigned long, unsigned long, float, unsigned long);
	char pad94[0xc8 - 0x94];
	long(__stdcall* SetRenderState)(BlitDevice*, int, unsigned long);
	char padcc[0xf4 - 0xcc];
	long(__stdcall* SetTexture)(BlitDevice*, unsigned long, void*);
	char padf8[0x118 - 0xf8];
	long(__stdcall* DrawPrimitive)(BlitDevice*, int, unsigned int, unsigned int);
	char pad11c[0x130 - 0x11c];
	long(__stdcall* SetVertexShader)(BlitDevice*, unsigned long);
	char pad134[0x14c - 0x134];
	long(__stdcall* SetStreamSource)(BlitDevice*, unsigned int, BlitVB*, unsigned int);
} BlitDeviceVtbl;
struct BlitDevice {
	BlitDeviceVtbl* vtbl;
};

/* Surface descriptor fields read by the blit. */
typedef struct BlitSurf {
	unsigned char flags; /* +0x00, 0x10 = render target */
	char pad1[0x1f];
	BlitTexture* texture; /* +0x20 */
	void* surface;        /* +0x24, cached level 0 */
	char pad28[0x2c];
	unsigned int width;  /* +0x54 */
	unsigned int height; /* +0x58 */
} BlitSurf;

#define BLIT_DEVICE ((BlitDevice*) d3_Direct3DDevice8)
#define BLIT_VB ((BlitVB*) tp_d2_QuadVertexBuffer)
#define BLIT_RTS ((BlitRTS*) d2_RenderToSurface)

extern void* tp_d2_QuadVertexBuffer;
extern void* d2_RenderToSurface;
int d2_BuildQuadVertices(int x, int y, int w, int h, BlitQuad* out);
void d3_SetRenderMaterialState(int alpha, int flags, int color, int test, int cull);

/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
 * destination boundary, then dwords, then the tail. Inputs: edi destination,
 * esi source, ebx byte count. Clobbers ebx, ecx, esi and edi; the compiler
 * saves the ebx, esi and edi it sees used. Asm because the original likely
 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this
 * sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLDTL 0x00476120 */
/* ADDRESS: GOLDDETL 0x004684d0 */
int d2_BlitSurfaceCore(int src_x, int src_y, int width, int height, void* srcArg, int dst_x, int dst_y, void* dstArg)
{
	BlitSurf* src = (BlitSurf*) srcArg;
	BlitSurf* dst = (BlitSurf*) dstArg;
	void* src_surface;
	void* dst_surface;
	int area[6];
	int point[2];
	BlitQuad quad;

	if ((dst->flags & 0x10) != 0 && d2_RenderToSurface != 0) {
		if (d2_BuildQuadVertices(src_x, src_y, width, height, &quad) == 0) {
			return 0;
		}
		quad.texture = src->texture;
		/* The native frame keeps the locked vertex pointer in src_surface's slot. */
		if (BLIT_VB->vtbl->Lock(BLIT_VB, 0, 0x18, &src_surface, 0x2000) < 0) {
			return 0;
		}
		*(BlitVerts*) src_surface = quad.vs;
		BLIT_VB->vtbl->Unlock(BLIT_VB);
		BLIT_DEVICE->vtbl->SetStreamSource(BLIT_DEVICE, 0, BLIT_VB, 0x1c);
		BLIT_DEVICE->vtbl->SetVertexShader(BLIT_DEVICE, 0x144);
		d3_SetRenderMaterialState(0xfe, 0, 0, 1, 1);
		BLIT_DEVICE->vtbl->SetRenderState(BLIT_DEVICE, 7, 0);
		/* D3DVIEWPORT8 */
		area[0] = 0;
		area[1] = 0;
		area[2] = dst->width;
		area[3] = dst->height;
		((float*) area)[5] = 1.0f;
		((float*) area)[4] = 0.0f;
		if (BLIT_RTS->vtbl->BeginScene(BLIT_RTS, dst->surface, (float*) area) >= 0) {
			BLIT_DEVICE->vtbl->SetRenderState(BLIT_DEVICE, 7, 0);
			BLIT_DEVICE->vtbl->Clear(BLIT_DEVICE, 0, 0, 1, 0xff, 1.0f, 0);
			BLIT_DEVICE->vtbl->SetTexture(BLIT_DEVICE, 0, src->texture);
			BLIT_DEVICE->vtbl->DrawPrimitive(BLIT_DEVICE, 4, 0, 2);
			BLIT_RTS->vtbl->EndScene(BLIT_RTS);
		}
		BLIT_DEVICE->vtbl->SetRenderState(BLIT_DEVICE, 7, 1);
		return 1;
	}

	point[0] = dst_x;
	point[1] = dst_y;
	area[0] = src_x;
	area[1] = src_y;
	area[3] = src_y + height;
	area[2] = src_x + width;
	if (dst->texture != 0 && dst->surface == 0) {
		if (dst->texture->vtbl->GetSurfaceLevel(dst->texture, 0, &dst_surface) != 0) {
			return 0;
		}
		dst->surface = dst_surface;
	}
	else {
		dst_surface = dst->surface;
	}
	if (src->texture != 0 && src->surface == 0) {
		if (src->texture->vtbl->GetSurfaceLevel(src->texture, 0, &src_surface) != 0) {
			return 0;
		}
		src->surface = src_surface;
	}
	else {
		src_surface = src->surface;
	}
	BLIT_DEVICE->vtbl->CopyRects(BLIT_DEVICE, src_surface, area, 1, dst_surface, point);
	return 1;
}
