/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include <string.h>
#include "Develop/Units/d2.v1/d2_surface_record.h"
/* clang-format on */
extern char str_gfx_gfx_CreateSurface_s[24];

extern int d3_RenderPixelFormat;
extern signed char d2_CreateSurfFlagBit1;
extern signed char d2_CreateSurfFlagBit5;

void* m_alloc(int size, char* tag);
void m_FreeTracked(void* p);
void d2_GetSurfaceDesc(void* o, void* desc);
long __stdcall D3DXCreateTexture(
	void* device,
	int width,
	int height,
	int kind,
	int state,
	int format,
	int bypass,
	int** target
);

typedef struct TexDesc {
	int format;
	char pad[0xc];
	int pitch;
	char pad2[4];
	int width;
	int height;
} TexDesc;

/* Reads the size and pixel format of the wrapped texture back into the
 * surface record. A separate inline function: with `tex` a parameter and the
 * descriptor local to it, the compiler treats the two as not overlapping, as
 * the native code order needs. */
static __inline void d2_ReadTextureDesc(int* tex)
{
	TexDesc desc;

	(*(int(__stdcall**)(void*, TexDesc*))(*(int*) tex[9] + 0x20))((void*) tex[9], &desc);
	tex[2] = desc.height;
	tex[1] = desc.width;
	if (desc.format == 0x16) {
		((D2_SURFACE_RECORD*) tex)->f_14 = 0x20;
	}
	else if (desc.format == 0x17) {
		((D2_SURFACE_RECORD*) tex)->f_14 = 0x10;
	}
	tex[7] = 0;
	tex[0x14] = 0;
}

/* Texture wrapper: copies the source descriptor, derives the surface format,
 * rounds the size up to the power of two the device needs and allocates.
 * The descriptor filled by the resource callback is an inferred view. */
/* ADDRESS: GOLDTL 0x004770a0 */
/* ADDRESS: GOLDDETL 0x00468e70 */
int d2_CreateSurface(int* src, int flags)
{
	int* tex;
	int width;
	int height;
	int format;
	int rh;
	int rw;
	int n;

	tex = m_alloc(0x5c, str_gfx_gfx_CreateSurface_s);
	if (tex == 0) {
		return 0;
	}
	memcpy(tex, src, 0x5c);
	tex[0x14] = 1;
	tex[0] = flags;
	if (flags & 4) {
		tex[0x10] = 1;
	}
	format = tex[10];
	if (flags & 1) {
		format = d3_RenderPixelFormat;
		((D2_SURFACE_RECORD*) tex)->f_14 = 0;
	}
	else {
		if (((D2_SURFACE_RECORD*) tex)->f_14 == 0x10) {
			format = 0x17;
		}
		else if (((D2_SURFACE_RECORD*) tex)->f_14 == 0x18 || ((D2_SURFACE_RECORD*) tex)->f_14 == 0x20) {
			format = 0x15;
			((D2_SURFACE_RECORD*) tex)->f_14 = 0x20;
		}
	}
	if (((D2_SURFACE_RECORD*) tex)->f_14 == 0) {
		if (format != 0x17 && format != 0x19) {
			((D2_SURFACE_RECORD*) tex)->f_14 = 0x20;
		}
		else {
			((D2_SURFACE_RECORD*) tex)->f_14 = 0x10;
		}
	}
	width = tex[1];
	height = tex[2];
	rw = width;
	rh = height;
	if (d2_CreateSurfFlagBit1 != 0) {
		n = 0;
		do {
			if (rw <= 0) {
				break;
			}
			rw >>= 1;
			n++;
		} while (n < 0x18);
		rw = (1U << (n - 1));
		if (rw < width) {
			rw = ((unsigned int) rw * 2U);
		}
		n = 0;
		do {
			if (rh <= 0) {
				break;
			}
			rh >>= 1;
			n++;
		} while (n < 0x18);
		rh = (1U << (n - 1));
		if (rh < height) {
			rh = ((unsigned int) rh * 2U);
		}
	}
	if (d2_CreateSurfFlagBit5 != 0 || (flags & 0x10) != 0) {
		int side;
		side = rw;
		if (rw <= rh) {
			side = rh;
		}
		rh = side;
		rw = side;
	}
	if (tex[0x10] != 0) {
		if (tex[9] != 0) {
			d2_ReadTextureDesc(tex);
		}
		if (tex[0x10] != 0) {
			goto done;
		}
	}
	{
		int* target;
		TexDesc desc;
		target = 0;
		if (flags & 0x10) {
			D3DXCreateTexture(d3_Direct3DDevice8, rw, rh, 1, 1, format, 0, &target);
		}
		else if (flags & 0x20) {
			(*(void(__stdcall**)(void*, int, int, int, int*))(*(int*) d3_Direct3DDevice8 + 0x6c))(
				d3_Direct3DDevice8,
				rw,
				rh,
				format,
				&tex[9]
			);
			goto created;
		}
		else {
			D3DXCreateTexture(d3_Direct3DDevice8, rw, rh, 1, 0, format, 1, &target);
		}
	created:
		if (target != 0) {
			tex[8] = (int) target;
			if ((*(int(__stdcall**)(void*, int, int*))(*(int*) target + 0x3c))(target, 0, &tex[9]) != 0) {
				m_FreeTracked(tex);
				return 0;
			}
		}
		tex[10] = format;
		tex[0x15] = rw;
		tex[0x16] = rh;
		d2_GetSurfaceDesc(tex, &desc);
		tex[0x13] = desc.pitch + 0x5c;
	}
done:
	tex[4] = 0;
	tex[0xb] = 0;
	tex[0xd] = src[1];
	tex[0xc] = 0;
	tex[0xe] = src[2];
	return (int) tex;
}
