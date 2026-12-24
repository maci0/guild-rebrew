/* clang-format off */
#include <stdlib.h>
#include <string.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_formats.h"
/* clang-format on */

/* DDPIXELFORMAT, 32 bytes */
typedef struct SNOW_PIXEL_FORMAT {
	unsigned int size;
	unsigned int flags;
	unsigned int four_cc;
	unsigned int bit_count;
	unsigned int red_mask;
	unsigned int green_mask;
	unsigned int blue_mask;
	unsigned int alpha_mask;
} SNOW_PIXEL_FORMAT;

/* DDSURFACEDESC2, 124 bytes */
typedef struct SNOW_SURFACE_DESC {
	unsigned int size;
	unsigned int flags;
	unsigned int height;
	unsigned int width;
	int pitch;
	unsigned int depth;
	unsigned int mip_count;
	unsigned int alpha_depth;
	unsigned int reserved;
	void* pixels;
	unsigned int color_keys[8];
	SNOW_PIXEL_FORMAT format;
	unsigned int caps[4];
	unsigned int texture_stage;
} SNOW_SURFACE_DESC;

/* Mip levels 1x1 to 256x256, one table per pixel format */
SNOW_SURFACE_DESC d3_SnowMips8[9];
SNOW_SURFACE_DESC d3_SnowDither[9];
SNOW_SURFACE_DESC d3_SnowMips16[9];
SNOW_SURFACE_DESC d3_SnowMips32[9];

unsigned char d3_SetTextureColorKey(SCENE_RESOURCE*, unsigned char);
void* m_alloc(int, const char*);
void m_FreeTracked(void*);

/* ADDRESS: GOLD 0x00416980 */
/* ADDRESS: GOLDDE 0x00416980 */
void d3_InitSnowMipMaps(void)
{
	SNOW_SURFACE_DESC descriptor;
	char palette[4096];
	SCENE_RESOURCE* texture;
	void* surface;
	void* palette_object;
	float* temporary;
	float* pixel;
	float* above;
	float* below;
	int level;
	int width;
	int height;
	int area;
	int i;
	int pass;
	int row;
	int column;
	int samples;
	float sum;
	float maximum;
	float minimum;
	float negative_minimum;
	float scale;
	float value;
	texture = d3_LoadOrReuseTexture("snow_256_ns", 0, 0, 0);
	palette_object = 0;
	if (texture != 0) {
		d3_SetTextureColorKey(texture, 1);
		d3_LoadTextureSurface(texture, 0);
		surface = texture->com60;
		if (surface == 0) {
			d3_ReleaseTexture(texture);
			texture = 0;
			goto allocate_source;
		}
		{
			char* q;
			int n;

			n = sizeof(descriptor);
			q = (char*) &descriptor;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (q);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
			/* clang-format off */
		__asm {
			mov edi, q           ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle clear_tail       ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		clear_tail:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		}
		descriptor.size = 124;
		surface = texture->com60;
		d3d_LastResult = ((int(__stdcall*)(void*, void*, void*, int, void*))(
			*(int**) surface
		)[25])(surface, 0, &descriptor, 0x11, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xea5,
				"snow_tex->surf->lpVtbl->Lock(snow_tex->surf, 0, &snow_ddsd, DDLOCK_WAIT|DDLOCK_READONLY, NULL)"
			);
			if (d3d_LastResult != 0) {
				d3_ReleaseTexture(texture);
				texture = 0;
				goto allocate_source;
			}
		}
		if (descriptor.format.flags & 0x20) {
			surface = texture->com60;
			d3d_LastResult = ((int(__stdcall*)(void*, void**))(*(int**) surface)[20])(surface, &palette_object);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0xeae,
					"snow_tex->surf->lpVtbl->GetPalette(snow_tex->surf, &lppal)"
				);
				if (d3d_LastResult != 0) {
					surface = texture->com60;
					d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(int**) surface)[32])(surface, 0);
					if (d3d_LastResult != 0) {
						d3d_LogResultError(
							"D:\\develop\\Units\\d3_tools\\d3_tools.c",
							0xeb2,
							"snow_tex->surf->lpVtbl->Unlock(snow_tex->surf, NULL)"
						);
					}
					d3_ReleaseTexture(texture);
					texture = 0;
					goto allocate_source;
				}
			}
			d3d_LastResult = ((int(__stdcall*)(void*, int, int, int, void*))(
				*(int**) palette_object
			)[4])(palette_object, 0, 0, 256, palette);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0xeb8,
					"lppal->lpVtbl->GetEntries(lppal, 0, 0, 256, pal)"
				);
			}
		}
		goto source_ready;
	}
