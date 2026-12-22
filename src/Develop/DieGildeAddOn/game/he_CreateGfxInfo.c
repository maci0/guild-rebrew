#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "he_tables.h"

#include <stdio.h>
extern Rec7dc6e0 he_EntityMarkerSlots[64];

void d3_SelectSceneContext(int, int);
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"

/* ADDRESS: GOLD 0x0053e9e0 */
/* ADDRESS: GOLDTL 0x00546720 */
/* ADDRESS: GOLDDETL 0x0052cda0 */
/* ADDRESS: GOLDDE 0x0053e780 */
void he_CreateGfxInfo(HE_ACTION_RECORD* p, char* name, char* entity)
{
	char buf[0x200];
	Rec7dc6e0* slot;
	char* created;
	int saved;
	int i;

	saved = d3_CurrentContextIndex;
	if (*&io_OptShowGebInfo == 0) {
		goto done;
	}
	for (i = 0; i < 0x40; i++) {
		if (*(int*) (((int) &he_EntityMarkerSlots + 0x4) + i * 0x10) == 0) {
			break;
		}
	}
	if (i == 0x40) {
		goto done;
	}
	slot = &he_EntityMarkerSlots[i];
	d3_SelectSceneContext(0, 1);
	created = d3_FindSceneObject(0, 0x40, entity, 0);
	if (created == 0) {
		sprintf(buf, "he_CreateGfxInfo(): invalid parent :%s", entity);
		d3_SelectSceneContext(saved, 1);
	}
	else {
		slot->b = (char*) p;
		slot->a = p->serial;
		slot->c = 0;
		p->event_gfx_slot.up = (unsigned char*) slot;
		he_CreateAnimatedEntityMarker((char*) slot, name, entity);
		d3_SelectSceneContext(saved, 1);
	}
done:
	return;
}
