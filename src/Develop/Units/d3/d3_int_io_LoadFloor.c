#include <string.h>

/*
 * Versioned binary record loader for the "kugel" scene description.
 *
 * The stream is read sequentially and the version word decides which fields
 * exist. A leading name selects an object; optional byte/dword tables follow
 * for newer versions, then a record array of 0x158 bytes per entry. Each
 * record carries two equal handles, a two bit field packed across four bytes,
 * three floats and two 16 byte blocks, plus a trailing dword from the newest
 * format. The older formats scale the first block by dat_662a68 and default
 * the middle float to 63.0. Strings are read NUL terminated into 0x40 byte
 * slots.
 */

/* Same layout as the Col argument of d3_LoadOrReuseTexture (GOLDTL 0x0045c5b0). */
typedef struct FLOOR_COLOR_BITS {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} FLOOR_COLOR_BITS;

typedef struct FLOOR_WATER_REC {
	int h0;
	int h1;
	FLOOR_COLOR_BITS bits;
	float f0c;
	float f10;
	float f14;
	float block[4];
	int extra[4];
	char pad[0x11c];
	int tail;
} FLOOR_WATER_REC;

typedef struct FLOOR_DESC {
	char name[0x40];
	int listB;
	int listD;
	char texture[0x40];
	int listE;
	int listC;
	float scale;
	float height;
	int count;
	int listA;
	FLOOR_WATER_REC* recs;
	char strings[8][0x40];
} FLOOR_DESC;

typedef struct FLOOR_VEC3 {
	int x;
	int y;
	int z;
} FLOOR_VEC3;

typedef struct FLOOR_OBJ {
	char pad[0x50];
	int x;
	int y;
	int z;
} FLOOR_OBJ;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
int ReportMessage(char*);
char* vfs_ReadCString(char*, char*);
int vfs_ReadByte(char*, char*);
#ifdef REBREW_GOLD
int vfs_ReadDword(char*, void*);
#define vfs_ReadDwordTL vfs_ReadDword
#else
int vfs_ReadDwordTL(char*, int*);
int vfs_ReadDword(char*, float*);
#endif
int ReadVfsFourDwords(char*, void*);
int vfs_ReadVec3(char*, void*);
int d3_LoadOrReuseTexture(char* name, FLOOR_COLOR_BITS style, unsigned char flags, unsigned int control);
#ifdef REBREW_GOLD
void d3_LoadTextureSurface(int texture, int selector);
char* d3_LoadFloorPatchFromSpec(char*);
#define LOAD_TEXTURE_SURFACE(texture) d3_LoadTextureSurface(texture, 0)
#define d3_LoadFloorPatch d3_LoadFloorPatchFromSpec
#else
int d3_LoadTextureSurface(int texture);
#define LOAD_TEXTURE_SURFACE(texture) d3_LoadTextureSurface(texture)
char* d3_LoadFloorPatch(char*);
#endif

