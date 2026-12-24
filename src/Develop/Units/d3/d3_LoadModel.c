/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0044e080 */
/* ADDRESS: GOLDTL 0x0044c200 */
/* ADDRESS: GOLDDETL 0x004426a0 */
/* ADDRESS: GOLDDE 0x0044e080 */
int d3_LoadModel(int baseName, int altName)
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
	if ((d3_ModelDetailMode & 0x7f) == 1) {
		for (i = 1; i < 3; i++) {
			if (d3_FormatModelVariantName(baseName, altName, i, key, val)) {
				d3_LoadCachedModel(key, val);
			}
		}
		return r;
	}
	return r;
}
