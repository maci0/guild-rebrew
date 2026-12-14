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
#if defined(REBREW_GOLD)
	char pad[0x90];
#else
	char pad[0x50];
#endif
	int x;
	int y;
	int z;
} FLOOR_OBJ;

#include "Develop/DieGildeAddOn/game/game_data.h"
int ReportClientMessage(char*);
char* vfs_ReadCString(char*, char*);
int vfs_ReadByte(char*, char*);
int vfs_ReadDwordTL(char*, int*);
int vfs_ReadDword(char*, float*);
int ReadVfsFourDwords(char*, void*);
int vfs_ReadVec3(char*, void*);
int bio_rd_array_quick(char*, int, int*);
void* m_alloc(int, char*);
void m_FreeTracked(void*);
int d3_LoadOrReuseTexture(char*, FLOOR_COLOR_BITS, unsigned char, unsigned int);
#if defined(REBREW_GOLD)
int d3_LoadTextureSurfaceTl(int, int);
#else
int d3_LoadTextureSurfaceTl(int);
#endif
char* d3_LoadFloorPatch(char*);

/* ADDRESS: GOLD 0x0044b920 */
/* ADDRESS: GOLDTL 0x00447e30 */
/* ADDRESS: GOLDDE 0x0043f5b0 */
int d3_int_io_LoadFloor(char* stream, unsigned int version)
{
	FLOOR_DESC desc;
	char skip[0x100];
	char flag;
	int i;
	int saved;
	int last;
	FLOOR_VEC3 tri;
	int handle;

	FLOOR_OBJ* obj;
	char kind;

	unsigned char b1;
	unsigned char b2;
	FLOOR_COLOR_BITS bits;

	last = 0;
	obj = 0;
	if (version >= 0x3a6c0009) {
		{
			void* fill_dst;
			int fill_size;
			fill_dst = &desc;
			fill_size = sizeof(desc);
			__asm {
				mov edi, fill_dst
				mov ebx, fill_size
				xor eax, eax
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short L447e30fill
				rep stosb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep stosd
			L447e30fill:
				add ecx, ebx
				rep stosb
			}
		}
		vfs_ReadCString(stream, desc.name);
		if (desc.name[0] != 0 && version >= 0x3a6c00ad) {
			vfs_ReadDwordTL(stream, &desc.listA);
			bio_rd_array_quick(stream, desc.listA, &desc.listB);
			if (version >= 0x3a6c00bb) {
				bio_rd_array_quick(stream, desc.listA * 4, &desc.listC);
			}
		}
		if (version >= 0x3a6c00aa) {
			vfs_ReadByte(stream, &flag);
			if (flag != 0) {
				vfs_ReadDwordTL(stream, &desc.count);
				if (desc.count > 0) {
					if (version >= 0x3a6c00ad) {
						bio_rd_array_quick(stream, desc.listA, &desc.listD);
					}
					desc.recs = m_alloc(desc.count * 0x158, "d3_int_io:FloorWaterRegions");
					saved = 0;

					while (saved < desc.count) {
						char recName[0x40];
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
#if defined(REBREW_GOLD)
								d3_LoadTextureSurfaceTl(last, 0);
#else
								d3_LoadTextureSurfaceTl(last);
#endif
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
						} else {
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
							vfs_ReadDwordTL(stream, &handle); desc.recs[saved].tail = handle;
						} else {
							desc.recs[saved].tail = 0;
						}
						saved++;

					}
				}
			}
		}
		vfs_ReadCString(stream, desc.texture);
		if (version >= 0x3a6c00ad && desc.texture[0] != 0) {
			bio_rd_array_quick(stream, desc.listA, &desc.listE);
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
		} else {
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
		obj = (FLOOR_OBJ*) d3_LoadFloorPatch((char*) &desc);
		if (version >= 0x3a6c000e) {
			vfs_ReadVec3(stream, &tri);
			if (obj != 0) {
				obj->x = tri.x;
				obj->y = tri.y;
				obj->z = tri.z;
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
			return (int) obj;
		}
	} else {
		ReportClientMessage("Incompatible Floor-Versions... Sorry!");
	}
	return (int) obj;
}
