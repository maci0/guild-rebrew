/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include <math.h>
#include "Develop/client_types.h"
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format on */

#if !defined(REBREW_GOLD)
#define ADDR_6A7EA8 ((int) "_NACHRICHTEN_DOMIZIL_10")
#define ADDR_6A7E3C ((int) "Spy Killer")
#endif

#if defined(REBREW_GOLD)
#define ADDR_6A7EA8 "_NACHRICHTEN_DOMIZIL_10"
#endif

typedef struct F8 {
	int mask;
	int b;
} F8;

struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x26];
	unsigned char code;
	char pad37[0x21];
	int who;
	int other;
	char pad60[0x98];
};

int he_RegisterHandler(int, void (*)(void), void (*)(void));
void he_RunAssassinAction(char* e);

#if defined(REBREW_GOLDDETL)
void he_FreeActionHandlerThunk(void);
#endif
extern pos14_7f4c00 gm_GameTime;
char* he_StartHandlungSearch(int, ...);
char* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
void he_FreeAction(char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendAllocCharacter(int, int, int, int, int, int, char*);
char* cm_GetCommandResult(int);
char* gm_LookupEntityRecordById(int);
char* gm_StartFilteredEntitySearch(int, int, int);
int gm_GetElapsedMinutes(char*, char*);
int ch_StartMovement(int, int, int, char*, int, char*);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
float gm_RandomFloat01(void);
unsigned short gm_RandomMod(int);
void cm_SendCopyEntityData(struct msg*);
void he_StartAssassinAction(char* u);
int he_StartAction0x9a(unsigned char* e);
int gm_RecordAssassinEvidence(char* a, ENTITY_SLOT* b, int c);
int gm_ApplyAssassinDamage(char* a, unsigned short* b, int c);
int he_HasNoActiveAction0x9a(int a, ENTITY_SLOT* b);
int he_TryTriggerAction0x9b(int id, ENTITY_RECORD* me);
char* he_FindNearestAction0x18(ENTITY_SLOT* who, ENTITY_SLOT* self, int skip);
unsigned int he_RunSpyKillerCheck(ENTITY_SLOT* assassin, char* action, char* spyAction);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define he_FreeActionEvent154Thunk ((void (*)(void)) he_RunFreeAction)
#endif
#if defined(REBREW_GOLDDETL)
#define he_FreeActionEvent154Thunk he_FreeActionHandlerThunk
#endif
/* ADDRESS: GOLDDETL 0x0055ca10 */
/* ADDRESS: GOLDDE 0x0056e400 */
int he_RegisterAssassinHandlers(void)
{
	if (he_RegisterHandler(0x99, he_StartAssassinAction, (void (*)(void)) he_RunAssassinAction) ||
		he_RegisterHandler(0x9a, he_StartAction0x9a, he_FreeActionEvent154Thunk) ||
		he_RegisterHandler(0x9b, (void (*)(void)) he_StartAction0x9b, (void (*)(void)) he_RunAction0x9b)) {
		return 1;
	}
	return 0;
}
#if defined(REBREW_GOLDDETL)
#undef he_FreeActionEvent154Thunk
#endif
#if defined(REBREW_GOLD)
#undef he_FreeActionEvent154Thunk
#endif

/* ADDRESS: GOLDDETL 0x0055ca70 */
/* ADDRESS: GOLDDE 0x0056e460 */
void he_StartAssassinAction(char* u)
{
	char text[0x400];
	char* o;

	if (u[0x78] & 4) {
		return;
	}
	for (o = he_StartHandlungSearch(1, 0, 0x99); o != 0; o = he_fn_Handlung()) {
		if (o != u && ((HE_ACTION_RECORD*) o)->house == ((HE_ACTION_RECORD*) u)->house) {
			io_FormatTextBuffer(text, 0x3ff7, ((HE_ACTION_RECORD*) u)->house);
			he_PostEntityMessage(
				(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house])->entity_id,
				-1,
				text,
				0,
				0x5fa,
				0
			);
			((HE_ACTION_RECORD*) u)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, u);
			he_FreeAction(u);
			return;
		}
	}
	*(pos14_7f4c00*) (u + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
	((HE_ACTION_RECORD*) u)->f_cc.s32 =
		cm_SendAllocCharacter(0xd, ((HE_ACTION_RECORD*) u)->f_b0, -1, 0x2d, 0, 0, "ASSASSIN");
	((HE_ACTION_RECORD*) u)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, u);
}

