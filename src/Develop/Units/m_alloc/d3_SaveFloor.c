#include "Develop/Units/vfs/vfs.h"
// SIZE 0x60
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"
typedef struct {
	char pad0[0x54];
	unsigned char f54;
	char pad55[9];
	unsigned char f5e;
	char pad5f[1];
} FLOOR_MODEL_HDR;

// SIZE 0x158
typedef struct {
	FLOOR_MODEL_HDR* model;
	int pad4;
	char b8;
	char b9;
	unsigned char flags;
	char padb;
	int c;
	int d;
	int e;
	int v18[4];
	int v28[4];
	char pad38[0x154 - 0x38];
	int f154;
} FLOOR_PART_REC;

extern char str_empty[];
extern char str_empty[];

void* __cdecl m_alloc(int size, const char* tag);
void __cdecl m_FreeTracked(void* p);
void __cdecl vfs_WriteByte(void* s, char v);
void __cdecl vfs_WriteDword(int, unsigned int);
void __cdecl vfs_WriteInt32(void* s, int v);
void __cdecl vfs_WriteInt(void* s, int v);
void __cdecl fcn_004011f0(int, unsigned char);

#define PART(i) ((*(FLOOR_PART_REC**) (o + 0x7da0))[i])

#if defined(REBREW_GOLD)
void __cdecl vfs_WriteCString(int, char*);
int __cdecl vfs_WriteArray(int, int, int, int);
void __cdecl vfs_WriteVec3(int, int*);

/* ADDRESS: GOLD 0x0044a770 */
void __cdecl d3_SaveFloor(int stream, char* model)
{
    char* name;
    char* row;
    char* object;
    int index;
    int offset;
    int count;

    name = model + 0x19e4;
    vfs_WriteCString(stream, name);
    if (*name) {
        count = ((D3_FLOOR_GOLD*) model)->f_0.s32;
        vfs_WriteDword(stream, count);
        count = ((D3_FLOOR_GOLD*) model)->f_0.s32;
        vfs_WriteArray(stream, count, count, ((D3_FLOOR_GOLD*) model)->f_10.s32);
        count = ((D3_FLOOR_GOLD*) model)->f_0.s32;
        vfs_WriteArray(stream, count * 4, count, ((D3_FLOOR_GOLD*) model)->f_20.s32);
        fcn_004011f0(stream, ((D3_FLOOR_GOLD*) model)->f_18.s32 != 0);
        if (((D3_FLOOR_GOLD*) model)->f_18.s32) {
            vfs_WriteDword(stream, ((D3_FLOOR_GOLD*) model)->f_1c6d);
            if (0 < ((D3_FLOOR_GOLD*) model)->f_1c6d) {
                count = ((D3_FLOOR_GOLD*) model)->f_0.s32;
                vfs_WriteArray(stream, count, count, ((D3_FLOOR_GOLD*) model)->f_18.s32);
            }
            index = 0;
            while (index < ((D3_FLOOR_GOLD*) model)->f_1c6d) {
                offset = index * 0x158;
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                object = *(char**) row;
                if (object) {
                    vfs_WriteCString(stream, object);
                    fcn_004011f0(stream, 0);
                    row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                    object = *(char**) row;
                    fcn_004011f0(stream, object[0x72] & 0xf);
                    row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                    object = *(char**) row;
                    fcn_004011f0(stream, object[0x68] & 1);
                } else {
                    vfs_WriteCString(stream, str_empty);
                    fcn_004011f0(stream, 0);
                    fcn_004011f0(stream, 0);
                    fcn_004011f0(stream, 0);
                }
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                fcn_004011f0(stream, row[8]);
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                fcn_004011f0(stream, row[9]);
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                fcn_004011f0(stream, row[0xa] & 1);
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                fcn_004011f0(stream, ((unsigned char) row[0xa] >> 1) & 1);
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                vfs_WriteDword(stream, *(unsigned int*) (row + 0x14));
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                vfs_WriteDword(stream, *(unsigned int*) (row + 0xc));
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                vfs_WriteDword(stream, *(unsigned int*) (row + 0x10));
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                vfs_WriteVec4(stream, (int*) (row + 0x18));
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                vfs_WriteVec4(stream, (int*) (row + 0x28));
                row = ((D3_FLOOR_GOLD*) model)->f_19e0.p + offset;
                vfs_WriteDword(stream, *(unsigned int*) (row + 0x154));
                index++;
            }
        }
    } else {
        fcn_004011f0(stream, 0);
    }
    vfs_WriteCString(stream, model + 0x1a24);
    if (model[0x1a24]) {
        count = ((D3_FLOOR_GOLD*) model)->f_0.s32;
        vfs_WriteArray(stream, count, count, ((D3_FLOOR_GOLD*) model)->f_14);
    }
    name = model + 0x1a64;
    count = 8;
    do {
        vfs_WriteCString(stream, name);
        name += 0x40;
    } while (--count);
    vfs_WriteDword(stream, ((D3_FLOOR_GOLD*) model)->f_a0.u32);
    vfs_WriteDword(stream, ((D3_FLOOR_GOLD*) model)->f_c4.u32);
    vfs_WriteVec3(stream, (int*) (model + 0x90));
}
#else
void __cdecl vfs_WriteCString(void* s, void* str);
void __cdecl vfs_WriteVec3(void* s, void* v);