/* ADDRESS: GOLD 0x0044b920 */
/* ADDRESS: GOLDDE 0x0044b920 */
/* ADDRESS: GOLDTL 0x00447e30 */
/* ADDRESS: GOLDDETL 0x0043f5b0 */
int d3_int_io_LoadFloor(char* stream, unsigned int version)
{
	typedef struct FLOOR_VECTOR4 {
		float x;
		float y;
		float z;
		float w;
	} FLOOR_VECTOR4;
	typedef struct FLOOR_PATCH_OBJ {
#ifdef REBREW_GOLD
		char pad[0x90];
#else
		char pad[0x50];
#endif
		FLOOR_VECTOR4 position;
	} FLOOR_PATCH_OBJ;
	int result;
	FLOOR_DESC desc;
	char skip[0x100];
	int i;
	int saved;
	int last;

	FLOOR_PATCH_OBJ* obj;

	FLOOR_COLOR_BITS bits;

	last = 0;
	obj = 0;
	if (version >= 0x3a6c0009) {
		{
			void* fill_dst;
			int fill_size;
			fill_size = sizeof(desc);
			fill_dst = &desc;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill_dst);
				int fill_len_ = (int) (fill_size);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, fill_dst     ; edi = destination
				mov ebx, fill_size    ; ebx = byte count
				xor eax, eax          ; fill value 0
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short L447e30fill ; too short for the aligned path: do it all bytewise
				rep stosb             ; fill one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep stosd             ; fill four bytes at a time
			L447e30fill:
				add ecx, ebx          ; ecx = remaining bytes
				rep stosb             ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		vfs_ReadCString(stream, desc.name);
		if (desc.name[0] != 0 && version >= 0x3a6c00ad) {
			vfs_ReadDwordTL(stream, &desc.listA);
			bio_rd_array_quick(stream, desc.listA, (void**) &desc.listB);
			if (version >= 0x3a6c00bb) {
				bio_rd_array_quick(stream, desc.listA * 4, (void**) &desc.listC);
			}
		}
		if (version >= 0x3a6c00aa) {
			char flag;

			vfs_ReadByte(stream, &flag);
			if (flag != 0) {
				vfs_ReadDwordTL(stream, &desc.count);
				if (desc.count > 0) {
					if (version >= 0x3a6c00ad) {
						bio_rd_array_quick(stream, desc.listA, (void**) &desc.listD);
					}
					desc.recs = m_alloc(desc.count * 0x158, "d3_int_io:FloorWaterRegions");
					saved = 0;

					while (saved < desc.count) {
						char recName[0x40];
						char kind;
						unsigned char b1;
						unsigned char b2;
						last = 0;

						vfs_ReadCString(stream, recName);
						vfs_ReadByte(stream, &kind);
						vfs_ReadByte(stream, (char*) &b1);
						vfs_ReadByte(stream, (char*) &b2);
						if (recName[0] != 0) {
							memset(&bits, 0, sizeof(bits));
							bits.a = 0x7f;
							last = d3_LoadOrReuseTexture(recName, bits, (((b1 & 0x0f) << 2) | (b2 & 1)), 0);
							if (last != 0) {
								LOAD_TEXTURE_SURFACE(last);
							}
						}
						memset(&bits, 0, sizeof(bits));
						vfs_ReadByte(stream, &flag);
						bits.a = flag;
						vfs_ReadByte(stream, &flag);
						bits.b = flag;
						vfs_ReadByte(stream, &flag);
						bits.c0 = flag;
						vfs_ReadByte(stream, &flag);
						bits.c1 = flag;
						desc.recs[saved].h1 = last;
						desc.recs[saved].h0 = last;
						desc.recs[saved].bits = bits;
						if (version >= 0x3a6c00b6) {
							vfs_ReadDword(stream, &desc.recs[saved].f14);
						}
						else {
							desc.recs[saved].f14 = 63.0f;
						}
						vfs_ReadDword(stream, &desc.recs[saved].f0c);
						vfs_ReadDword(stream, &desc.recs[saved].f10);
						ReadVfsFourDwords(stream, desc.recs[saved].block);
						if (version < 0x3a6c00ac) {
							desc.recs[saved].block[0] *= 0.33333334f;
							desc.recs[saved].block[1] *= 0.33333334f;
							desc.recs[saved].block[2] *= 0.33333334f;
							desc.recs[saved].block[3] *= 0.33333334f;
						}
						ReadVfsFourDwords(stream, desc.recs[saved].extra);
						if (version >= 0x3a6c00b9) {
							int handle;

							vfs_ReadDwordTL(stream, &handle);
							desc.recs[saved].tail = handle;
						}
						else {
							desc.recs[saved].tail = 0;
						}
						saved++;
					}
				}
			}
		}
		vfs_ReadCString(stream, desc.texture);
		if (version >= 0x3a6c00ad && desc.texture[0] != 0) {
			bio_rd_array_quick(stream, desc.listA, (void**) &desc.listE);
		}
		if (version <= 0x3a6c000f) {
			for (i = 0; i < 5; i++) {
				vfs_ReadCString(stream, skip);
			}
		}
		if (version >= 0x3a6c00b0) {
			for (i = 0; i < 8; i++) {
				vfs_ReadCString(stream, desc.strings[i]);
			}
		}
		else {
			for (i = 0; i < 6; i++) {
				vfs_ReadCString(stream, desc.strings[i]);
			}
		}
		vfs_ReadDword(stream, &desc.scale);
		vfs_ReadDword(stream, &desc.height);
		if (version <= 0x3a6c000f) {
			for (i = 0; i < 0x100; i++) {
				vfs_ReadCString(stream, skip);
			}
		}
		obj = (FLOOR_PATCH_OBJ*) d3_LoadFloorPatch((char*) &desc);
		if (version >= 0x3a6c000e) {
			FLOOR_VECTOR4 tri;

			vfs_ReadVec3(stream, &tri);
			if (obj != 0) {
				obj->position.x = tri.x;
				obj->position.y = tri.y;
				obj->position.z = tri.z;
			}
		}
		if (desc.recs != 0) {
			m_FreeTracked(desc.recs);
			desc.recs = 0;
		}
		if (desc.listE != 0) {
			m_FreeTracked((void*) desc.listE);
			desc.listE = 0;
		}
		if (desc.listD != 0) {
			m_FreeTracked((void*) desc.listD);
			desc.listD = 0;
		}
		if (desc.listB != 0) {
			m_FreeTracked((void*) desc.listB);
			desc.listB = 0;
		}
		if (desc.listC != 0) {
			m_FreeTracked((void*) desc.listC);
			desc.listC = 0;
			result = (int) obj;
			goto done;
		}
	}
	else {
		ReportMessage("Incompatible Floor-Versions... Sorry!");
	}
	result = (int) obj;
done:
	return result;
}
