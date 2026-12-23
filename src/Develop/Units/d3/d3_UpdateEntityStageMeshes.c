#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

/* SIZE 0x21c */
typedef struct {
	char pad0[0x80];
	unsigned char levels[5];
	char pad85[0x21c - 0x85];
} Obj;

/* SIZE 0x204 */
typedef struct {
	int ids[64];
	int vals[64];
	int count;
} Hits;

#include "Develop/DieGildeAddOn/game/entity_record.h"

int d3_CollectEntityStageMeshNode(void);
#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, int (*cb)(void), Hits* out);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
void d3_SetSubtreeVisible(int id, int on);

/* ADDRESS: GOLDDETL 0x004f0c30 */
/* ADDRESS: GOLDDE 0x00502a60 */
void d3_UpdateEntityStageMeshes(int unused, int who, int id)
{
	int want[5];
	Hits hits;
	int t;
	int i;
	int k;

	if ((*(int*) &sv_SelectedBuilding) == who) {
		for (i = 0; i < 5; i++) {
			t = (int) ((float) (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].levels[i] * 0.023809524f) - 0.5f) +
				i * 6 + 0x17f;
			if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].levels[i] == 0) {
				t = 0;
			}
			want[i] = t;
		}
		memset(&hits, 0, sizeof(hits));
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0xc0, d3_CollectEntityStageMeshNode, &hits);
		for (k = 0; k < hits.count; k++) {
			d3_SetSubtreeVisible(hits.ids[k], 0);
			for (i = 0; i < 5; i++) {
				if (hits.vals[k] == want[i]) {
					d3_SetSubtreeVisible(hits.ids[k], 1);
				}
			}
		}
	}
}
