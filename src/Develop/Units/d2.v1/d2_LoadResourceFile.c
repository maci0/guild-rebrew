#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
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

int d2_GetResourceKind(char* p);
D2_SHAPE_ENTRY* d2_GetBankEntry(char* p, int i);

/* Loads one entry from the named resource file into the shared entry table,
 * appending one sub-entry per sub-resource for the multi-part kinds. */
/* ADDRESS: GOLDTL 0x00473400 */
int d2_LoadResourceFile(char* path, char* name)
{
	int size;
	FILE* f;
	char* buf;
	int index;
	int save;
	int i;
	int kind;

	f = fopen(path, str_rb);
	fseek(f, 0, 2);
	size = ftell(f);
	buf = malloc(size);
	fseek(f, 0, 0);
	fread(buf, size, 1, f);
	save = index = d2_ResourceCount;
	((VfsEntry*) d2_FileObjTable)[index].kind = d2_GetResourceKind(buf) & 0xff;
	kind = ((VfsEntry*) d2_FileObjTable)[index].kind;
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
	i = ((VfsEntry*) d2_FileObjTable)[index].kind;
	if (i == 5 || i == 8) {
		int base;
		base = index;
		i = 0;
		if ((int) *(unsigned short*) (buf + 4) - 1 > i) {
			do {
				D2_SHAPE_ENTRY* p;
				index++;
				i++;
				((VfsEntry*) d2_FileObjTable)[index].offset = 0;
				*(int*) ((VfsEntry*) d2_FileObjTable)[index].name = str_ellipsis;
				p = d2_GetBankEntry(buf, i);
				((VfsEntry*) d2_FileObjTable)[index].w50 = p->f_2.s16;
				((VfsEntry*) d2_FileObjTable)[index].w52 = p->f_6.s16;
				((VfsEntry*) d2_FileObjTable)[index].kind = ((VfsEntry*) d2_FileObjTable)[save].kind;
				((VfsEntry*) d2_FileObjTable)[index].parent = base;
			} while (i < (int) *(unsigned short*) (buf + 4) - 1);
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
