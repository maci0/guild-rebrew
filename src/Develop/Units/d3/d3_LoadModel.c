#include "Develop/DieGildeAddOn/game/game_data.h"

char __cdecl d3_FormatModelVariantName(int a, int b, int mode, char* key, char* val);
int __cdecl d3_FindCachedModel(char* s);
int __cdecl d3_LoadCachedModel(char* key, char* val);

/* ADDRESS: GOLD 0x0044e080 */
/* ADDRESS: GOLDTL 0x0044c200 */
/* ADDRESS: GOLDDE 0x004426a0 */
int __cdecl d3_LoadModel(int baseName, int altName)
{
	int i;
	int r;
	char val[0x100];
	char key[0x100];

	d3_FormatModelVariantName(baseName, altName, 0, key, val);
	r = d3_FindCachedModel(val);
	if (r != 0) {
		return r;
	}
	r = d3_FindCachedModel(key);
	if (r != 0) {
		return r;
	}
	r = d3_LoadCachedModel(key, val);
	if (d3_FormatModelVariantName(baseName, altName, -1, key, val)) {
		d3_LoadCachedModel(key, val);
	}
	if ((d3_LODMode & 0x7f) == 1) {
		for (i = 1; i < 3; i++) {
			if (d3_FormatModelVariantName(baseName, altName, i, key, val)) {
				d3_LoadCachedModel(key, val);
			}
		}
		return r;
	}
	return r;
}
