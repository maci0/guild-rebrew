#include "Develop/DieGildeAddOn/game/spiel.h"

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
unsigned char* gm_StartFilteredEntitySearch(int, int, unsigned short);
unsigned char* gm_AddObjekt(void);
unsigned char* gm_FindNextFilteredEntity(void);

unsigned short gm_RandomMod(int);
void gm_AdjustGebaeudeCondition(unsigned char*, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00537440 */
/* ADDRESS: GOLDDE 0x00548de0 */
/* ADDRESS: GOLD 0x00549030 */
void he_RunBuildingDamageEvent(char* u)
{
	unsigned char* cand[16];
	char text[0x418];
	unsigned char* e;
	int n;

	n = 0;
	if (((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (((HE_ACTION_RECORD*) u)->action_state != 0) {
			return;
		}
		for (e = gm_StartFilteredEntitySearch(1, 4, ((HE_ACTION_RECORD*) u)->house); e != 0 && n < 16;
			 e = gm_FindNextFilteredEntity()) {
			if (gm_GetBuildingTypeCategory(*e) == 6) {
				cand[n++] = e;
			}
		}
		if (n != 0) {
			e = cand[gm_RandomMod(n)];
			if (e != 0) {
				gm_AdjustGebaeudeCondition(e, -0x32);
			}
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_state == 6) {
				io_FormatTextBuffer(text, 0x10b8, e);
				he_MessageBoxQuickjump(
					((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
					((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
					text,
					0,
					0x5ec,
					*(int*) (e + 1),
					-1,
					0,
					0
				);
			}
		}
	}
	he_FreeAction(u);
}
