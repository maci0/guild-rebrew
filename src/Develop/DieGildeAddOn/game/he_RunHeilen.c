/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_GetElapsedMinutes(pos14_7f4c00*, pos14_7f4c00*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
char* gm_SearchTable67(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00553c30 */
/* ADDRESS: GOLDDE 0x00565620 */
void he_RunHeilen(char* u)
{
	float x;
	char text[0x200];
	ENTITY_SLOT* h;
	char* b;
	float r;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			break;
		}
		x = gm_GetElapsedMinutes((pos14_7f4c00*) (u + 0x60), &gm_GameTime) * 0.1f;
		x *= 5.0f;
		r = gm_GetEntityHealthRatio((char*) h) * 100.0;
		if (*(unsigned int*) (u + 0xb0) > 0 && x + r < 100.0f) {
			gm_ApplyEntityHealthDelta(h->entity_index.u16, x);
			*(unsigned int*) (u + 0xb0) = (*(unsigned int*) (u + 0xb0) - x);
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 10, 0);
		}
		else {
			(((HE_ACTION_RECORD*) u)->action_state)++;
		}
		*(pos14_7f4c00*) (u + 0x60) = gm_GameTime;
		return;
	case 1:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		b = gm_SearchTable67(((HE_ACTION_RECORD*) u)->f_10);
		if (h == 0 || b == 0) {
			break;
		}
		((void (*)(char*, int, int, char*)) he_AssignActionSlot)(b, 0, h->entity_index.u16, 0);
		io_FormatTextBuffer(text, 0x1a18, b, h->entity_index.u16);
		he_MessageBoxQuickjump(
			(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house])->entity_id,
			-1,
			text,
			0,
			0x5f2,
			((HE_ACTION_RECORD*) u)->f_10,
			-1,
			0,
			"_NACHRICHTEN_HS_80"
		);
		he_FreeAction(u);
		return;
	case -2:
	case -1:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h != 0) {
			((void (*)(char*, int, int, char*)) he_AssignActionSlot)(0, 0, h->entity_index.u16, 0);
		}
		break;
	default:
		return;
	}
	he_FreeAction(u);
}
