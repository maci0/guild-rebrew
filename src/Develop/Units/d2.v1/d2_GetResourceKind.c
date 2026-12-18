/* clang-format off */
#include <string.h>
/* clang-format on */
typedef struct {
	unsigned char bytes[3];
} RECORD3;

/* ADDRESS: GOLDTL 0x00473360 */
char d2_GetResourceKind(char* buf)
{
	union {
		char shape[9];
		RECORD3 record;
	} u;
	int tag;
	char kind;

	if (buf == 0) {
		return 0;
	}
	memset(u.shape, 0, 9);
	u.shape[8] = 0;
	memcpy(u.shape, buf, 8);
	u.shape[8] = 0;
	if (strcmp(u.shape, "SHAPBANK") == 0) {
		if (*(int*) buf == 0 && *(unsigned short*) (buf + 4) > 1) {
			return 5;
		}
		tag = *(int*) buf;
		if (tag == 1) {
			return 4;
		}
		if (tag == 2) {
			return 7;
		}
		kind = tag == 3 ? 8 : 1;
		return kind;
	}
	u.record = *(RECORD3*) buf;
	kind = u.record.bytes[2] == 2 ? 17 : 0;
	return kind;
}

/* clang-format off */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern char str_rb[3];
typedef struct VfsEntry {
	char name[0x30];
	int offset;
	void* data;
	int size;
	int kind;
	int refs;
	unsigned char flags;
	char pad45[3];
	int stamp;
	int parent;
	short w50;
	short w52;
} VfsEntry;
/* SIZE 0x54 */

extern int d2_ResourceCount;
extern int str_ellipsis;

D2_SHAPE_ENTRY* d2_GetBankEntry(char* p, int i);

/* Loads one entry from the named resource file into the shared entry table,
 * appending one sub-entry per sub-resource for the multi-part kinds. */
/* ADDRESS: GOLDTL 0x00473400 */
int d2_LoadResourceFile(char* path, char* name)
{
	int size;
	FILE* f;
	char* buf;
	int kind;
	int index;
	int save;
	int base;

	f = fopen(path, str_rb);
	fseek(f, 0, 2);
	size = ftell(f);
	buf = malloc(size);
	fseek(f, 0, 0);
	fread(buf, size, 1, f);
	index = d2_ResourceCount;
	save = index;
	kind = ((VfsEntry*) d2_FileObjTable)[index].kind = d2_GetResourceKind(buf) & 0xff;
	if (kind == 1 || kind == 5 || kind == 4 || kind == 8) {
		D2_SHAPE_ENTRY* p;
		p = d2_GetBankEntry(buf, 0);
		((VfsEntry*) d2_FileObjTable)[index].w50 = p->f_2.s16;
		((VfsEntry*) d2_FileObjTable)[index].w52 = p->f_6.s16;
		((VfsEntry*) d2_FileObjTable)[index].parent = index;
	}
	if (kind == 0x11) {
		((VfsEntry*) d2_FileObjTable)[index].w50 = *(short*) (buf + 0xc);
		((VfsEntry*) d2_FileObjTable)[index].w52 = *(short*) (buf + 0xe);
	}
	((VfsEntry*) d2_FileObjTable)[index].size = size;
	strcpy(((VfsEntry*) d2_FileObjTable)[index].name, name);
	((VfsEntry*) d2_FileObjTable)[index].flags |= 1;
	((VfsEntry*) d2_FileObjTable)[index].flags &= 0xfd;
	kind = ((VfsEntry*) d2_FileObjTable)[index].kind;
	if (kind == 5 || kind == 8) {
		base = index;
		for (size = 0; size < (int) *(unsigned short*) (buf + 4) - 1;) {
			D2_SHAPE_ENTRY* p;
			index++;
			((VfsEntry*) d2_FileObjTable)[index].offset = 0;
			*(int*) ((VfsEntry*) d2_FileObjTable)[index].name = str_ellipsis;
			size++;
			p = d2_GetBankEntry(buf, size);
			((VfsEntry*) d2_FileObjTable)[index].w50 = p->f_2.s16;
			((VfsEntry*) d2_FileObjTable)[index].w52 = p->f_6.s16;
			((VfsEntry*) d2_FileObjTable)[index].kind = ((VfsEntry*) d2_FileObjTable)[base].kind;
			((VfsEntry*) d2_FileObjTable)[index].parent = base;
		}
	}
	free(buf);
	fclose(f);
	d2_ResourceCount = index;
	return d2_Show(save, path);
}
unsigned char _dpad_770ae8[6680];
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_6b89e4[4];
#endif