#undef ADDR_6A7E3C
#define ADDR_6A7E3C ((int) "Spy Killer")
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
					((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(6, e);
					break;
				}
				r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
				if (r == 0) {
					*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
					((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
					break;
				}
				((HE_ACTION_RECORD*) e)->f_cc.s32 =
					ch_StartMovement(*(int*) (p + 4), *(int*) (r + 1), -1, 0, 1, "ASSASSIN");
				((int (*)(int, char*)) cm_SendSetHE)(1, e);
				break;
			}
		}
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
		break;
	case 1:
		((HE_ACTION_RECORD*) e)->f_cc.s32 = -1;
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (p == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
			break;
		}
		if (*(char**) (*(char**) (p + 0x184) + 0x128) != 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 4, 0);
			break;
		}
		if (gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32) == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
			break;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 1, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(3, e);
		break;
	case 3:
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (p == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
			break;
		}
		q = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32);
		r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
		if (h != 0 && q != 0 && r != 0) {
			switch (((HE_ACTION_RECORD*) e)->f_bc) {
			case 1:
				if (gm_ApplyAssassinDamage((char*) h, (char*) q, ((HE_ACTION_RECORD*) e)->f_c0) != 0) {
					io_FormatTextBuffer(text, (char*) 0x4004, q->entity_index.u16);
					((void (*)(int, int, char*, int, int, char*))
						 he_PostEntityMessage)(h->entity_id.s32, -1, text, 1, 0x5fa, "_NACHRICHTEN_DOMIZIL_06");
					io_FormatTextBuffer(text, (char*) 0x4006, ((HE_ACTION_RECORD*) e)->f_c0 + 0x4007);
					((void (*)(int, int, char*, int, int, char*))
						 he_PostEntityMessage)(q->entity_id.s32, -1, text, 1, 0x5fb, "_NACHRICHTEN_DOMIZIL_09");
				}
				else {
					io_FormatTextBuffer(text, (char*) 0x4005, q->entity_index.u16);
					((void (*)(int, int, char*, int, int, char*))
						 he_PostEntityMessage)(h->entity_id.s32, -1, text, 1, 0x5fa, "_NACHRICHTEN_DOMIZIL_07");
					io_FormatTextBuffer(text, (char*) 0x400a);
					((void (*)(int, int, char*, int, int, char*))
						 he_PostEntityMessage)(q->entity_id.s32, -1, text, 1, 0x5fb, "_NACHRICHTEN_DOMIZIL_09");
				}
				break;
			case 2:
				if (gm_RecordAssassinEvidence((char*) h, (char*) q, ((HE_ACTION_RECORD*) e)->f_c0) != 0) {
					io_FormatTextBuffer(text, (char*) 0x4019, (char*) 0x400c, q->entity_index.u16, q->entity_index.u16);
					((void (*)(int, int, char*, int, int, char*))
						 he_PostEntityMessage)(h->entity_id.s32, -1, text, 1, 0x5fa, 0);
				}
				else {
					io_FormatTextBuffer(text, (char*) 0x401a, (char*) 0x400c, q->entity_index.u16, q->entity_index.u16);
					((void (*)(int, int, char*, int, int, char*))
						 he_PostEntityMessage)(h->entity_id.s32, -1, text, 1, 0x5fa, 0);
				}
				break;
			case 3:
				*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
				((HE_ACTION_RECORD*) e)->f_c4.s32 = -1;
				((HE_ACTION_RECORD*) e)->f_c8.s32 = 0;
				((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(6, e);
				break;
			case 4:
				he_TryTriggerAction0x9b(*(int*) (r + 1), (char*) q);
				break;
			}
		}
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(4, e);
		return;
	case 4:
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		if (p == 0) {
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
			break;
		}
		((HE_ACTION_RECORD*) e)->f_cc.s32 =
			ch_StartMovement(((HE_ACTION_RECORD*) e)->f_b8, ((HE_ACTION_RECORD*) e)->f_b0, -1, 0, 0, "ASSASSIN");
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(5, e);
		break;
	case 5:
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (p == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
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
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
		break;
	case 6:
		n = gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime);
		if (n > 0x5a0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(4, e);
			break;
		}
		q = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (q == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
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
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(7, e);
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
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(6, e);
		break;
	case 7:
		n = gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime);
		q = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8);
		if (q == 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, e);
			break;
		}
		if (n > 0x5a0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(4, e);
			break;
		}
		r = he_StartHandlungSearch(2, 0, 0x18, 1, ((HE_ACTION_RECORD*) e)->f_c4.s32);
		c = he_RunSpyKillerCheck((char*) q, e, r);
		if (c == 0) {
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 6, 0);
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(7, e);
			break;
		}
		if (c == 1) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(6, e);
			break;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(6, e);
		break;
	}
	return;
