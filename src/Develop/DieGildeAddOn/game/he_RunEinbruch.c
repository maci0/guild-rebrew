#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char str_empty;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern double g_665ed0;
extern int gm_GameTimeSliceDword;
extern unsigned char gm_ActiveTownIndex;

/* Out-parameter block of the entity search helper at 0x55be70. */
typedef struct {
	void* obj;      /* +0x00 */
	float radius;   /* +0x04 */
	void* owner;    /* +0x08 */
	void* found;    /* +0x0c */
} SEARCH;

int __cdecl io_FormatTextBuffer(void*, int, ...);
void __cdecl he_MessageBoxQuickjump(unsigned int, int, char*, int, int, int, int, int, char*);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);
void __cdecl ch_StartMovement(int, int, int, int, int, char*);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
void __cdecl cm_SendSellObjekt(int, int, int, int, int);
void __cdecl cm_SendRemoveLinkedObject(int, int, int);
void __cdecl cm_SendCancelCharacterActions(int);
void __cdecl cm_RequestLinkEvidence(int, int);
char* __cdecl cm_GetCommandResult(int);
int __cdecl cm_GetCommandStatus(int);
void __cdecl cm_AppendPacketFieldValue(int, int, int, int*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
BUILDING_RECORD* __cdecl gm_SetupEntityQuery(char*);
void __cdecl he_AssignActionSlot(char*, int, int, int);
int __cdecl gm_IsEntityAtBuilding(char*, char*);
int __cdecl he_DetectNearbyPatrolAction(int*);
int __cdecl gm_TryRecordCrime(int, int, int, int, int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
void __cdecl gm_AddTime(void*, int, int, int);
int __cdecl gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl gm_GetScaledEntitySkill(char*, int);
ENTITY_TABLE_ENTRY* __cdecl gm_GetEntityTableEntry(char*);
int __cdecl gm_EvalEntityInventoryValue(char*, int*);
int __cdecl gm_GetBuildingTechEffect(char*, int, int);
int __cdecl gm_ConvertUnitsToAmount(int, unsigned char);
int __cdecl gm_RandomMod(int);
double __cdecl gm_RandomFloat01(void);
int __cdecl _ftol(void);
int __cdecl sprintf(char*, const char*, ...);
void __cdecl he_FreeAction(char*);
int __cdecl he_HasNoActiveAction0x62(char*);
float __cdecl gm_ApplyEntityHealthDelta(unsigned short, int);
float __cdecl gm_GetSeasonPrice(int id, unsigned char a);
int __cdecl gm_GetMsgField(char*, char*);
int __cdecl gm_GetMsgField(char*, char*);

#if defined(REBREW_GOLDDE)
#define EINBRUCH_TIME_HEAD (0x79cca0)
#define EINBRUCH_TIME_NEXT (0x79cca4)
#define EINBRUCH_TIME_TAIL (0x79ccac)
#define EINBRUCH_PLAYER_BASE (0x79cd40)
#define EINBRUCH_PLAYER_ID_BASE (0x79cd44)
#define EINBRUCH_AMOUNT_FORMAT (0x6364dc)
#define EINBRUCH_ITEM_NAMES (0x144c920)
#define EINBRUCH_EMPTY_LOOT_TEXT (0x1450a30)
#define EINBRUCH_TIME_SLICE (*(int*)0x79cca8)
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x561cc0: loads at 0x561d7e..0x561f3b and 0x5627c6..0x562878 */
#define EINBRUCH_TIME_HEAD (0x770ae0)
#define EINBRUCH_TIME_NEXT (0x770ae4)
#define EINBRUCH_TIME_TAIL (0x770aec)
#define EINBRUCH_PLAYER_BASE (0x770b80)
#define EINBRUCH_PLAYER_ID_BASE (0x770b84)
#define EINBRUCH_AMOUNT_FORMAT (0x60d224)
#define EINBRUCH_ITEM_NAMES (0x143c860)
#define EINBRUCH_EMPTY_LOOT_TEXT (0x1440970)
#define EINBRUCH_TIME_SLICE (gm_GameTimeSliceDword)
#define flt_0_01 0.01f
#else
#define EINBRUCH_TIME_HEAD (0x7f4c00)
#define EINBRUCH_TIME_NEXT (0x7f4c04)
#define EINBRUCH_TIME_TAIL (0x7f4c0c)
#define EINBRUCH_PLAYER_BASE (0x7f4ca0)
#define EINBRUCH_PLAYER_ID_BASE (0x7f4ca4)
#define EINBRUCH_AMOUNT_FORMAT (0x68bea4)
#define EINBRUCH_ITEM_NAMES (0x14a79c0)
#define EINBRUCH_EMPTY_LOOT_TEXT (0x14abad0)
#define EINBRUCH_TIME_SLICE (gm_GameTimeSliceDword)
#endif

/* The 14-byte message block published by the server at EINBRUCH_TIME_HEAD. */
#define MSG_COPY(dst) \
	do { \
		char* _msg = (dst); \
		*(int*) _msg = *(int*) EINBRUCH_TIME_HEAD; \
		*(int*) (_msg + 4) = *(int*) EINBRUCH_TIME_NEXT; \
		*(int*) (_msg + 8) = EINBRUCH_TIME_SLICE; \
		*(unsigned short*) (_msg + 12) = *(unsigned short*) EINBRUCH_TIME_TAIL; \
	} while (0)

/* Advances the active message of the player object through its states. */
/* ADDRESS: GOLDTL 0x00569ff0 */
/* ADDRESS: GOLDDE 0x00550030 */
void __cdecl he_RunEinbruch(char* e)
{
	int flag;
	char* px;
	OBJECT_INSTANCE* cnt2;
	int num;
	BUILDING_RECORD* pa;
	int hits;
	char* pb;
	char* q;
	char* pc;
	float fv;
	int n;
	ENTITY_SLOT* o;
	SEARCH s;
	char b200[0x200];
	char b100[0x100];
	char b400[0x400];

	num = 0;
	pc = 0;
	hits = 0;
	cnt2 = 0;
	switch (*(int*) (e + 0x70)) {
	case 0:
		pa = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
		if (pa == 0) {
			*(int*) (e + 0x70) = -1;
			return;
		}
		{
			int* p;

			p = (int*) (e + 0x8c);
			n = 8;
			do {
				if (*p != -1) {
					o = gm_LookupEntityRecordById(*p);
					if (o != 0) {
						he_AssignActionSlot((char *) pa, 0, o->entity_index.u16, e);
						cm_SendCancelCharacterActions(*p);
						ch_StartMovement(*p, pa->entity_id.s32, -1, 0, 1, "Einbruch");
					}
				}
				p++;
			} while (--n);
		}
		MSG_COPY(e + 0x52);
		gm_AddTime(e + 0x52, 0, 4, 0);
		*(int*) (e + 0x70) = 1;
		return;
	case 1:
		pa = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
		if (pa == 0) {
			*(int*) (e + 0x70) = -1;
			return;
		}
		{
			int* p;

			p = (int*) (e + 0x8c);
			for (num = 0; num < 8; num++) {
				if (*p != -1) {
					o = gm_LookupEntityRecordById(*p);
					if (o != 0 && o->f_184.s32 != 0) {
						if (gm_IsEntityAtBuilding((char *) o, (char *) pa) == 0) {
							MSG_COPY(e + 0x52);
							gm_AddTime(e + 0x52, 0, 4, 0);
							return;
						}
					}
				}
				p++;
			}
		}
		MSG_COPY(e + 0x52);
		gm_AddTime(e + 0x52, 0, 0, 1);
		*(int*) (e + 0x70) = 2;
		return;
	case 2:
		pa = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
		if (pa != 0) {
			s.obj = pa;
			s.radius = 5000.0f;
			s.owner = e;
			s.found = 0;
			px = (char*) (EINBRUCH_PLAYER_BASE + pa->slot_index.u16 * 0x21c);
			if (he_DetectNearbyPatrolAction((int*) &s) != 0) {
				*(int*) (e + 0xb4) = gm_TryRecordCrime(0x17, 1,
				        *(int*) (EINBRUCH_PLAYER_ID_BASE + *(unsigned short*) (e + 8) * 0x21c),
				        *(int*) (px + 4), pa->entity_id.s32);
				*(int*) (e + 0xb8) = *(int*) ((char*) s.found + 4);
				*(int*) (e + 0xbc) = *(int*) ((char*) s.found + 0xb0);
				*(int*) (e + 0x70) = 3;
				MSG_COPY(e + 0x52);
				return;
			}
		}
		*(int*) (e + 0x70) = 5;
		MSG_COPY(e + 0x52);
		gm_AddTime(e + 0x52, 0, 0xf, 0);
		return;
	case 3:
		if (*(int*) (e + 0xb4) != -1 && cm_GetCommandStatus(*(int*) (e + 0xb4)) == 0) {
			return;
		}
		pa = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
		pb = (char*) he_StartHandlungSearch(1, 1, *(int*) (e + 0xb8));
		if (pa == 0 || pb == 0) {
			goto fail;
		}
		if (*(int*) (pb + 0xd4) != *(int*) (e + 4)) {
			goto fail;
		}
		if (*(int*) (e + 0xb4) == -1) {
			goto fail;
		}
		px = (char*) (EINBRUCH_PLAYER_BASE + *(unsigned short*) (pb + 8) * 0x21c);
		q = (char*) cm_GetCommandResult(*(int*) (e + 0xb4));
		if (px != 0 && q != 0) {
			cm_RequestLinkEvidence(*(int*) q, *(int*) (px + 4));
		}
		*(int*) (e + 0x70) = 4;
		gm_AddTime(e + 0x52, 0, 0xa, 0);
		return;
	case 4:
		pb = (char*) he_StartHandlungSearch(1, 1, *(int*) (e + 0xb8));
		if (pb == 0) {
			*(int*) (e + 0x70) = -1;
			return;
		}
		if (*(int*) (pb + 0xd4) == *(int*) (e + 4)) {
			gm_AddTime(e + 0x52, 0, 6, 0);
			return;
		}
		pa = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
		if (pa != 0) {
			pc = 0;
			q = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb0));
			if (q != 0) {
				pc = (char*) gm_LookupEntityRecordById(*(int*) (EINBRUCH_PLAYER_ID_BASE + *(unsigned short*) (q + 0x27) * 0x21c));
			}
			px = (char*) (EINBRUCH_PLAYER_BASE + *(unsigned short*) (pb + 8) * 0x21c);
			if (px != 0 && pc != 0) {
				num = gm_ConvertUnitsToAmount((gm_RandomMod(0xc8) & 0xffff) + 0x226, (char) gm_ActiveTownIndex);
				io_FormatTextBuffer(b200, 0x19ea, pa, num, *(unsigned short*) px);
				he_PostEntityMessage(*(int*) (pc + 4), *(int*) (pc + 4), b200, 1, 0x5f0,
				        "_NACHRICHTEN_HS_76");
				io_FormatTextBuffer(b200, 0x19eb, pa, num);
				he_PostEntityMessage(*(int*) (px + 4), *(int*) (px + 4), b200, 1, 0x5f0,
				        "_NACHRICHTEN_HS_77");
				cm_RequestTransferCurrencyNoKill(*(int*) (pc + 4), *(int*) (px + 4), (char) gm_ActiveTownIndex, num);
			}
			q = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xbc));
			if (q != 0) {
				cm_BeginPacketFieldDelta(q, *(int*) (q + 1));
				cm_AppendPacketFieldValue(4, 1, 0x65, &num);
				cm_RequestChangeAttribute();
			}
		}
		{
			int* p;

			p = (int*) (e + 0x8c);
			n = 8;
			do {
				if (*p != -1) {
					o = gm_LookupEntityRecordById(*p);
					if (o != 0) {
						gm_ApplyEntityHealthDelta(o->entity_index.s16, -100 - (gm_RandomMod(0x64) & 0xffff));
					}
				}
				p++;
			} while (--n);
		}
		q = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb0));
		if (q != 0) {
			pc = (char*) gm_SetupEntityQuery(q);
			{
				int* p;

				p = (int*) (e + 0x8c);
				n = 8;
				do {
					if (*p != -1) {
						cm_SendCancelCharacterActions(*p);
						ch_StartMovement(*p, *(int*) (q + 1), *(int*) (pc + 2), 0,
						        0, "Entdeckt");
					}
					p++;
				} while (--n);
			}
		}
		*(int*) (e + 0x70) = -1;
		return;
	case 5:
		pa = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
		pb = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb0));
		if (pb != 0) {
			pc = (char*) gm_LookupEntityRecordById(*(int*) (EINBRUCH_PLAYER_ID_BASE + *(unsigned short*) (pb + 0x27) * 0x21c));
		}
		if (pa == 0 || pc == 0) {
			goto fail;
		}
		px = (char*) (EINBRUCH_PLAYER_BASE + pa->slot_index.u16 * 0x21c);
		if (px == 0) {
			*(int*) (e + 0x70) = -1;
			return;
		}
		if (pb != 0) {
			q = (char*) gm_SetupEntityQuery(pb);
			num = gm_QueryEntities(*(int*) (pb + 0x5d), 2, 6, 0, 0x116);
			{
				int* p;

				p = (int*) (e + 0x8c);
				n = 8;
				do {
					if (*p != -1) {
						o = gm_LookupEntityRecordById(*p);
						if (o != 0) {
							cm_SendCancelCharacterActions(*p);
							ch_StartMovement(*p, *(int*) (pb + 1), *(int*) (q + 2), 0,
							        0, "Einbruch");
							hits++;
							gm_GetScaledEntitySkill((char *) o, 2);
							he_AssignActionSlot(pb, 0, o->entity_index.u16, 0);
						}
					}
					p++;
				} while (--n);
			}
			cnt2 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (pb + 0x5d), 1, 0, 0xca);
			if (cnt2 != 0) {
				while (*(int*) (((char *) cnt2) + 0x2a) != pa->entity_id.s32) {
					cnt2 = gm_NextEntityQueryMatch();
					if (cnt2 == 0) {
						break;
					}
				}
			}
			if (cnt2 == 0) {
				fv = 0.001f;
			} else {
				num = cnt2->f_37;
				fv = (float) num * 0.01;
				if (0.001f > fv) {
					fv = 0.001f;
				}
			}
			num = gm_GetBuildingTechEffect((char *) pa, 7, 1);
			*(float*) &num = (float) num * flt_0_01;
			fv = fv - *(float*) &num * g_665ed0;
			if (fv > gm_RandomFloat01()) {
				flag = 1;
			} else {
				flag = 0;
			}
		}
		if (he_HasNoActiveAction0x62((char *) pa) == 0) {
			flag = 0;
		}
		gm_TryRecordCrime(0x17, 1,
		        *(int*) (EINBRUCH_PLAYER_ID_BASE + *(unsigned short*) (pb + 0x27) * 0x21c),
		        *(int*) (px + 4), pa->entity_id.s32);
		if (flag != 0) {
			memset(b400, 0, 0x400);
			b400[0] = str_empty;
		}
		pa = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
		if (pa == 0) {
			goto after;
		}
		if (flag != 0) {
			num = gm_QueryEntities(pa->f_5d.s32, 2, 6, 0, 0x2a);
			gm_EvalEntityInventoryValue((char *) pa, (int*) &cnt2);
			hits = (int) (((float) (gm_RandomMod(0x32) & 0xffff) * 0.001f
			        + 1.0) * (float) (int) cnt2);
			num = (int) (((float) gm_GetBuildingTechEffect((char *) pa, 7, 1) * 0.0025f
			        + 1.0f) * (float) hits);
			num = num < 0 ? 0 : num;
			io_FormatTextBuffer(b400, EINBRUCH_AMOUNT_FORMAT, num);
			strcat(b400, b100);
			cm_RequestTransferCurrencyNoKill(*(int*) (pc + 4), *(int*) (px + 4), (char) gm_ActiveTownIndex, num);
			cm_BeginPacketFieldDelta(pb, *(int*) (pb + 1));
			cm_AppendPacketFieldValue(4, 1, 0x69, &flag);
			cm_RequestChangeAttribute();
		} else {
			pa = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
			if (pa == 0) {
				goto after;
			}
			if (*(char*) (pc + 2) == 6 || *(char*) (pc + 2) == 7) {
				io_FormatTextBuffer(b200, 0x19e7, 0x19c1, *(unsigned short*) px, pa);
				he_MessageBoxQuickjump(*(int*) (pc + 4), *(int*) (pc + 4), b200, 1, 0x5f0,
				        pa->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_75");
			}
			if (*(char*) (px + 2) == 6 || *(char*) (px + 2) == 7) {
				io_FormatTextBuffer(b200, 0x19e9, pa);
				he_MessageBoxQuickjump(*(int*) (px + 4), *(int*) (px + 4), b200, 1, 0x5f0,
				        pa->entity_id.s32, -1, 0, 0);
			}
		}
		if (cnt2 != 0) {
			if (num != 0) {
				cnt2 = (OBJECT_INSTANCE*) gm_QueryEntities(cnt2->children, 1, 5);
				while (cnt2 != 0) {
					unsigned short r;

					r = gm_RandomMod(0x64) & 0xffff;
					if (r > 0x32 && cnt2->type.u16 != 0x1c7
					        && cnt2->type.u16 != 0x1c4
					        && cnt2->type.u16 != 0x1c5
					        && cnt2->type.u16 != 0x1c6
					        && cnt2->type.u16 != 0x2af
					        && cnt2->type.u16 != 0x2b0
					        && cnt2->type.u16 != 0x1c1
					        && cnt2->type.u16 != 0x1c2
					        && cnt2->type.u16 != 0x1c3) {
						num = (int) ((float) gm_GetMsgField((char *) pa, (char *) cnt2)
						        * ((float) hits * 0.1));
						if (num < 1) {
							num = 1;
						}
						sprintf(b100, "%i %s$A", num,
						        *(char**) (cnt2->type.u16 * 8 + EINBRUCH_ITEM_NAMES));
						strcat(b400, b100);
						cm_SendSellObjekt(*(int*) (pb + 2), *(int*) (q + 2),
						        cnt2->type.u16, cnt2->entity_id.s32,
						        (char) gm_ActiveTownIndex);
						flag = (int) (gm_GetSeasonPrice(cnt2->type.u16,
						        (char) gm_ActiveTownIndex) * (float) num + (float) flag);
					}
					cnt2 = gm_NextEntityQueryMatch();
				}
			} else {
				strcpy(b400, *(char**) EINBRUCH_EMPTY_LOOT_TEXT);
			}
		}
		q = (char*) gm_GetEntityTableEntry(q);
		if (q != 0) {
			*(int*) (q + 0x14) += flag;
		}
		*(int*) (pb + 0x4d) += flag;
		if (*(char*) (pc + 2) == 6 || *(char*) (pc + 2) == 7) {
			io_FormatTextBuffer(b200, 0x19e6, 0x19c1, *(unsigned short*) px, pa);
			strcat(b200, b400);
			he_MessageBoxQuickjump(*(int*) (pc + 4), *(int*) (pc + 4), b200, 1, 0x5f0,
			        pa->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_74");
		}
		if (*(char*) (px + 2) == 6 || *(char*) (px + 2) == 7) {
			io_FormatTextBuffer(b200, 0x19e8, pa, flag);
			he_MessageBoxQuickjump(*(int*) (px + 4), *(int*) (px + 4), b200, 0, 0x5f0,
			        pa->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_27");
		}
	after:
		if (cnt2 != 0) {
			q = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb0));
			if (q != 0) {
				cm_SendRemoveLinkedObject(*(int*) (q + 1), -1, cnt2->entity_id.s32);
				he_FreeAction(e);
				return;
			}
		}
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		pb = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb0));
		if (pb != 0) {
			px = (char*) gm_SetupEntityQuery(pb);
		}
		{
			int* p;

			p = (int*) (e + 0x8c);
			n = 8;
			do {
				if (*p != -1) {
					o = gm_LookupEntityRecordById(*p);
					if (o != 0) {
						cm_SendCancelCharacterActions(*p);
						if (pb != 0 && px != 0) {
							ch_StartMovement(*p, *(int*) (pb + 1), *(int*) (px + 2), 0,
							        0, "Einbruch");
						} else {
							ch_StartMovement(*p, -1, -1, 0, 0, "Einbruch");
						}
						he_AssignActionSlot(0, 0, o->entity_index.u16, 0);
					}
				}
				p++;
			} while (--n);
		}
		he_FreeAction(e);
		return;
	default:
		return;
	}
fail:
	*(int*) (e + 0x70) = -1;
	return;
}
