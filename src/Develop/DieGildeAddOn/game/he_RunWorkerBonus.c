#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
int gm_ConvertUnitsToAmount(int a, unsigned char k);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
void io_FormatTextBuffer(char* buf, int text, ...);
void he_FreeAction(char* u);
int he_MessageBoxQuickjump(
	int id,
	int arg,
	char* text1,
	unsigned char flags,
	int value,
	int x,
	int y,
	char* name,
	char* text2
);

/* ADDRESS: GOLDTL 0x00566b80 */
/* ADDRESS: GOLDDETL 0x0054cc10 */
/* ADDRESS: GOLDDE 0x0055e600 */
/* ADDRESS: GOLD 0x0055e8a0 */
void he_RunWorkerBonus(char* obj)
{
	char buf[0x100];
	BUILDING_RECORD* e;
	int n;
	int step;
	int i;
	int v;
	int id;

	v = ((HE_ACTION_RECORD*) obj)->action_state;
	if (v < -2) {
		return;
	}
	if (v >= 0) {
		if (v != 0) {
			return;
		}
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_10);
		if (e != 0) {
			n = gm_ConvertUnitsToAmount(1000, gm_ActiveTownIndex);
			step = (((HE_ACTION_RECORD*) obj)->f_ac.s32 / n) * 0x14;
			for (i = 0; i < 768; i++) {
				if (*(unsigned short*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i])) != 0xffff &&
					*(char**) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]) + 0x16c) == ((char*) e)) {
					id = *(int*) (((char*) &((ENTITY_RECORD*)
												 gm_EntitySlotTable)[(unsigned int) ((HE_ACTION_RECORD*) obj)->house]) +
								  4);
					cm_RequestCopyEntityData(
						id,
						*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]) + 4),
						step,
						0
					);
				}
			}
			if (*(unsigned char*) ((char*) &((ENTITY_RECORD*)
												 gm_EntitySlotTable)[(unsigned int) ((HE_ACTION_RECORD*) obj)->house]
									   .entity_state) == 6 ||
				*(unsigned char*) ((char*) &((ENTITY_RECORD*)
												 gm_EntitySlotTable)[(unsigned int) ((HE_ACTION_RECORD*) obj)->house]
									   .entity_state) == 7) {
				io_FormatTextBuffer(buf, 0x19ab, e);
				id = *(int*) (((char*) &((ENTITY_RECORD*)
											 gm_EntitySlotTable)[(unsigned int) ((HE_ACTION_RECORD*) obj)->house]) +
							  4);
				he_MessageBoxQuickjump(id, id, buf, 0, 0x5ec, e->entity_id.s32, -1, 0, 0);
			}
		}
	}
	he_FreeAction(obj);
}