state_minus:
	if (((HE_ACTION_RECORD*) e)->flags.u8 & 2) {
		if (gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b8) != 0) {
			cm_RequestKillSpieler(((HE_ACTION_RECORD*) e)->f_b8, 1);
		}
		if (((HE_ACTION_RECORD*) e)->action_state == -1) {
			((void (*)(int, int, char*, int, int, char*)) he_PostEntityMessage)(
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
				-1,
				txt_TextEntries[16377],
				1,
				0x5fa,
				"_NACHRICHTEN_DOMIZIL_08"
			);
		}
	}
	he_FreeAction(e);
}
#undef ADDR_6A7E3C
#if !defined(REBREW_GOLD)
#define ADDR_6A7E3C ((int) "Spy Killer")
#endif

/* ADDRESS: GOLDTL 0x005776a0 */
/* ADDRESS: GOLDDETL 0x0055d5d0 */
/* ADDRESS: GOLD 0x0056f260 */
/* ADDRESS: GOLDDE 0x0056efc0 */
int he_StartAction0x9a(unsigned char* e)
{
	int r;

	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	if (he_HasNoActiveAction0x9a(
			((HE_ACTION_RECORD*) e)->f_ac.s32,
			gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0)
		) != 0) {
		gm_AddTime(e + 0x52, 0x18, 0, 0);
		cm_SendSetHE(0, e);
	}
	r = cm_SendSetHE(-1, e);
	((HE_ACTION_RECORD*) e)->pending_command_id = r;
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00577720 */
void he_FreeActionEvent154Thunk(void)
{
	((void (*)(void)) he_FreeAction)();
}

#endif
/* ADDRESS: GOLD 0x0056f2e0 */
/* ADDRESS: GOLDTL 0x00577730 */
/* ADDRESS: GOLDDETL 0x0055d650 */
/* ADDRESS: GOLDDE 0x0056f050 */
void he_StartAction0x9b(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0x30, 0, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(0, e);
	}
}

/* ADDRESS: GOLDTL 0x00577790 */
/* ADDRESS: GOLDDETL 0x0055d6b0 */
/* ADDRESS: GOLDDE 0x0056f0b0 */
void he_RunAction0x9b(void* action)
{
	char buf[0x100];
	ENTITY_SLOT* p1;
	void* p2;

	if (((HE_ACTION_RECORD*) action)->action_state != 0) {
		goto done;
	}
	p1 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	p2 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (p1 != 0) {
		io_FormatTextBuffer(buf, 0x4035);
		((
			void (*)(int, int, void*, int, int, void*)
		) he_PostEntityMessage)(((HE_ACTION_RECORD*) action)->f_ac.s32, -1, buf, 1, 0x5fb, "_NACHRICHTEN_DOMIZIL_11");
	}
	if (p2 != 0) {
		io_FormatTextBuffer(buf, 0x4036, p1->entity_index.u16);
		((void (*)(int, int, void*, int, int, void*))
			 he_PostEntityMessage)(((HE_ACTION_RECORD*) action)->f_b0, -1, buf, 1, 0x5fa, 0);
	}
done:
	he_FreeAction(action);
}

