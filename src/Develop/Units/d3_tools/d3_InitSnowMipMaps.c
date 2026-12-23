/* clang-format off */
#include <stdlib.h>
#include <string.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_object.h"
extern int d3d_UsedTexFormat[20];
extern unsigned int d3t_SnowMipMaps16[9][31];
extern unsigned int d3t_SnowMipMaps32[9][31];
extern unsigned int d3t_SnowMipMaps8[9][31];
extern unsigned int d3t_SnowMipMaps[9][31];
/* clang-format on */

unsigned char d3_SetTextureColorKey(SCENE_RESOURCE*, unsigned char);
void* m_alloc(int, const char*);
void m_FreeTracked(void*);

/* ADDRESS: GOLD 0x00416980 */
/* ADDRESS: GOLDDE 0x00416980 */
void d3_InitSnowMipMaps(void)
{
	unsigned int descriptor[31];
	char palette[4096];
	SCENE_RESOURCE* texture;
	void* surface;
	void* palette_object;
	unsigned int* mip;
	float* temporary;
	float* current;
	float* pixel;
	float* above;
	float* below;
	char* q;
	int n;
	int size;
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
			goto release_texture;
		}
		q = (char*) descriptor;
		n = sizeof(descriptor);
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
		descriptor[0] = 124;
		surface = texture->com60;
		d3d_LastResult =
			((int(__stdcall*)(void*, void*, void*, int, void*))(*(int**) surface)[25])(surface, 0, descriptor, 0x11, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xea5,
				"snow_tex->surf->lpVtbl->Lock(snow_tex->surf, 0, &snow_ddsd, DDLOCK_WAIT|DDLOCK_READONLY, NULL)"
			);
			if (d3d_LastResult != 0) {
				goto release_texture;
			}
		}
		if (descriptor[19] & 0x20) {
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
					goto release_texture;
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
	goto allocate_source;
release_texture:
	d3_ReleaseTexture(texture);
	texture = 0;
allocate_source:
	descriptor[0] = 124;
	descriptor[3] = 256;
	descriptor[2] = 256;
	descriptor[18] = 32;
	descriptor[19] = 32;
	descriptor[20] = 0;
	descriptor[21] = 0;
	descriptor[22] = 0;
	descriptor[23] = 0;
	descriptor[24] = 0;
	descriptor[25] = 0;
	descriptor[4] = 256;
	descriptor[9] = (unsigned int) m_alloc(65536, "d3t:snow_ddsd");
	if (descriptor[9] == 0) {
		return;
	}
source_ready:
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[0] = 124;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[3] = 256;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[2] = 256;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[18] = 32;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[19] = 32;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[20] = 0;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[21] = 8;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[22] = 0;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[23] = 0;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[24] = 0;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[25] = 0;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[4] = 256;
	((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[9] = (unsigned int) m_alloc(65536, "d3t:SnowMipMap8");
	if (((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0))[9] == 0) {
		return;
	}
	d3_ConvertSurfaceFormat((unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0), palette, descriptor, palette);
	for (n = 0, mip = (unsigned int*) d3t_SnowMipMaps8; (int) mip < ((int) d3t_SnowMipMaps8 + 0x3e0); n++, mip += 31) {
		size = 1 << n;
		mip[0] = 124;
		mip[2] = size;
		mip[3] = size;
		memcpy(mip + 18, (void*) ((char*) d3t_SnowMipMaps8 + 0x428), 32);
		mip[4] = size;
		mip[9] = (unsigned int) m_alloc(size * size, "d3t:SnowMipMap8");
		if (mip[9] == 0) {
			return;
		}
		d3_ScaleSurface(mip, (unsigned int*) ((char*) d3t_SnowMipMaps8 + 0x3e0));
	}
	((unsigned int*) ((char*) d3t_SnowMipMaps16 + 0x3e0))[0] = 124;
	((unsigned int*) ((char*) d3t_SnowMipMaps16 + 0x3e0))[3] = 256;
	((unsigned int*) ((char*) d3t_SnowMipMaps16 + 0x3e0))[2] = 256;
	memcpy((unsigned int*) ((char*) d3t_SnowMipMaps16 + 0x3e0) + 18, (void*) ((int) &d3d_UsedTexFormat + 0x2c), 32);
	((unsigned int*) ((char*) d3t_SnowMipMaps16 + 0x3e0))[4] = 512;
	((unsigned int*) ((char*) d3t_SnowMipMaps16 + 0x3e0))[9] = (unsigned int) m_alloc(131072, "d3t:SnowMipMap16");
	if (((unsigned int*) ((char*) d3t_SnowMipMaps16 + 0x3e0))[9] == 0) {
		return;
	}
	d3_ConvertSurfaceFormat((unsigned int*) ((char*) d3t_SnowMipMaps16 + 0x3e0), palette, descriptor, palette);
	for (n = 0, mip = (unsigned int*) d3t_SnowMipMaps16; (int) mip < ((int) d3t_SnowMipMaps16 + 0x3e0);
		 n++, mip += 31) {
		size = 1 << n;
		mip[0] = 124;
		mip[2] = size;
		mip[3] = size;
		memcpy(mip + 18, (void*) ((char*) d3t_SnowMipMaps16 + 0x428), 32);
		mip[4] = size * 2;
		mip[9] = (unsigned int) m_alloc(size * size * 2, "d3t:SnowMipMap16");
		if (mip[9] == 0) {
			return;
		}
		d3_ScaleSurface(mip, (unsigned int*) ((char*) d3t_SnowMipMaps16 + 0x3e0));
	}
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[2] = 256;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[3] = 256;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[0] = 124;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[18] = 32;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[19] = 64;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[20] = 0;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[21] = 32;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[22] = 0xff0000;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[23] = 0xff00;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[24] = 0xff;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[25] = 0;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[4] = 1024;
	((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[9] = (unsigned int) m_alloc(262144, "d3t:SnowMipMap32");
	if (((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0))[9] == 0) {
		return;
	}
	d3_ConvertSurfaceFormat((unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0), palette, descriptor, palette);
	for (n = 0, mip = (unsigned int*) d3t_SnowMipMaps32; (int) mip < ((int) d3t_SnowMipMaps32 + 0x3e0);
		 n++, mip += 31) {
		size = 1 << n;
		mip[0] = 124;
		mip[2] = size;
		mip[3] = size;
		memcpy(mip + 18, (void*) ((char*) d3t_SnowMipMaps32 + 0x428), 32);
		mip[4] = size * 4;
		mip[9] = (unsigned int) m_alloc(size * size * 4, "d3t:SnowMipMap32");
		if (mip[9] == 0) {
			return;
		}
		d3_ScaleSurface(mip, (unsigned int*) ((char*) d3t_SnowMipMaps32 + 0x3e0));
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
		m_FreeTracked((void*) descriptor[9]);
		descriptor[9] = 0;
	}
	temporary = m_alloc(262144, "d3t:SnowDitherTemp");
	if (temporary == 0) {
		return;
	}
	for (n = 0, mip = (unsigned int*) d3t_SnowMipMaps; (int) mip < ((int) &d3t_SnowMipMaps + 0x45c); n++, mip += 31) {
		size = 1 << n;
		area = size * size;
		for (i = 0; i < area; i++) {
			temporary[i] = (rand() & 255);
		}
		for (pass = 4; pass != 0; pass--) {
			current = temporary;
			above = temporary - size;
			below = temporary + size;
			for (row = 0; row < size; row++) {
				pixel = current;
				for (column = 0; column < size; column++) {
					sum = *pixel;
					samples = 1;
					if (column > 0) {
						sum += pixel[-1];
						samples = 2;
					}
					if (column < size - 1) {
						sum += pixel[1];
						samples++;
					}
					if (row > 0) {
						sum += *above;
						samples++;
					}
					if (row < size - 1) {
						sum += *below;
						samples++;
					}
					*pixel++ = (sum / samples);
					above++;
					below++;
				}
				current += size;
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
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (0.0f > value) {
				value = 0.0f;
			}
			else if (!(value < 255.0f)) {
				value = 255.0f;
			}
			else if (!(0.0f <= value)) {
				value = 0.0f;
			}
			temporary[i] = value;
		}
		mip[0] = 124;
		mip[3] = size;
		mip[2] = size;
		mip[19] = 32;
		mip[21] = 8;
		mip[4] = size;
		mip[9] = (unsigned int) m_alloc(size * size, "d3t:SnowDither");
		if (mip[9] == 0) {
			return;
		}
		for (i = 0; i < area; i++) {
			((unsigned char*) mip[9])[i] = temporary[i];
		}
	}
	m_FreeTracked(temporary);
}
