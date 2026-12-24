#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
char* d3_LoadCachedModel(char*, char*);

/* ADDRESS: GOLD 0x0044e190 */
/* ADDRESS: GOLDDE 0x0044e190 */
char* d3_AcquireModel(char* name, char* path)
{
	char first[256];
	char second[256];
	char* result;
	char* extra;
	int i;

	d3_FormatModelVariantName(name, (int) path, 0, second, first);
	result = d3_FindCachedModel(first);
	if (result == 0) {
		result = d3_FindCachedModel(second);
		if (result == 0) {
			result = d3_LoadCachedModel(second, first);
			if (result != 0) {
				++*(int*) (result + 0x1dc);
			}
			if (d3_FormatModelVariantName(name, (int) path, -1, second, first) != 0) {
				extra = d3_LoadCachedModel(second, first);
				if (extra != 0) {
					++*(int*) (extra + 0x1dc);
				}
			}
			if ((d3_ModelDetailMode & 0x7f) == 1) {
				for (i = 1; i < 3; i++) {
					if (d3_FormatModelVariantName(name, (int) path, i, second, first) != 0) {
						extra = d3_LoadCachedModel(second, first);
						if (extra != 0) {
							++*(int*) (extra + 0x1dc);
						}
					}
				}
			}
		}
	}
	return result;
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0044c310 */
/* ADDRESS: GOLDDETL 0x004427b0 */
char* d3_AcquireModel(int baseName, int altName)
{
	int i;
	char* r;
	char* t;
	char val[0x100];
	char key[0x100];

	d3_FormatModelVariantName(baseName, altName, 0, key, val);
	r = (char*) d3_FindCachedModel(val);
	if (r != 0) {
		return r;
	}
	r = (char*) d3_FindCachedModel(key);
	if (r != 0) {
		return r;
	}
	r = d3_LoadCachedModel(key, val);
	if (r != 0) {
		(*(int*) (r + 0x1e0))++;
	}
	if (d3_FormatModelVariantName(baseName, altName, -1, key, val)) {
		t = d3_LoadCachedModel(key, val);
		if (t != 0) {
			(*(int*) (t + 0x1e0))++;
		}
	}
	if ((d3_ModelDetailMode & 0x7f) == 1) {
		for (i = 1; i < 3; i++) {
			if (d3_FormatModelVariantName(baseName, altName, i, key, val)) {
				t = d3_LoadCachedModel(key, val);
				if (t != 0) {
					(*(int*) (t + 0x1e0))++;
				}
			}
		}
		return r;
	}
	return r;
}
#endif