/* ADDRESS: GOLDDETL 0x0055d770 */
/* ADDRESS: GOLDDE 0x0056f170 */
int he_HasActiveAction0x99(int k)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(1, 0, 0x99); r != 0; r = he_fn_Handlung()) {
		if (r->f_b0 == k) {
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0055d7b0 */
/* ADDRESS: GOLDDE 0x0056f1b0 */
int gm_RecordAssassinEvidence(char* a, ENTITY_SLOT* b, int c)
{
	int k;
	float fa;
	float fb;
	int id;

	k = gm_FindMatchingLawEntry(c);
	if (k >= 0) {
		fa = gm_GetEntitySkill(a, 4);
		fb = gm_GetEntitySkill((char*) b, 4);
		if (gm_RandomFloat01() + (fa - fb * 0.5f) >= 1.0f) {
			if (b->current_building.p != 0) {
				id = *(int*) (b->current_building.p + 1);
			}
			else if (b->home_building.p != 0) {
				id = *(int*) (b->home_building.p + 1);
			}
			else {
				id = -1;
			}
			gm_TryRecordCrime(k, 1, b->entity_id.s32, ((ENTITY_SLOT*) a)->entity_id.s32, id);
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0055d860 */
/* ADDRESS: GOLDDE 0x0056f260 */
int gm_FindMatchingLawEntry(int x)
{
	GM_LAW_ENTRY info;
	int y;
	int j;
	int n;
	int s;

	y = x + 3;
	j = 2;
	do {
		j--;
		s = gm_RandomMod(0x1d);
		n = 0x1d;
		do {
			gm_GetLawEntry(s, &info);
			if (info.value == 1 && info.category == 2 && info.severity == y) {
				return s;
			}
			n--;
			s = (s + 1) % 0x1d;
		} while (n != 0);
		y++;
	} while (j != 0);
	return -1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int gm_HasMatchingLawEntry(int a)
{
	return gm_FindMatchingLawEntry(a) >= 0;
}

#endif
/* ADDRESS: GOLDDETL 0x0055d8e0 */
/* ADDRESS: GOLDDE 0x0056f2e0 */
int gm_ApplyAssassinDamage(char* a, unsigned short* b, int c)
{
	float fa;
	float fb;

	if (b != 0) {
		fa = gm_GetEntitySkill(a, 2);
		fb = gm_GetEntitySkill((char*) b, 2);
		if (gm_RandomFloat01() + (fa - fb * 0.5f) >= 1.0f) {
			gm_ApplyEntityHealthDelta(*b, (-1 - c) * 5);
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0055d960 */
/* ADDRESS: GOLDDE 0x0056f360 */
int he_HasNoActiveAction0x9a(int a, ENTITY_SLOT* b)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(1, 0, 0x9a); r != 0; r = he_fn_Handlung()) {
		if (r->f_ac.s32 == a && r->f_b0 == b->entity_id.s32) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x0055d9b0 */
/* ADDRESS: GOLDDE 0x0056f3b0 */
int he_HasNoActiveAction0x9b(char* b)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(1, 0, 0x9b); r != 0; r = he_fn_Handlung()) {
		if (r->f_ac.s32 == *(int*) (b + 4)) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x0055d9f0 */
/* ADDRESS: GOLDDE 0x0056f3f0 */
int he_TryTriggerAction0x9b(int id, ENTITY_RECORD* me)
{
	float a;
	float b;
	struct msg m;
	char text[0x400];
	BUILDING_RECORD* e;
	ENTITY_RECORD* h;

	if (he_HasNoActiveAction0x9b(me) != 0) {
		e = gm_StartFilteredEntitySearch(1, 1, id);
		if (e != 0) {
			h = &((ENTITY_RECORD*) gm_EntitySlotTable)[e->slot_index.u16];
			a = gm_GetEntitySkill((char*) h, 2);
			b = gm_GetEntitySkill((char*) me, 2);
			if (a - b * 0.5f + gm_RandomFloat01() * 0.5 < 0.8) {
				goto refuse;
			}
			a = gm_GetEntitySkill((char*) h, 3);
			b = gm_GetEntitySkill((char*) me, 3);
			if (a - b * 0.5f + gm_RandomFloat01() * 0.5 < 0.7) {
			refuse:
				io_FormatTextBuffer(text, 0x4032, me->entity_index, me->entity_index);
				he_PostEntityMessage(h->entity_id, -1, text, 1, 0x5fa, "_NACHRICHTEN_DOMIZIL_07");
				io_FormatTextBuffer(text, 0x4034);
				he_PostEntityMessage(me->entity_id, -1, text, 1, 0x5fb, "_NACHRICHTEN_DOMIZIL_09");
			}
			else {
				io_FormatTextBuffer(text, 0x4031, me->entity_index);
				he_PostEntityMessage(h->entity_id, -1, text, 1, 0x5fa, "_NACHRICHTEN_DOMIZIL_06");
				io_FormatTextBuffer(text, 0x4033);
				he_PostEntityMessage(me->entity_id, -1, text, 1, 0x5fb, "_NACHRICHTEN_DOMIZIL_09");
				memset(&m, 0, sizeof(m));
				m.kind = 0x9b;
				m.owner = h->entity_id;
				m.target = id;
				m.who = me->entity_id;
				m.other = h->entity_id;
				m.code = 2;
				cm_SendCopyEntityData(&m);
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0055dc00 */
/* ADDRESS: GOLDDE 0x0056f600 */
char* he_FindNearestAction0x18(ENTITY_SLOT* who, ENTITY_SLOT* self, int skip)
{
	char* best_e;
	float best;
	char* q;
	char* m;
	HE_ACTION_RECORD* e;
	BUILDING_RECORD* r;
	float p[4];
	float dv[4];
	float d;
	float t;

	best_e = 0;
	best = 1e7f;
	q = self->character_instance.p;
	if (q == 0) {
		return 0;
	}
	m = *(char**) (q + 0x34);
	t = *(float*) (m + 0x4c);
	p[0] = t;
	t = *(float*) (m + 0x50);
	p[1] = t;
	t = *(float*) (m + 0x54);
	p[2] = t;
	he_StartHandlungSearch(1, 0, 0x18);
	e = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x18);
	while (e != 0) {
		if (e->action_state != -1 && e->action_state != -2 && skip != e->serial && e->f_c4.s32 == who->entity_id.s32) {
			gm_ResolveEntityById((void**) (&r), 0, 0, e->f_b4.s32);
			if (r != 0) {
				m = r->scene_object.p;
				t = *(float*) (m + 0x4c);
				dv[0] = t;
				t = *(float*) (m + 0x50);
				dv[1] = t;
				t = *(float*) (m + 0x54);
				dv[2] = t;
				dv[0] -= p[0];
				dv[1] -= p[1];
				dv[2] -= p[2];
				d = sqrt(dv[2] * dv[2] + dv[1] * dv[1] + dv[0] * dv[0]);
				if (best_e ==
					0) { /* NOLINT(bugprone-branch-clone): combining the two branches changes native codegen. */
					best = d;
					best_e = (char*) e;
				}
				else if (best > d) {
					best = d;
					best_e = (char*) e;
				}
			}
		}
		e = he_fn_Handlung();
	}
	return best_e;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char* he_FindAction0x18ByActor(char* b)
{
	char* r;

	for (r = he_fn_Handlung(); r != 0 && *r == 0x18; r = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) r)->f_c4.s32 == *(int*) (b + 4)) {
			return r;
		}
	}
	return 0;
}

#endif
#if defined(REBREW_GOLD)
#define ADDR_6A7E3C "Spy Killer"
#endif
/* ADDRESS: GOLDTL 0x00577e70 */
/* ADDRESS: GOLDDETL 0x0055dd40 */
/* ADDRESS: GOLD 0x0056f9d0 */
/* ADDRESS: GOLDDE 0x0056f740 */
unsigned int he_RunSpyKillerCheck(ENTITY_SLOT* assassin, char* action, char* spyAction)
{
	char message[1024];
	char* v3;
	char* ent;
	ENTITY_SLOT* v1;
	ENTITY_SLOT* v8;
	struct {
		float p1[4], p2[4];
	} positions;
	float dy;
	float dz;
	float t0;
	float t1;
	float s0;
	float s1;

	if (spyAction != 0 && *spyAction == 0x18) {
		if (((HE_ACTION_RECORD*) action)->f_c4.u32 < 0x14) {
			((HE_ACTION_RECORD*) action)->f_c4.u32 = ((HE_ACTION_RECORD*) action)->f_c4.u32 + 1;
			ent = gm_LookupEntityRecordById(*(unsigned int*) (spyAction + 0xd8));
			if (ent != 0 && *(int*) (ent + 0x184) != 0) {
				v3 = (char*) *(int*) (assassin->character_instance.s32 + 0x34);
				positions.p1[0] = (float) (double) (*(float*) (v3 + 0x4c));
				positions.p1[1] = (float) (double) (*(float*) (v3 + 0x50));
				positions.p1[2] = (float) (double) (*(float*) (v3 + 0x54));
				ent = (char*) *(int*) (*(int*) (ent + 0x184) + 0x34);
				positions.p2[0] = (float) (double) (*(float*) (ent + 0x4c));
				positions.p2[1] = (float) (double) (*(float*) (ent + 0x50));
				positions.p2[2] = (float) (double) (*(float*) (ent + 0x54));
				positions.p1[0] = positions.p1[0] - positions.p2[0];
				dy = positions.p1[1] - positions.p2[1];
				dz = positions.p1[2] - positions.p2[2];
				if ((float) sqrt(dz * dz + dy * dy + positions.p1[0] * positions.p1[0]) < 1850.0f) {
					v1 = (ENTITY_SLOT*) ((int) gm_EntitySlotTable + ((HE_ACTION_RECORD*) spyAction)->house * 0x21c);
					v8 = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) spyAction)->f_c4.u32);
					t0 = (float) (((HE_ACTION_RECORD*) spyAction)->f_e8 + 1) * 0.5f;
					t1 = (float) (((HE_ACTION_RECORD*) action)->f_c0 + 1) * 0.5f;
					s0 = gm_GetEntitySkill((char*) v1, 2);
					s1 = gm_GetEntitySkill((char*) v8, 2);
					if (s1 + t1 > s0 + t0) {
						*(unsigned int*) (spyAction + 0x84) = cm_SendSetHE(-1, (unsigned char*) spyAction);
						io_FormatTextBuffer(message, (char*) 0x4028, v8->entity_index.u16);
						((void (*)())
							 he_PostEntityMessage)(v1->entity_id.u32, -1, message, 1, 0x5fb, (char*) ADDR_6A7EA8);
						io_FormatTextBuffer(message, (char*) 0x4029, v1->entity_index.u16);
						((void (*)())
							 he_PostEntityMessage)(v8->entity_id.u32, -1, message, 1, 0x5fb, (char*) ADDR_6A7EA8);
						return 1;
					}
				}
				else {
					if (((HE_ACTION_RECORD*) spyAction)->f_b4.s32 != ((HE_ACTION_RECORD*) action)->f_ac.s32) {
						((HE_ACTION_RECORD*) action)->f_ac.s32 = ((HE_ACTION_RECORD*) spyAction)->f_b4.s32;
						cm_SendCancelCharacterActions(assassin->entity_id.u32);
						ch_StartMovement(
							assassin->entity_id.u32,
							((HE_ACTION_RECORD*) spyAction)->f_b4.u32,
							-1,
							0,
							1,
							(char*) ADDR_6A7E3C
						);
					}
					return 0;
				}
			}
		}
	}
	return 0xffffffff;
}
#if defined(REBREW_GOLD)
#undef ADDR_6A7E3C
#endif