/* ADDRESS: GOLDTL 0x004469e0 */
/* ADDRESS: GOLDDE 0x0043e440 */
void __cdecl d3_SaveFloor(void* s, char* o)
{
	void* buf;
	int i;

	vfs_WriteCString(s, o + 0x7da4);
	if (o[0x7da4] != 0) {
		vfs_WriteInt(s, ((D3_FLOOR_TL*) o)->f_0);
		vfs_WriteArray(s, ((D3_FLOOR_TL*) o)->f_0, ((D3_FLOOR_TL*) o)->f_0, ((D3_FLOOR_TL*) o)->f_10.vp);
		buf = m_alloc(((D3_FLOOR_TL*) o)->f_0 * ((D3_FLOOR_TL*) o)->f_0 * 4, "!d3:LOfs");
		vfs_WriteArray(s, ((D3_FLOOR_TL*) o)->f_0 * 4, ((D3_FLOOR_TL*) o)->f_0, buf);
		m_FreeTracked(buf);
		vfs_WriteByte(s, ((D3_FLOOR_TL*) o)->f_18.s32 != 0);
		if (((D3_FLOOR_TL*) o)->f_18.s32 != 0) {
			vfs_WriteInt(s, ((D3_FLOOR_TL*) o)->f_8035);
			if (((D3_FLOOR_TL*) o)->f_8035 > 0) {
				vfs_WriteArray(s, ((D3_FLOOR_TL*) o)->f_0, ((D3_FLOOR_TL*) o)->f_0, ((D3_FLOOR_TL*) o)->f_18.vp);
			}
			for (i = 0; i < ((D3_FLOOR_TL*) o)->f_8035; i++) {
				if (PART(i).model != 0) {
					vfs_WriteCString(s, PART(i).model);
					vfs_WriteByte(s, 0);
					vfs_WriteByte(s, PART(i).model->f5e & 0xf);
					vfs_WriteByte(s, PART(i).model->f54 & 1);
				} else {
					vfs_WriteCString(s, str_empty);
					vfs_WriteByte(s, 0);
					vfs_WriteByte(s, 0);
					vfs_WriteByte(s, 0);
				}
				vfs_WriteByte(s, PART(i).b8);
				vfs_WriteByte(s, PART(i).b9);
				vfs_WriteByte(s, PART(i).flags & 1);
				vfs_WriteByte(s, (PART(i).flags >> 1) & 1);
				vfs_WriteInt32(s, PART(i).e);
				vfs_WriteInt32(s, PART(i).c);
				vfs_WriteInt32(s, PART(i).d);
				vfs_WriteVec4(s, PART(i).v18);
				vfs_WriteVec4(s, PART(i).v28);
				vfs_WriteInt(s, PART(i).f154);
			}
		}
	} else {
		vfs_WriteByte(s, 0);
	}
	vfs_WriteCString(s, o + 0x7de4);
	if (o[0x7de4] != 0) {
		vfs_WriteArray(s, ((D3_FLOOR_TL*) o)->f_0, ((D3_FLOOR_TL*) o)->f_0, ((D3_FLOOR_TL*) o)->f_14.vp);
	}
	for (i = 0; i < 8; i++) {
		vfs_WriteCString(s, o + 0x7e24 + i * 0x40);
	}
	vfs_WriteInt32(s, ((D3_FLOOR_TL*) o)->f_60.s32);
	vfs_WriteInt32(s, ((D3_FLOOR_TL*) o)->f_84.s32);
	vfs_WriteVec3(s, o + 0x50);
}
#endif
