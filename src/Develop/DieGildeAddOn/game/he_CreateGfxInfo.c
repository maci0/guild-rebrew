#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern unsigned char g_7766bb;
#include <stdio.h>
#include "he_tables.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
extern Rec7dc6e0 g_7dc6e0[64];

void __cdecl d3_SelectSceneContext(int, int);
char* __cdecl d3_FindSceneObject(char*, int, char*, char*);
char* __cdecl he_CreateAnimatedEntityMarker(char*, char*, char*);

/* ADDRESS: GOLD 0x0053e9e0 */
/* ADDRESS: GOLDTL 0x00546720 */
/* ADDRESS: GOLDDE 0x0052cda0 */
void __cdecl he_CreateGfxInfo(HE_ACTION_RECORD* p, char* name, char* entity)
{
	char buf[0x200];
	Rec7dc6e0* slot;
	char* created;
	int saved;
	int i;

	saved = d3_CurrentContextIndex;
	if (*&g_7766bb == 0)
		goto done;
	for (i = 0; i < 0x40; i++) {
		if (*(int*) (((int) &g_7dc6e0 + 0x4) + i * 0x10) == 0)
			break;
	}
	if (i == 0x40)
		goto done;
	slot = &g_7dc6e0[i];
	d3_SelectSceneContext(0, 1);
	created = d3_FindSceneObject(0, 0x40, entity, 0);
	if (created == 0) {
		sprintf(buf, "he_CreateGfxInfo(): invalid parent :%s", entity);
		d3_SelectSceneContext(saved, 1);
	} else {
		slot->b = (char*) p;
		slot->a = p->serial;
		slot->c = 0;
		p->f_88.up = (unsigned char*) slot;
		he_CreateAnimatedEntityMarker((char*) slot, name, entity);
		d3_SelectSceneContext(saved, 1);
	}
done:
	return;
}
