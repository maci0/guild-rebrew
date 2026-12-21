/* SIZE 0x2f4 */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct player {
	char name[0x54];
	unsigned short id;
	char pad56[0x29e];
};

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x0054b9d0 */
/* ADDRESS: GOLDDE 0x0055d390 */
void he_RunAction0x27(char* u)
{
	char text[0x400];
	BUILDING_RECORD* e;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (e != 0) {
			io_FormatTextBuffer(
				text,
				0x190b,
				((struct player*) gm_TownTable)[*(unsigned char*) (u + 0xb0)].name,
				((HE_ACTION_RECORD*) u)->f_b4.s32
			);
			he_PostEntityMessage(
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
				-1,
				text,
				0,
				0x5ff,
				0
			);
			cm_SendSellObjekt(
				e->entity_id.s32,
				-1,
				((struct player*) gm_TownTable)[*(unsigned char*) (u + 0xb0)].id,
				((HE_ACTION_RECORD*) u)->f_b4.s32,
				gm_ActiveTownIndex,
				0
			);
		}
		he_FreeAction(u);
		return;
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	}
}
