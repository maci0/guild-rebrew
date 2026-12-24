#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
#pragma pack(1)
/* message record handed to cm_RequestAllocWarEvent */
typedef struct {
	pos14_7f4c00 stamp; /* +0x00 */
	int f0e;            /* +0x0e */
	int f12;            /* +0x12 */
	int f16;            /* +0x16 */
	char f1a;           /* +0x1a */
	char f1b;           /* +0x1b */
} Msg56;
/* SIZE 0x1c */
#pragma pack()

extern pos14_7f4c00 gm_GameTime;

extern unsigned short* gm_StartFilteredEntitySearch(int, ...);
extern char* gm_LookupEntityRecordById(int id);
extern void ch_StartMovement(int, int, int, char*, int, char*);
#include "Develop/DieGildeAddOn/game/he_action.h"
extern void gm_AddTime(pos14_7f4c00*, int, int, int);
extern int gm_IsEntityAtBuilding(char*, char*);
extern int gm_GetScaledEntitySkill(char*, int);
extern void he_FreeAction(char*);
extern unsigned short* gm_QueryEntities(int, int, ...);
extern int gm_CalcPersonWealth(unsigned short raw_idx);
extern int gm_GetMsgField(char*, char*);
extern float gm_GetSeasonPrice(int, unsigned char);
extern void* gm_NextEntityQueryMatch(void);
extern int gm_RandomMod(int);
extern int gm_GetBuildingTechEffect(unsigned char*, int, int);
extern void cm_RequestAllocWarEvent(char*, char*);
extern char* gm_FindBuildingOwner(char*);
extern unsigned short* gm_SetupEntityQuery(unsigned char*);
extern int gm_FindBuildingPrimarySlot(unsigned char*);
extern void io_FormatTextBuffer(char*, int, ...);
extern void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, char*, char*);