allocate_source:
	descriptor.size = 124;
	descriptor.width = 256;
	descriptor.height = 256;
	descriptor.format.size = 32;
	descriptor.format.flags = 32;
	descriptor.format.four_cc = 0;
	descriptor.format.bit_count = 0;
	descriptor.format.red_mask = 0;
	descriptor.format.green_mask = 0;
	descriptor.format.blue_mask = 0;
	descriptor.format.alpha_mask = 0;
	descriptor.pitch = 256;
	descriptor.pixels = m_alloc(65536, "d3t:snow_ddsd");
	if (descriptor.pixels == 0) {
		return;
	}
source_ready:
	d3_SnowMips8[8].size = 124;
	d3_SnowMips8[8].width = 256;
	d3_SnowMips8[8].height = 256;
	d3_SnowMips8[8].format.size = 32;
	d3_SnowMips8[8].format.flags = 32;
	d3_SnowMips8[8].format.four_cc = 0;
	d3_SnowMips8[8].format.bit_count = 8;
	d3_SnowMips8[8].format.red_mask = 0;
	d3_SnowMips8[8].format.green_mask = 0;
	d3_SnowMips8[8].format.blue_mask = 0;
	d3_SnowMips8[8].format.alpha_mask = 0;
	d3_SnowMips8[8].pitch = 256;
	d3_SnowMips8[8].pixels = m_alloc(65536, "d3t:SnowMipMap8");
	if (d3_SnowMips8[8].pixels == 0) {
		return;
	}
	d3_ConvertSurfaceFormat(&d3_SnowMips8[8], palette, &descriptor, palette);
	for (level = 0; level < 8; level++) {
		width = 1 << level;
		height = 1 << level;
		d3_SnowMips8[level].size = 124;
		d3_SnowMips8[level].width = width;
		d3_SnowMips8[level].height = height;
		d3_SnowMips8[level].format = d3_SnowMips8[8].format;
		d3_SnowMips8[level].pitch = d3_SnowMips8[level].width;
		d3_SnowMips8[level].pixels = m_alloc(d3_SnowMips8[level].height * d3_SnowMips8[level].pitch, "d3t:SnowMipMap8");
		if (d3_SnowMips8[level].pixels == 0) {
			return;
		}
		d3_ScaleSurface(&d3_SnowMips8[level], &d3_SnowMips8[8]);
	}
	d3_SnowMips16[8].size = 124;
	d3_SnowMips16[8].width = 256;
	d3_SnowMips16[8].height = 256;
	d3_SnowMips16[8].format = *(SNOW_PIXEL_FORMAT*) &d3d_UsedTexFormat.alpha_format;
	d3_SnowMips16[8].pitch = 512;
	d3_SnowMips16[8].pixels = m_alloc(131072, "d3t:SnowMipMap16");
	if (d3_SnowMips16[8].pixels == 0) {
		return;
	}
	d3_ConvertSurfaceFormat(&d3_SnowMips16[8], palette, &descriptor, palette);
	for (level = 0; level < 8; level++) {
		width = 1 << level;
		height = 1 << level;
		d3_SnowMips16[level].size = 124;
		d3_SnowMips16[level].width = width;
		d3_SnowMips16[level].height = height;
		d3_SnowMips16[level].format = d3_SnowMips16[8].format;
		d3_SnowMips16[level].pitch = d3_SnowMips16[level].width * 2;
		d3_SnowMips16[level].pixels =
			m_alloc(d3_SnowMips16[level].height * d3_SnowMips16[level].pitch, "d3t:SnowMipMap16");
		if (d3_SnowMips16[level].pixels == 0) {
			return;
		}
		d3_ScaleSurface(&d3_SnowMips16[level], &d3_SnowMips16[8]);
	}
	d3_SnowMips32[8].size = 124;
	d3_SnowMips32[8].width = 256;
	d3_SnowMips32[8].height = 256;
	d3_SnowMips32[8].format.size = 32;
	d3_SnowMips32[8].format.flags = 64;
	d3_SnowMips32[8].format.four_cc = 0;
	d3_SnowMips32[8].format.bit_count = 32;
	d3_SnowMips32[8].format.red_mask = 0xff0000;
	d3_SnowMips32[8].format.green_mask = 0xff00;
	d3_SnowMips32[8].format.blue_mask = 0xff;
	d3_SnowMips32[8].format.alpha_mask = 0;
	d3_SnowMips32[8].pitch = 1024;
	d3_SnowMips32[8].pixels = m_alloc(262144, "d3t:SnowMipMap32");
	if (d3_SnowMips32[8].pixels == 0) {
		return;
	}
	d3_ConvertSurfaceFormat(&d3_SnowMips32[8], palette, &descriptor, palette);
	for (level = 0; level < 8; level++) {
		width = 1 << level;
		height = 1 << level;
		d3_SnowMips32[level].size = 124;
		d3_SnowMips32[level].width = width;
		d3_SnowMips32[level].height = height;
		d3_SnowMips32[level].format = d3_SnowMips32[8].format;
		d3_SnowMips32[level].pitch = d3_SnowMips32[level].width * 4;
		d3_SnowMips32[level].pixels =
			m_alloc(d3_SnowMips32[level].height * d3_SnowMips32[level].pitch, "d3t:SnowMipMap32");
		if (d3_SnowMips32[level].pixels == 0) {
			return;
		}
		d3_ScaleSurface(&d3_SnowMips32[level], &d3_SnowMips32[8]);
	}
	if (texture != 0) {
		surface = texture->com60;
		d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(int**) surface)[32])(surface, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xf36,
				"snow_tex->surf->lpVtbl->Unlock(snow_tex->surf, NULL)"
			);
		}
		d3_ReleaseTexture(texture);
	}
	else {
		m_FreeTracked(descriptor.pixels);
		descriptor.pixels = 0;
	}
	temporary = m_alloc(262144, "d3t:SnowDitherTemp");
	if (temporary == 0) {
		return;
	}
	for (level = 0; level < 9; level++) {
		width = 1 << level;
		height = 1 << level;
		area = width * height;
		for (i = 0; i < area; i++) {
			temporary[i] = (rand() & 255);
		}
		for (pass = 0; pass < 4; pass++) {
			for (row = 0; row < height; row++) {
				for (column = 0; column < width; column++) {
					above = &temporary[(row - 1) * width + column];
					below = &temporary[(row + 1) * width + column];
					pixel = &temporary[row * width + column];
					sum = *pixel;
					samples = 1;
					if (column > 0) {
						sum += pixel[-1];
						samples++;
					}
					if (column < width - 1) {
						sum += pixel[1];
						samples++;
					}
					if (row > 0) {
						sum += *above;
						samples++;
					}
					if (row < height - 1) {
						sum += *below;
						samples++;
					}
					*pixel = sum / samples;
				}
			}
		}
		minimum = 1.0e35f;
		maximum = -1.0e35f;
		for (i = 0; i < area; i++) {
			if (temporary[i] < minimum) {
				minimum = temporary[i];
			}
			if (maximum < temporary[i]) {
				maximum = temporary[i];
			}
		}
		negative_minimum = -minimum;
		scale = 255.0f / (maximum - minimum);
		for (i = 0; i < area; i++) {
			value = (negative_minimum + temporary[i]) * scale;
			temporary[i] = __min(__max(0.0f, value), 255.0f);
		}
		{
			SNOW_SURFACE_DESC* desc = &d3_SnowDither[level];
			desc->size = 124;
			desc->width = width;
			desc->height = height;
		}
		d3_SnowDither[level].format.flags = 32;
		d3_SnowDither[level].format.bit_count = 8;
		d3_SnowDither[level].pitch = width;
		d3_SnowDither[level].pixels = m_alloc(width * width, "d3t:SnowDither");
		if (d3_SnowDither[level].pixels == 0) {
			return;
		}
		for (i = 0; i < area; i++) {
			((unsigned char*) d3_SnowDither[level].pixels)[i] = temporary[i];
		}
	}
	m_FreeTracked(temporary);
}
