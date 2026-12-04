#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>

typedef struct
{
	char name[0x30];
	int ofs;
	char* data;
	int size;
	int fmt;
	char pad40[0x54 - 0x40];
} fcn_004659c0_Def;
// SIZE 0x54

extern int d2_ResourceCacheBytes;
extern int d2_ResourceCacheLimit;
extern FILE* d2_ResourceFile;
extern char d2_ResourceFilePath[];
extern int d2_ExcludedShapeCount;
extern char* d2_ExcludedShapeNames;
extern int d2_UseDxt5Textures;
extern char s_67d410[];
extern char s_67d3d4[];

int __cdecl vfs_EvictOldestCacheEntry(void);
char* __cdecl m_alloc(int size, char* tag);
char* __cdecl d2_BuildShapeBank(char* p);
void __cdecl m_FreeTracked(char* p);

/* ADDRESS: GOLDTL 0x004659c0 */
/* ADDRESS: GOLDDE 0x004595f0 */
int __cdecl d2_Show(int idx, char* path)
{
	int i;
	int save;
	char* old;
	char buf[0x80];

	if (((fcn_004659c0_Def*)d2_FileObjTable)[idx].data == 0) {
		while (((fcn_004659c0_Def*)d2_FileObjTable)[idx].size + d2_ResourceCacheBytes > d2_ResourceCacheLimit) {
			if (vfs_EvictOldestCacheEntry() == 0) {
				break;
			}
		}
		((fcn_004659c0_Def*)d2_FileObjTable)[idx].data = m_alloc(((fcn_004659c0_Def*)d2_FileObjTable)[idx].size, s_67d410);
		if (((fcn_004659c0_Def*)d2_FileObjTable)[idx].data == 0) {
			sprintf(buf, s_67d3d4, idx, &((fcn_004659c0_Def*)d2_FileObjTable)[idx]);
			return 0;
		}
		if (path != 0) {
			d2_ResourceFile = fopen(path, "rb");
		} else {
			d2_ResourceFile = fopen(d2_ResourceFilePath, "rb");
		}
		if (d2_ResourceFile == 0) {
			return 0;
		}
		fseek(d2_ResourceFile, ((fcn_004659c0_Def*)d2_FileObjTable)[idx].ofs, 0);
		fread(((fcn_004659c0_Def*)d2_FileObjTable)[idx].data, ((fcn_004659c0_Def*)d2_FileObjTable)[idx].size, 1, d2_ResourceFile);
		if (((fcn_004659c0_Def*)d2_FileObjTable)[idx].fmt < 0x10) {
			save = d2_UseDxt5Textures;
			for (i = 0; i < d2_ExcludedShapeCount; i++) {
				if (strcmpi(d2_ExcludedShapeNames + i * 0x30, ((fcn_004659c0_Def*)d2_FileObjTable)[idx].name) == 0) {
					d2_UseDxt5Textures = 0;
					break;
				}
			}
			old = ((fcn_004659c0_Def*)d2_FileObjTable)[idx].data;
			((fcn_004659c0_Def*)d2_FileObjTable)[idx].data = d2_BuildShapeBank(old);
			m_FreeTracked(old);
			d2_UseDxt5Textures = save;
		}
		d2_ResourceCacheBytes += ((fcn_004659c0_Def*)d2_FileObjTable)[idx].size;
	}
	fclose(d2_ResourceFile);
	return 1;
}