/* ADDRESS: GOLDTL 0x0056aef0 */
/* ADDRESS: GOLDDETL 0x00550ef0 */
/* ADDRESS: GOLD 0x00562bc0 */
/* ADDRESS: GOLDDE 0x005628e0 */
void he_RunGebSpionage(char* action)
{
	char* e;
	char* q;
	char* h;
	BUILDING_RECORD* h2;
	ENTITY_SLOT* r;
	ENTITY_SLOT* ent;
	char* u;
	int n;
	int v;
	int t;
	int k;
	int i;
	double d;
	float x;
	float amount;
	Msg56 m;
	char buf[0x400];

	q = 0;
	u = 0;
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (h == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		for (n = 0; n < 8; n++) {
			e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
			if (e != 0) {
				cm_SendCancelCharacterActions(*(int*) (e + 4));
				ch_StartMovement(*(int*) (e + 4), ((BUILDING_RECORD*) h)->entity_id.s32, -1, 0, 1, "GebSpionage");
				((void (*)(char*, char*, unsigned int, char*)) he_AssignActionSlot)(h, 0, *(unsigned short*) e, action);
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0xa, 0);
		((HE_ACTION_RECORD*) action)->action_state = 1;
		return;

	case 1:
		v = 1;
		h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (h == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		for (n = 0; n < 8; n++) {
			e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
			if (e != 0 && *(int*) (e + 0x184) != 0) {
				if (gm_IsEntityAtBuilding(e, h) == 0) {
					e = *(char**) (e + 0x184);
					if (*(int*) (e + 0x128) != 0) {
						v = 0;
					}
				}
			}
		}
		if (v != 0) {
			t = 0;
			k = 0;
			for (n = 0; n < 8; n++) {
				e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
				if (e != 0) {
					t += gm_GetScaledEntitySkill(e, 2);
					k++;
				}
			}
			if (k == 0) {
				he_FreeAction(action);
				return;
			}
			t = t / k;
			d = (1.0 > (double) t) ? 1.0 : (double) t;
			h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
			if (h == 0) {
				((HE_ACTION_RECORD*) action)->action_state = -1;
				return;
			}
			v = gm_GetBuildingProtLevel((unsigned char*) h);
			x = (v * 120.0);
			x = x * (252.0f / (int) d) / k;
			if (2880.0f < x) {
				x = 2880.0f;
			}
			*(pos14_7f4c00*) (action + 0x44) = gm_GameTime;
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, x, 0);
			((HE_ACTION_RECORD*) action)->action_state = 2;
			return;
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 5, 0);
		return;

	case 2:
		h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (h == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(
			((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) h)->slot_index.u16].entity_id
		);
		q = (char*) gm_SetupEntityQuery((unsigned char*) h);
		t = 0;
		k = 0;
		for (n = 0; n < 8; n++) {
			e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
			if (e != 0) {
				t += gm_GetScaledEntitySkill(e, 2);
				u = e;
				cm_SendCancelCharacterActions(((int*) (action + 0x8c))[n]);
				ch_StartMovement(
					((int*) (action + 0x8c))[n],
					((BUILDING_RECORD*) h)->entity_id.s32,
					*(int*) (q + 2),
					0,
					0,
					"GebSpionage"
				);
				((void (*)(char*, char*, unsigned int, char*)) he_AssignActionSlot)(h, 0, *(unsigned short*) e, 0);
				k++;
			}
		}
		if (k == 0) {
			he_FreeAction(action);
			return;
		}
		t = t / k;
		t = ((42.0f > t) ? 42.0f : t);
		h2 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (h2 == 0) {
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		}
		h2 = (BUILDING_RECORD*) (gm_EntitySlotTable + ((char*) h2 - gm_EntitySlotTable));
		r = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[h2->slot_index.u16];
		q = (char*) gm_QueryEntities(h2->object_list_head.s32, 2, 6, 0, 0x2a);
		i = gm_CalcPersonWealth(r->entity_index.u16);
		if (i >= 1600000) {
			i = 1600000;
		}
		m.f12 = (i * 0.1);
		v = 0;
		if (q != 0) {
			e = (char*) gm_QueryEntities(*(int*) (q + 0x14), 1, 5);
			while (e != 0) {
				amount = gm_GetMsgField(q, e);
				amount = gm_GetSeasonPrice(*(unsigned short*) e, gm_ActiveTownIndex) * amount;
				v = (amount + v);
				e = gm_NextEntityQueryMatch();
			}
		}
		amount = (float) k * t * 0.25f;
		k = (amount / gm_GetBuildingProtLevel((unsigned char*) h2));
		k = k + (gm_RandomMod(4) & 0xffff) - 2;
		if (k > 100) {
			k = 100;
		}
		else if (k < 2) {
			k = 2;
		}
		*(int*) &m.stamp = *(int*) &gm_GameTime;
		m.stamp.b = gm_GameTime.b;
		m.stamp.c = gm_GameTimeSliceDword;
		m.stamp.d = gm_GameTimeTailWord;
		m.f0e = h2->entity_id.s32;
		m.f16 = v;
		m.f1a = gm_GetBuildingTechEffect((unsigned char*) h2, 7, 1);
		m.f1b = k;
		cm_RequestAllocWarEvent(h, (char*) &m);
		if (ent->entity_state.c == 6 || ent->entity_state.c == 7) {
			e = gm_FindBuildingOwner(h);
			if (u != 0) {
				if (e == 0 || (e[0x1b4] & 1) == 0) {
					io_FormatTextBuffer(buf, 0x19f8, *(unsigned short*) u, r->entity_index.u16, h2);
					i = gm_FindBuildingPrimarySlot((unsigned char*) h);
					he_MessageBoxQuickjump(
						ent->entity_id.s32,
						ent->entity_id.s32,
						buf,
						1,
						0x5f0,
						((HE_ACTION_RECORD*) action)->f_b0,
						*(int*) ((char*) i + 2),
						0,
						"_NACHRICHTEN_HS_78"
					);
				}
			}
		}
		he_FreeAction(action);
		return;

	case -2:
	case -1:
		h = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (h != 0) {
			q = (char*) gm_SetupEntityQuery((unsigned char*) h);
		}
		for (n = 0; n < 8; n++) {
			e = gm_LookupEntityRecordById(((int*) (action + 0x8c))[n]);
			if (e != 0) {
				cm_SendCancelCharacterActions(((int*) (action + 0x8c))[n]);
				if (h != 0) {
					ch_StartMovement(
						((int*) (action + 0x8c))[n],
						((BUILDING_RECORD*) h)->entity_id.s32,
						*(int*) (q + 2),
						0,
						0,
						"GebSpionage"
					);
				}
				((void (*)(char*, char*, unsigned int, char*)) he_AssignActionSlot)(0, 0, *(unsigned short*) e, 0);
			}
		}
		he_FreeAction(action);
		return;
	}
}
