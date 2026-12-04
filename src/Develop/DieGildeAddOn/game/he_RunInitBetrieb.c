// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_NACHRICHTEN_HS_30[];
extern char str_InitBetrieb[];

char* __cdecl cm_GetCommandResult(int);
BUILDING_RECORD* __cdecl gm_SearchTable67(int);
void __cdecl cm_SendSetGebBesitzer(int, int, int);
int __cdecl gm_ConvertUnitsToAmount(int, unsigned char);
void __cdecl cm_RequestMoveCredits(int, int, unsigned char, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
int __cdecl ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x00553f50 */
void __cdecl he_RunInitBetrieb(char* u)
{
	int site;
	int target;
	char text[0x400];
	char* p;
	BUILDING_RECORD* t;
	ENTITY_RECORD* h;

	switch (((HE_ACTION_RECORD*) u)->f_70) {
	case 0:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_ac.s32) == 0) {
			break;
		}
		p = cm_GetCommandResult(((HE_ACTION_RECORD*) u)->f_ac.s32);
		t = gm_SearchTable67(((HE_ACTION_RECORD*) u)->f_b4.s32);
		if (p == 0 || t == 0) {
			goto kill;
		}
		if (t->filter_25.u16 != 0xffff) {
			cm_SendSetGebBesitzer(t->entity_id.s32, ((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[t->filter_25.u16].entity_id, *(int*) (p + 4));
		} else {
			cm_SendSetGebBesitzer(t->entity_id.s32, *(int*) (p + 4), *(int*) (p + 4));
		}
		cm_RequestMoveCredits(*(int*) (p + 4), -1, gm_ActiveTownIndex, gm_ConvertUnitsToAmount(0xbb8, gm_ActiveTownIndex));
		if (((HE_ACTION_RECORD*) u)->f_bc == 0) {
			goto kill;
		}
		h = ((ENTITY_RECORD*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[t->filter_25.u16]);
		if (h != 0) {
			if (h->entity_state == 6 || h->entity_state == 7) {
				io_FormatTextBuffer(text, 0x17e6, t, *(unsigned short*) p, ((HE_ACTION_RECORD*) u)->f_bc);
				he_MessageBoxQuickjump(h->entity_id, -1, text, 0, 0x5ec, t->entity_id.s32, -1, 0, str_NACHRICHTEN_HS_30);
			}
			cm_RequestMoveCredits(h->entity_id, -1, gm_ActiveTownIndex, ((HE_ACTION_RECORD*) u)->f_bc);
		}
		cm_SendSetGebBesitzer(t->entity_id.s32, *(int*) (p + 4), *(int*) (p + 4));
		if (he_GetEntityReturnTarget(p, &site, &target) != 0) {
			ch_StartMovement(*(int*) (p + 4), site, target, 0, 0, str_InitBetrieb);
		}
	case -2:
	case -1:
kill:
		he_FreeAction(u);
		break;
	}
}
