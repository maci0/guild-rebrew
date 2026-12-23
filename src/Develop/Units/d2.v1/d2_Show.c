#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>

typedef struct {
	char name[0x30];
	int ofs;
	char* data;
	int size;
	int fmt;
	char pad40[0x54 - 0x40];
} D2_FILE_DEF;
/* SIZE 0x54 */

extern int d2_ResourceCacheBytes;
#ifdef REBREW_GOLD
extern unsigned int d2_ResourceCacheLimit;
extern int shp_ShapeBlendMode;
void* d2_ConvertShapeBankTo16(void* bank, int mode, int keepOriginal);
#else
extern int d2_ResourceCacheLimit;
#endif
extern FILE* d2_ResourceFile;
extern char d2_ResourceFilePath[];
extern int d2_ExcludedShapeCount;
extern char* d2_ExcludedShapeNames;
extern int d2_UseDxt5Textures;
extern char str_d2_d2_LoadObj[];
extern char str_d2_Show_Memory_could_not_be_allocated_for_objectID_i_s[];

/* vfs_EvictOldestCacheEntry and d2_BuildShapeBank: declared in m_alloc.h. */

/* ADDRESS: GOLDTL 0x004659c0 */
/* ADDRESS: GOLD 0x004688f0 */
/* ADDRESS: GOLDDE 0x00468900 */
/* ADDRESS: GOLDDETL 0x004595f0 */
int d2_Show(int idx, char* path)
{
	int i;
	int save;
	char* old;
	char buf[0x80];

	if (((D2_FILE_DEF*) d2_FileObjTable)[idx].data == 0) {
		while (((D2_FILE_DEF*) d2_FileObjTable)[idx].size + d2_ResourceCacheBytes > d2_ResourceCacheLimit) {
			if (vfs_EvictOldestCacheEntry() == 0) {
				break;
			}
		}
		((D2_FILE_DEF*) d2_FileObjTable)[idx].data =
			(char*) m_alloc(((D2_FILE_DEF*) d2_FileObjTable)[idx].size, str_d2_d2_LoadObj);
		if (((D2_FILE_DEF*) d2_FileObjTable)[idx].data == 0) {
			sprintf(
				buf,
				str_d2_Show_Memory_could_not_be_allocated_for_objectID_i_s,
				idx,
				&((D2_FILE_DEF*) d2_FileObjTable)[idx]
			);
			return 0;
		}
		if (path != 0) {
			d2_ResourceFile = fopen(path, "rb");
		}
		else {
			d2_ResourceFile = fopen(d2_ResourceFilePath, "rb");
		}
		if (d2_ResourceFile == 0) {
			return 0;
		}
		fseek(d2_ResourceFile, ((D2_FILE_DEF*) d2_FileObjTable)[idx].ofs, 0);
		fread(
			((D2_FILE_DEF*) d2_FileObjTable)[idx].data,
			((D2_FILE_DEF*) d2_FileObjTable)[idx].size,
			1,
			d2_ResourceFile
		);
		if (((D2_FILE_DEF*) d2_FileObjTable)[idx].fmt < 0x10) {
#ifdef REBREW_GOLD
			old = ((D2_FILE_DEF*) d2_FileObjTable)[idx].data;
			if (shp_ShapeBlendMode != (unsigned char) old[0x34] && old[0x34] != 0) {
				((D2_FILE_DEF*) d2_FileObjTable)[idx].data = d2_ConvertShapeBankTo16(old, shp_ShapeBlendMode, 0);
			}
#else
			save = d2_UseDxt5Textures;
			for (i = 0; i < d2_ExcludedShapeCount; i++) {
				if (strcmpi(d2_ExcludedShapeNames + i * 0x30, ((D2_FILE_DEF*) d2_FileObjTable)[idx].name) == 0) {
					d2_UseDxt5Textures = 0;
					break;
				}
			}
			old = ((D2_FILE_DEF*) d2_FileObjTable)[idx].data;
			((D2_FILE_DEF*) d2_FileObjTable)[idx].data = d2_BuildShapeBank(old);
			m_FreeTracked((void*) old);
			d2_UseDxt5Textures = save;
#endif
		}
		d2_ResourceCacheBytes += ((D2_FILE_DEF*) d2_FileObjTable)[idx].size;
	}
	fclose(d2_ResourceFile);
	return 1;
}
