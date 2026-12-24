#ifdef REBREW_GOLD
#define MODEL_PART_SIZE 0x198
#else
#define MODEL_PART_SIZE 0x4a4
#endif

typedef struct {
	char b[MODEL_PART_SIZE];
} D3_MODEL_PART;

typedef struct {
	char pad000[0xf4];
	D3_MODEL_PART parts[3];
	D3_MODEL_PART extra;
} D3_MODEL_MESH;
/* SIZE 0x1384 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

void d3_AddObjectDrawData(char* o);
void d3_AttachModelPart();

#ifdef REBREW_GOLD
#define d3_LODMode d3_ModelDetailMode
#endif

/* ADDRESS: GOLDTL 0x00449f90 */
/* ADDRESS: GOLDDETL 0x00440670 */
/* ADDRESS: GOLD 0x0044cbb0 */
/* ADDRESS: GOLDDE 0x0044cbb0 */
void d3_AttachCachedModelParts(char* o, void* part, char* name)
{
	int i;
	int n;
	char buf[0x100];

	if (part != 0) {
		if (d3_FindCachedModel(name) == 0) {
			return;
		}
		if (*(D3_MODEL_MESH**) (o + 0x1ec) == 0) {
			d3_AddObjectDrawData(o);
		}
		d3_AttachModelPart(o, part, name);
		return;
	}
	d3_FormatModelVariantName(name, 0, 0, buf, 0);
	if (d3_FindCachedModel(buf) == 0) {
		return;
	}
	if (*(D3_MODEL_MESH**) (o + 0x1ec) == 0) {
		d3_AddObjectDrawData(o);
	}
	d3_AttachModelPart(o, &(*(D3_MODEL_MESH**) (o + 0x1ec))->parts[0], buf);
	if (d3_FormatModelVariantName(name, 0, -1, buf, 0) && d3_FindCachedModel(buf) != 0) {
		d3_AttachModelPart(o, &(*(D3_MODEL_MESH**) (o + 0x1ec))->extra, buf);
	}
	if ((d3_LODMode & 0x7f) == 1) {
		n = 1;
		for (i = 1; i < 3; i++) {
			if (n >= 3) {
				break;
			}
			if (d3_FormatModelVariantName(name, 0, i, buf, 0) && d3_FindCachedModel(buf) != 0) {
				d3_AttachModelPart(o, &(*(D3_MODEL_MESH**) (o + 0x1ec))->parts[n], buf);
				n++;
			}
		}
	}
}
