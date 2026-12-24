/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* Offset of the use count of a cached model. */
#ifdef REBREW_GOLD
#define MODEL_USE_COUNT 0x1dc
#else
#define MODEL_USE_COUNT 0x1e0
#endif

char* d3_LoadCachedModel(char* path, char* name);

/* ADDRESS: GOLD 0x0044e190 */
/* ADDRESS: GOLDTL 0x0044c310 */
/* ADDRESS: GOLDDETL 0x004427b0 */
/* ADDRESS: GOLDDE 0x0044e190 */
char* d3_AcquireModel(char* name, char* path)
{
	int i;
	char* model;
	char* variant;
	char first[0x100];
	char second[0x100];

	d3_FormatModelVariantName(name, (int) path, 0, second, first);
	model = d3_FindCachedModel(first);
	if (model != 0) {
		return model;
	}
	model = d3_FindCachedModel(second);
	if (model != 0) {
		return model;
	}
	model = d3_LoadCachedModel(second, first);
	if (model != 0) {
		(*(int*) (model + MODEL_USE_COUNT))++;
	}
	if (d3_FormatModelVariantName(name, (int) path, -1, second, first)) {
		variant = d3_LoadCachedModel(second, first);
		if (variant != 0) {
			(*(int*) (variant + MODEL_USE_COUNT))++;
		}
	}
	if ((d3_ModelDetailMode & 0x7f) == 1) {
		for (i = 1; i < 3; i++) {
			if (d3_FormatModelVariantName(name, (int) path, i, second, first)) {
				variant = d3_LoadCachedModel(second, first);
				if (variant != 0) {
					(*(int*) (variant + MODEL_USE_COUNT))++;
				}
			}
		}
		return model;
	}
	return model;
}
