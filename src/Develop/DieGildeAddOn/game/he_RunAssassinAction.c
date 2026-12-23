#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"
extern char str_NACHRICHTEN_DOMIZIL_06[24];
extern char str_NACHRICHTEN_DOMIZIL_09[24];
extern char str_NACHRICHTEN_DOMIZIL_07[24];
extern char str_NACHRICHTEN_DOMIZIL_08[24];
extern char str_ASSASSIN[9];
extern pos14_7f4c00 gm_GameTime;
extern char* g_14b5304;

int cm_GetCommandStatus(int);
char* cm_GetCommandResult(int);
int cm_SendSetHE(int, char*);
char* gm_LookupEntityRecordById(int);
char* gm_StartFilteredEntitySearch(int, int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void io_FormatTextBuffer(char*, char*, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
int gm_ApplyAssassinDamage(char*, char*, int);
int gm_RecordAssassinEvidence(char*, char*, int);
int gm_GetElapsedMinutes(char*, char*);
int ch_StartMovement(int, int, int, char*, int, char*);
void cm_RequestKillSpieler(int, int);
void cm_SendCancelCharacterActions(int);
int he_TryTriggerAction0x9b(int, char*);
char* he_FindNearestAction0x18(char*, char*, int);
int he_RunSpyKillerCheck(char*, char*, char*);
char* he_StartHandlungSearch(int, int, int, int, int);
typedef struct F8 {
	int mask;
	int b;
} F8;

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
void he_FreeAction(char*);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x55cbc0: str_Spy_Killer at 0x55d324/0x55d3cc */
#define ADDR_6A7E3C ((int) "Spy Killer")
#elif defined(REBREW_GOLD)
#define ADDR_6A7E3C 0x628dec
#else
#define ADDR_6A7E3C ((int) "Spy Killer")
#endif
/* ADDRESS: GOLDTL 0x00576c90 */
/* ADDRESS: GOLDDETL 0x0055cbc0 */
/* ADDRESS: GOLDDE 0x0056e5b0 */
/* ADDRESS: GOLD 0x0056e850 */
void he_RunAssassinAction(char* e)
{
	char text[0x100];
	ENTITY_SLOT* h;
	char* p;
	ENTITY_SLOT* q;
	char* r;
	int n;
	int c;
	F8 f;

	if (((HE_ACTION_RECORD*) e)->action_state == -1 || ((HE_ACTION_RECORD*) e)->action_state == -2) {
		goto state_minus;
	}
	if (((HE_ACTION_RECORD*) e)->flags.u8 & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) e)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	h = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house]);
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->f_cc.s32) == 1) {
			p = cm_GetCommandResult(((HE_ACTION_RECORD*) e)->f_cc.s32);
			if (p != 0) {
				((HE_ACTION_RECORD*) e)->f_b8 = *(int*) (p + 4);
				if (((HE_ACTION_RECORD*) e)->f_bc == 3) {
					*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
					((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(6, e);
					break;
				}
				r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
				if (r == 0) {
					*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
					((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
					break;
				}
				((HE_ACTION_RECORD*) e)->f_cc.s32 =
					ch_StartMovement(*(int*) (p + 4), *(int*) (r + 1), -1, 0, 1, str_ASSASSIN);
				cm_SendSetHE(1, e);
				break;
			}
		}
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		break;
	case 1:
		((HE_ACTION_RECORD*) e)->f_cc.s32 = -1;
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (p == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			break;
		}
		if (*(char**) (*(char**) (p + 0x184) + 0x128) != 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 4, 0);
			break;
		}
		if (gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32) == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			break;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 1, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(3, e);
		break;
	case 3:
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (p == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			break;
		}
		q = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32);
		r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
		if (h != 0 && q != 0 && r != 0) {
			switch (((HE_ACTION_RECORD*) e)->f_bc) {
			case 1:
				if (gm_ApplyAssassinDamage((char*) h, (char*) q, ((HE_ACTION_RECORD*) e)->f_c0) != 0) {
					io_FormatTextBuffer(text, (char*) 0x4004, q->entity_index.u16);
					he_PostEntityMessage(h->entity_id.s32, -1, text, 1, 0x5fa, str_NACHRICHTEN_DOMIZIL_06);
					io_FormatTextBuffer(text, (char*) 0x4006, ((HE_ACTION_RECORD*) e)->f_c0 + 0x4007);
					he_PostEntityMessage(q->entity_id.s32, -1, text, 1, 0x5fb, str_NACHRICHTEN_DOMIZIL_09);
				}
				else {
					io_FormatTextBuffer(text, (char*) 0x4005, q->entity_index.u16);
					he_PostEntityMessage(h->entity_id.s32, -1, text, 1, 0x5fa, str_NACHRICHTEN_DOMIZIL_07);
					io_FormatTextBuffer(text, (char*) 0x400a);
					he_PostEntityMessage(q->entity_id.s32, -1, text, 1, 0x5fb, str_NACHRICHTEN_DOMIZIL_09);
				}
				break;
			case 2:
				if (gm_RecordAssassinEvidence((char*) h, (char*) q, ((HE_ACTION_RECORD*) e)->f_c0) != 0) {
					io_FormatTextBuffer(text, (char*) 0x4019, (char*) 0x400c, q->entity_index.u16, q->entity_index.u16);
					he_PostEntityMessage(h->entity_id.s32, -1, text, 1, 0x5fa, 0);
				}
				else {
					io_FormatTextBuffer(text, (char*) 0x401a, (char*) 0x400c, q->entity_index.u16, q->entity_index.u16);
					he_PostEntityMessage(h->entity_id.s32, -1, text, 1, 0x5fa, 0);
				}
				break;
			case 3:
				*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
				((HE_ACTION_RECORD*) e)->f_c4.s32 = -1;
				((HE_ACTION_RECORD*) e)->f_c8.s32 = 0;
				((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(6, e);
				break;
			case 4:
				he_TryTriggerAction0x9b(*(int*) (r + 1), (char*) q);
				break;
			}
		}
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(4, e);
		return;
	case 4:
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		if (p == 0) {
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			break;
		}
		((HE_ACTION_RECORD*) e)->f_cc.s32 =
			ch_StartMovement(((HE_ACTION_RECORD*) e)->f_b8, ((HE_ACTION_RECORD*) e)->f_b0, -1, 0, 0, str_ASSASSIN);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(5, e);
		break;
	case 5:
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (p == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			break;
		}
		if (*(char**) (*(char**) (p + 0x184) + 0x128) != 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 4, 0);
			break;
		}
		n = gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime);
		switch (((HE_ACTION_RECORD*) e)->f_bc) {
		case 1:
			c = 0x5a0;
			break;
		case 2:
			c = 0x21c;
			break;
		case 3:
			c = 0x5a0;
			break;
		case 4:
			c = 0xb40;
			break;
		default:
			c = 0x5a0;
			break;
		}
		c -= n;
		n = c > 5 ? c : 5;
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), n / 60, n % 60, 0);
		cm_RequestKillSpieler(((HE_ACTION_RECORD*) e)->f_b8, 1);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		break;
	case 6:
		n = gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime);
		if (n > 0x5a0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(4, e);
			break;
		}
		q = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (q == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			break;
		}
		r = he_FindNearestAction0x18((char*) h, (char*) q, ((HE_ACTION_RECORD*) e)->f_c4.s32);
		if (r != 0) {
			((HE_ACTION_RECORD*) e)->f_ac.s32 = *(int*) (r + 0xb4);
			((HE_ACTION_RECORD*) e)->f_c4.s32 = *(int*) (r + 4);
			((HE_ACTION_RECORD*) e)->f_c8.s32 = 1;
			cm_SendCancelCharacterActions(q->entity_id.s32);
			ch_StartMovement(q->entity_id.s32, ((HE_ACTION_RECORD*) e)->f_ac.s32, -1, 0, 1, (char*) ADDR_6A7E3C);
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(7, e);
			break;
		}
		f.mask = 0xa7f4c7a0;
		f.b = 1;
		((int (*)(unsigned short*, int, F8, float, float, int*))
			 ai_FindEntityInFavorRange)((unsigned short*) h, 0, f, 0.0f, 100.0f, (int*) (e + 0xac));
		((HE_ACTION_RECORD*) e)->f_c4.s32 = -1;
		((HE_ACTION_RECORD*) e)->f_c8.s32 = 0;
		cm_SendCancelCharacterActions(q->entity_id.s32);
		ch_StartMovement(q->entity_id.s32, ((HE_ACTION_RECORD*) e)->f_ac.s32, -1, 0, 1, (char*) ADDR_6A7E3C);
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0xf, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(6, e);
		break;
	case 7:
		n = gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime);
		q = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (q == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			break;
		}
		if (n > 0x5a0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(4, e);
			break;
		}
		r = he_StartHandlungSearch(2, 0, 0x18, 1, ((HE_ACTION_RECORD*) e)->f_c4.s32);
		c = he_RunSpyKillerCheck((char*) q, e, r);
		if (c == 0) {
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 6, 0);
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(7, e);
			break;
		}
		if (c == 1) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(6, e);
			break;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(6, e);
		break;
	}
	return;
state_minus:
	if (((HE_ACTION_RECORD*) e)->flags.u8 & 2) {
		if (gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8) != 0) {
			cm_RequestKillSpieler(((HE_ACTION_RECORD*) e)->f_b8, 1);
		}
		if (((HE_ACTION_RECORD*) e)->action_state == -1) {
			he_PostEntityMessage(
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
				-1,
				g_14b5304,
				1,
				0x5fa,
				str_NACHRICHTEN_DOMIZIL_08
			);
		}
	}
	he_FreeAction(e);
}
