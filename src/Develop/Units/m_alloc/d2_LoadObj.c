#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdio.h>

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

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern FILE* d2_ResourceFile;
extern char d2_ResourceFilePath[];

/* ADDRESS: GOLDTL 0x00465ba0 */
/* ADDRESS: GOLDDE 0x004597d0 */
char* d2_LoadObj(int idx, const char* path)
{
	char* buf;

	if (((VfsEntry*) d2_FileObjTable)[idx].flags & 2) {
		idx += d2_ResourceResolutionTier;
	}
	buf = m_alloc(((VfsEntry*) d2_FileObjTable)[idx].size, "d2:d2_LoadObj");
	if (path) {
		d2_ResourceFile = fopen(path, "rb");
	}
	else {
		d2_ResourceFile = fopen(d2_ResourceFilePath, "rb");
	}
	if (d2_ResourceFile == 0) {
		return 0;
	}
	fseek(d2_ResourceFile, ((VfsEntry*) d2_FileObjTable)[idx].offset, SEEK_SET);
	fread(buf, ((VfsEntry*) d2_FileObjTable)[idx].size, 1, d2_ResourceFile);
	fclose(d2_ResourceFile);
	return buf;
}
