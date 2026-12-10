#include <string.h>
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern double dbl_1_0_alt;
extern double dbl_0_7;
extern char* cm_PacketDeltaBase;

int gm_RandomMod(unsigned short);
float gm_RandomFloat01(void);
int cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_RequestChangeAttribute(void);
void cm_SendCopyEntityData(int);
int ch_StartMovement(int, int, int, char*, int, char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
BUILDING_RECORD* gm_SetupEntityQuery(char*);
BUILDING_RECORD* gm_SearchTable67(int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_GetBuildingTechEffect(unsigned char*, int, int);
void io_FormatTextBuffer(char*, int, ...);
#include "Develop/DieGildeAddOn/game/he_action.h"
int gm_IsEntityAtBuilding(char*, char*);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void he_FreeAction(int);
int gm_HasActiveSpecialObject(char*, int);

/* Gold operands verified in the native kidnapping handler at 0x00560bf0. */
#if defined(REBREW_GOLD)
#define ENTFUEHREN_MOVE_TAG (0x62796c)
#define ENTFUEHREN_CAPTURE_TAG (0x627958)
#define ENTFUEHREN_SUCCESS_TAG (0x627944)
#define ENTFUEHREN_VICTIM_TAG (0x627930)
#define ENTFUEHREN_WITNESS_TAG (0x62791c)
#define ENTFUEHREN_FAILURE_TAG (0x627908)
#define ENTFUEHREN_PLAYER_ID_BASE (0x770b84)
#define ENTFUEHREN_PLAYER_ID_END (0x7d5f84)
#define dbl_1_0_alt (*(double*) 0x5eb8a8)
#define dbl_0_7 (*(double*) 0x5ee150)
#define flt_0_5 (*(float*) 0x5eb7ac)
#define flt_1_0 (*(float*) 0x5eb780)
#elif defined(REBREW_GOLDDE)
#define ENTFUEHREN_MOVE_TAG (0x650c2c)
#define ENTFUEHREN_CAPTURE_TAG (0x650c18)
#define ENTFUEHREN_SUCCESS_TAG (0x650c04)
#define ENTFUEHREN_VICTIM_TAG (0x650bf0)
#define ENTFUEHREN_WITNESS_TAG (0x650bdc)
#define ENTFUEHREN_FAILURE_TAG (0x650bc8)
#define ENTFUEHREN_PLAYER_ID_BASE (0x79cd44)
#define ENTFUEHREN_PLAYER_ID_END (0x802144)
#else
#define ENTFUEHREN_MOVE_TAG (0x6a69bc)
#define ENTFUEHREN_CAPTURE_TAG (0x6a69a8)
#define ENTFUEHREN_SUCCESS_TAG (0x6a6994)
#define ENTFUEHREN_VICTIM_TAG (0x6a6980)
#define ENTFUEHREN_WITNESS_TAG (0x6a696c)
#define ENTFUEHREN_FAILURE_TAG (0x6a6958)
#define ENTFUEHREN_PLAYER_ID_BASE (0x7f4ca4)
#define ENTFUEHREN_PLAYER_ID_END (0x85a0a4)
#endif

/* queued scene action handed to the packet builder */
/* SIZE 0xf8 */
typedef struct {
	int pad00;
	unsigned char kind;	/* +0x04 */
	char pad05[3];
	int who;		/* +0x08 */
	int target;		/* +0x0c */
	char pad10[0x18];
	pos14_7f4c00 when;	/* +0x28 */
	unsigned char flag;	/* +0x36 */
	char pad37[0x21];
	int ent;		/* +0x58 */
	int house;		/* +0x5c */
	char pad60[0x98];
} Msg_568ed0;


/* Runs the three-step trade window: open it, wait until a scene slot reports
 * the matching partner, then queue the packet for the selected house. */
/* ADDRESS: GOLDTL 0x00568ed0 */
/* ADDRESS: GOLDDE 0x0054ef10 */
void he_RunEntfuehren(char* action)
{
	char buf[0x200];
	char* obj;
	BUILDING_RECORD* ent;
	ENTITY_SLOT* hs;
	char* ent2;
	char* p;
	char* r;
	int i = 0;
	int sel = 0;
	int cnt = 0;
	int n;
	int upto;
	float total;
	float countf;
	float chance;

	switch (((HE_ACTION_RECORD*) action)->f_70) {
	case 0:
		obj = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (obj == 0) {
			((HE_ACTION_RECORD*) action)->f_70 = -1;
			return;
		}
		ent = gm_SetupEntityQuery(obj);
		if (ent == 0) {
			((HE_ACTION_RECORD*) action)->f_70 = -1;
			return;
		}
		i = 8;
		p = action + 0x8c;
		do {
			if (*(int*) p != -1) {
				hs = gm_LookupEntityRecordById(*(int*) p);
				((void (*)(unsigned char*, char*, unsigned int, unsigned char*)) he_AssignActionSlot)(0, 0, hs->entity_index.u16, (unsigned char*) action);
				cm_SendCancelCharacterActions(*(int*) p);
				ch_StartMovement(*(int*) p, *(int*) (obj + 1), *(int*) (((char *) ent) + 2), 0, 1,
				             (char*) ENTFUEHREN_MOVE_TAG);
			}
			p += 4;
		} while (--i != 0);
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0x1e, 0);
		((HE_ACTION_RECORD*) action)->f_70 = 1;
		return;
	case 1:
		ent2 = (char*) gm_SearchTable67(((HE_ACTION_RECORD*) action)->f_b0);
		if (ent2 == 0) {
			((HE_ACTION_RECORD*) action)->f_70 = -1;
			return;
		}
		for (i = 0, p = action + 0x8c; i < 8; i++, p += 4) {
			if (*(int*) p == -1) {
				continue;
			}
			hs = gm_LookupEntityRecordById(*(int*) p);
			if (hs->f_184.s32 == 0) {
				continue;
			}
			if (gm_IsEntityAtBuilding((char *) hs, ent2) == 0) {
				goto used;
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0, 1);
		((HE_ACTION_RECORD*) action)->f_70 = 2;
		return;
	used:
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0xa, 0);
		return;
	case 2:
		obj = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
		hs = gm_LookupEntityRecordById(
		    *(int*) (ENTFUEHREN_PLAYER_ID_BASE + ((HE_ACTION_RECORD*) action)->house * 0x21c));
		ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
		/* Native jumps the null checks to the local 0x1b1 exit, not case 0's exit. */
		if (ent != 0 && obj != 0 && hs != 0) {
			if (*(unsigned char*) (obj + 0x1b1) != 0) {
				*(unsigned int*) (action + 0x70) = 0xffffffff;
				return;
			}
			ent2 = (char*) gm_SetupEntityQuery((char *) ent);
			total = 0;
			n = 8;
			p = action + 0x8c;
			do {
				if (*(int*) p != -1) {
					cm_SendCancelCharacterActions(*(int*) p);
					ch_StartMovement(*(int*) p, ent->entity_id.s32, *(int*) (ent2 + 2), 0, 0,
					             (char*) ENTFUEHREN_MOVE_TAG);
					cnt++;
					r = (char*) gm_LookupEntityRecordById(*(int*) p);
					total = total + (float) *(unsigned char*) (r + 0x83);
				}
				p += 4;
			} while (--n != 0);
			countf = cnt;
			chance = ((float) gm_GetBuildingTechEffect((unsigned char*) ent, 0xf, 1) * 0.01f + dbl_1_0_alt) *
			         ((countf * 0.1f + flt_1_0) * (total / countf));
			if ((float) (chance / (float) *(unsigned char*) (obj + 0x83)) >
			    (gm_RandomFloat01() + flt_0_5)) {
				sel = 1;
			}
			if (gm_HasActiveSpecialObject(obj, 0x17c) != 0) {
				if (hs->entity_state.u8 == 6 || hs->entity_state.u8 == 7) {
					io_FormatTextBuffer(buf, 0xff4);
					he_PostEntityMessage(hs->entity_id.s32, -1, buf, 0, 0x5fa, 0);
				}
				((HE_ACTION_RECORD*) action)->f_70 = -1;
				return;
			}
			if (sel != 0) {
				if (ent->f_65.s32 != -1) {
					((HE_ACTION_RECORD*) action)->f_70 = -1;
					return;
				}
				r = (char*) gm_QueryEntities(ent->f_5d.s32, 1, 0, 0x65);
				if (*(int*) (obj + 0x184) != 0) {
					cm_SendCancelCharacterActions(*(int*) (obj + 4));
					cm_RequestChrMoveToUniverse(*(int*) (obj + 4), ent->entity_id.s32, *(int*) (r + 2),
					             (char*) ENTFUEHREN_CAPTURE_TAG);
				}
				if (hs->entity_state.u8 == 6 || hs->entity_state.u8 == 7) {
					io_FormatTextBuffer(buf, 0x19bc, 0x19c1, *(unsigned short*) obj,
					             *(unsigned short*) obj, ent);
					he_MessageBoxQuickjump(hs->entity_id.s32, hs->entity_id.s32, buf, 0, 0x5fa,
					             ent->entity_id.s32, *(int*) (r + 2), 0, (char*) ENTFUEHREN_SUCCESS_TAG);
				}
				if (*(unsigned char*) (obj + 2) == 6 || *(unsigned char*) (obj + 2) == 7) {
					io_FormatTextBuffer(buf, 0x19be);
					he_PostEntityMessage(*(int*) (obj + 4), *(int*) (obj + 4), buf, 0, 0x5fb,
					             (char*) ENTFUEHREN_VICTIM_TAG);
				}
				if (*(unsigned char*) (obj + 2) == 6 || *(unsigned char*) (obj + 2) == 5) {
					for (n = ENTFUEHREN_PLAYER_ID_BASE; n < ENTFUEHREN_PLAYER_ID_END; n += 0x21c) {
						if (*(unsigned char*) (n - 2) != 6 &&
						    *(unsigned char*) (n - 2) != 7) {
							continue;
						}
						if (*(int*) n == *(int*) (obj + 4) ||
						    *(int*) n == hs->entity_id.s32) {
							continue;
						}
						io_FormatTextBuffer(buf, 0x19c0, *(unsigned short*) obj);
						he_PostEntityMessage(*(int*) n, -1, buf, 0, 0x5ec, (char*) ENTFUEHREN_WITNESS_TAG);
					}
				}
				cm_BeginPacketFieldDelta((char *) ent, ent->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, (((char *) ent) - cm_PacketDeltaBase + 0x65), obj + 4);
				cm_RequestChangeAttribute();
				cm_SendBlockCharacter(*(int*) (obj + 4), 5, 0);
				{
					Msg_568ed0 msg;

					memset(&msg, 0, sizeof(msg));
					msg.kind = 0x3d;
					msg.who = hs->entity_id.s32;
					msg.target = ent->entity_id.s32;
					msg.when = gm_GameTime;
					msg.flag = 0x12;
					msg.ent = *(int*) (obj + 4);
					msg.house = ent->entity_id.s32;
					cm_SendCopyEntityData((int) &msg);
				}
			} else {
				if (hs->entity_state.u8 == 6 || hs->entity_state.u8 == 7) {
					io_FormatTextBuffer(buf, 0x19bd, *(unsigned short*) obj, 0x19c1);
					he_PostEntityMessage(hs->entity_id.s32, hs->entity_id.s32, buf, 1, 0x5f0,
					             (char*) ENTFUEHREN_FAILURE_TAG);
				}
				if (*(unsigned char*) (obj + 2) == 6 || *(unsigned char*) (obj + 2) == 7) {
					io_FormatTextBuffer(buf, 0x19bf, hs->entity_index.u16);
					he_PostEntityMessage(*(int*) (obj + 4), *(int*) (obj + 4), buf, 1, 0x5fa, 0);
				}
				i = 8;
				p = action + 0x8c;
				do {
					if (*(int*) p != -1) {
						r = (char*) gm_LookupEntityRecordById(*(int*) p);
						upto = (unsigned short) gm_RandomMod((int) *(float*) (r + 0x1c));
						gm_ApplyEntityHealthDelta(*(unsigned short*) r,
						             -((double) upto * dbl_0_7 +
						                     (double) *(float*) (r + 0x1c) * 0.5));
					}
					p += 4;
				} while (--i != 0);
			}
			p = action + 0x8c;
			for (i = 8; i != 0; i--) {
				if (*(int*) p != -1) {
					r = (char*) gm_LookupEntityRecordById(*(int*) p);
					if (r != 0) {
						((void (*)(unsigned char*, char*, unsigned int, unsigned char*)) he_AssignActionSlot)((unsigned char*) ent, 0, *(unsigned short*) r, 0);
					}
				}
				p += 4;
			}
			he_FreeAction((int) action);
			return;
		}
		*(unsigned int*) (action + 0x70) = 0xffffffff;
		return;
	case -2:
	case -1:
		obj = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (obj != 0) {
			i = (int) gm_SetupEntityQuery(obj);
		}
		p = action + 0x8c;
		n = 8;
		do {
			if (*(int*) p != -1) {
				hs = gm_LookupEntityRecordById(*(int*) p);
				if (hs != 0) {
					cm_SendCancelCharacterActions(*(int*) p);
					if (obj != 0) {
						if (i != 0) {
							ch_StartMovement(*(int*) p, *(int*) (obj + 1),
							             *(int*) (i + 2), 0, 0, (char*) ENTFUEHREN_MOVE_TAG);
						}
						((void (*)(unsigned char*, char*, unsigned int, unsigned char*)) he_AssignActionSlot)((unsigned char*) obj, 0, hs->entity_index.u16, 0);
					}
				}
			}
			p += 4;
		} while (--n != 0);
		he_FreeAction((int) action);
		return;
	}
}
