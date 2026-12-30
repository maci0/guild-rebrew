/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/client_types.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_message_88.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/he_message_89.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/gv_slot_entry.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

typedef struct Ent {
	unsigned short id;
	unsigned char kind;
	char pad3[5];
	unsigned char age;
	char pad9[0x16c - 9];
	int owner;
	char pad170[0x180 - 0x170];
	unsigned char task;
	char pad181[0x21c - 0x181];
} Ent;

typedef struct Blk24 {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Blk24;

typedef struct F8 {
	int mask;
	int b;
} F8;

typedef struct ENTITY_FAVOR_FILTER {
	int filterLo;
	int filterHi;
} ENTITY_FAVOR_FILTER;

typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;

/* SIZE 0x21c */
unsigned short gm_RandomMod(int n);
int gm_ff_Objekt(int, int, int, int, int);
int he_ff_Handlung(int, int, int, int, int);
int amt_SelectPlayerCsh(char* e, int a, int* p, float lo, float hi, unsigned short* out);
int amt_SelectBuilding(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

void cm_SendCopyEntityData(char* msg);
/* SIZE 0x8 */
extern char* ai_FeudTargetEntity;
void gv_eval_SlotFrei();
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
GV_SLOT_ENTRY* gv_FindSlotEntryFiltered(char* filter_arg, char* entity, int cursor, int filter, int type);
int gm_GetSeasonTreasury(int a, char b);
void gv_RequestRentGrave(int actor_id, int x, int slotType, int duration, int price);
void gv_SendMoveSlotEntry(int actor_id, int dstWorktype, int x, int srcWorktype, int srcSlotIndex, int cost);

/* ADDRESS: GOLDTL 0x0048f450 */
/* ADDRESS: GOLDDETL 0x0047e320 */
/* ADDRESS: GOLDDE 0x0048feb0 */
Ent* ai_PickIdleGraveyardWorker(int owner)
{
	unsigned short list[8];
	int n;
	int i;

	n = 0;
	for (i = 0; i < 768; i++) {
		if (n >= 8) {
			break;
		}
		if (((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id != 0xffff &&
			((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].kind == 0x14 &&
			((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].owner == owner &&
			((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].age > 0 &&
			((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].task != 0x88 &&
			((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].task != 0x90 &&
			((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].task != 0x89 &&
			((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].task != 0x8a) {
			list[n++] = i;
		}
	}
	if (n < 2) {
		return 0;
	}
	return &((Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[gm_RandomMod(n)]];
}

/* ADDRESS: GOLD 0x0048ff40 */
/* ADDRESS: GOLDTL 0x0048f4f0 */
/* ADDRESS: GOLDDETL 0x0047e3c0 */
/* ADDRESS: GOLDDE 0x0048ff50 */
int ai_FindGraveyardTargets(char* e, BUILDING_RECORD* q, Blk24* b1, Blk24* b2)
{
	char* p;
	int* h;
	int t;
	int v;
	unsigned short idx;

	t = 0;
	b1->d = 0;
	b1->c = q->entity_id.s32;
	if (((ENTITY_SLOT*) e)->action_points.s32 < 4) {
		return 0;
	}
	if (gm_ff_Objekt(q->object_list_head.s32, 2, 0, 0x1fc, 6) == 0) {
		return 0;
	}
	h = (int*) ai_PickIdleGraveyardWorker((int) q);
	if (h == 0) {
		return 0;
	}
	if (he_ff_Handlung(2, 0, 0x88, 3, q->entity_id.s32) != 0) {
		return 0;
	}
	t = 0xf00500;
	if (amt_SelectPlayerCsh(e, 1, &t, 0, gm_RandomMod(0x20) + 32.0f, &idx) == 0) {
		return 0;
	}
	p = ((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]);
	v = *(int*) &((ENTITY_RECORD_VIEW*) p)->current_building;
	if (v != 0) {
		b2->b = *(int*) (v + 1);
	}
	else {
		v = *(int*) &((ENTITY_RECORD_VIEW*) p)->home_building;
		if (v != 0) {
			b2->b = *(int*) (v + 1);
		}
		else {
			F8 f;
			int found;
			found = -1;
			f.mask = 0x7b4c4a0;
			f.b = 0;
			((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
				 amt_SelectBuilding)(e, 0, f, 0, 100.0f, &found);
			if (found == -1) {
				return 0;
			}
			b2->b = found;
		}
	}
	b2->c = *&((ENTITY_RECORD_VIEW*) p)->entity_id;
	b2->a = h[1];
	b2->d = 4;
	return 1;
}

/* ADDRESS: GOLD 0x004900b0 */
/* ADDRESS: GOLDTL 0x0048f660 */
/* ADDRESS: GOLDDETL 0x0047e530 */
/* ADDRESS: GOLDDE 0x004900c0 */
int ai_SendHeimsuchung(char* actor, char* home, int unused, char* req)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x88;
	msg[0x36] = 2;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = ((BUILDING_RECORD*) home)->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	((HE_MESSAGE_88*) msg)->victim_entity_id = *(int*) (req + 0xc);
	((HE_MESSAGE_88*) msg)->actor_entity_id = *(int*) (req + 4);
	((HE_MESSAGE_88*) msg)->health_cost = *(int*) (req + 0x10);
	((HE_MESSAGE_88*) msg)->destination_building_id = *(int*) (req + 8);
	((HE_MESSAGE_HEADER*) msg)->actor_entity_id = *(int*) (req + 4);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}

/* ADDRESS: GOLDTL 0x0048f710 */
/* ADDRESS: GOLDDETL 0x0047e5e0 */
/* ADDRESS: GOLDDE 0x00490170 */
int ai_PlanGraveyardAction0x90(char* actor, BUILDING_RECORD* building, char* req, char* out)
{
	int w;
	int h;
	int target_entity_id;
	ENTITY_FAVOR_FILTER f;

	w = gm_RandomMod(3);
	h = gm_RandomMod(3);
	*(int*) (req + 0x10) = 1;
	*(int*) (req + 0xc) = building->entity_id.s32;
	if (((h + 2) * (w + 2)) > ((ENTITY_SLOT*) actor)->action_points.u32) {
		return 0;
	}
	if (!gm_ff_Objekt(building->object_list_head.s32, 2, 0, 0x211, 6)) {
		return 0;
	}
	if (he_ff_Handlung(2, 0, 0x90, 3, building->entity_id.s32)) {
		return 0;
	}
	target_entity_id = -1;
	f.filterLo = 0xa07c43b4;
	f.filterHi = 1;
	if (ai_FeudTargetEntity == 0 || (((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER f, int c, float r, int* out))
										  amt_SelectBuilding)(ai_FeudTargetEntity, 4, f, 0, 100.0f, &target_entity_id),
									 target_entity_id == -1)) {
		if (!((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER f, int c, float r, int* out))
				  amt_SelectBuilding)(actor, 6, f, 0, (float) gm_RandomMod(0x20) + 19.0f, &target_entity_id)) {
			return 0;
		}
	}
	*(int*) (out + 8) = h;
	*(int*) (out + 4) = w;
	*(int*) (out + 0xc) = target_entity_id;
	return 1;
}

/* ADDRESS: GOLD 0x004902a0 */
/* ADDRESS: GOLDTL 0x0048f850 */
/* ADDRESS: GOLDDETL 0x0047e720 */
/* ADDRESS: GOLDDE 0x004902b0 */
int ai_SendNecromancerFog(char* actor, char* home, int req, char* plan)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x90;
	msg[0x36] = 2;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = ((BUILDING_RECORD*) home)->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	*(int*) (msg + 0x5c) = *(int*) (plan + 4);
	*(int*) (msg + 0x60) = *(int*) (plan + 8);
	*(int*) (msg + 0x58) = *(int*) (plan + 0xc);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}

/* ADDRESS: GOLD 0x00490340 */
/* ADDRESS: GOLDTL 0x0048f8f0 */
/* ADDRESS: GOLDDETL 0x0047e7c0 */
/* ADDRESS: GOLDDE 0x00490350 */
int ai_PlanHauchDesVerfalls(char* e, BUILDING_RECORD* q, Blk24* b1, Blk24* b2)
{
	ENTITY_SLOT* p;
	int* h;
	int t;
	int v;
	unsigned short idx;

	t = 0;
	b1->d = 2;
	b1->c = q->entity_id.s32;
	if (gm_ff_Objekt(q->object_list_head.s32, 2, 0, 0x204, 6) == 0) {
		return 0;
	}
	h = (int*) ai_PickIdleGraveyardWorker((int) q);
	if (h == 0) {
		return 0;
	}
	if (he_ff_Handlung(2, 0, 0x89, 3, q->entity_id.s32) != 0) {
		return 0;
	}
	t = 0xf00500;
	if (amt_SelectPlayerCsh(e, 1, &t, 0, gm_RandomMod(0x20) + 32.0f, &idx) == 0) {
		return 0;
	}
	p = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]);
	b2->c = p->entity_id.s32;
	b2->a = h[1];
	b2->d = 4;
	v = p->current_building.s32;
	if (v != 0) {
		b2->b = ((BUILDING_RECORD*) v)->entity_id.s32;
		return 1;
	}
	v = p->home_building.s32;
	if (v != 0) {
		b2->b = ((BUILDING_RECORD*) v)->entity_id.s32;
		return 1;
	}
	{
		F8 f;
		int out;

		f.mask = 0x7b4c4a0;
		f.b = 0;
		out = -1;
		((int (*)(char* p, int kind, F8 f, int c, float r, int* out)) amt_SelectBuilding)(
			((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
			0,
			f,
			0,
			100.0f,
			&out
		);
		if (out == -1) {
			return 0;
		}
		b2->b = out;
	}
	return 1;
}

/* ADDRESS: GOLD 0x004904b0 */
/* ADDRESS: GOLDTL 0x0048fa60 */
/* ADDRESS: GOLDDETL 0x0047e930 */
/* ADDRESS: GOLDDE 0x004904c0 */
int ai_SendHauchDesVerfalls(char* actor, char* home, int req, char* out)
{
	char msg[0xf8];

	(void) req;
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x89;
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = ((BUILDING_RECORD*) home)->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	((HE_MESSAGE_89*) msg)->victim_entity_id = *(int*) (out + 0xc);
	((HE_MESSAGE_89*) msg)->actor_entity_id = *(int*) (out + 4);
	((HE_MESSAGE_89*) msg)->health_cost = *(int*) (out + 0x10);
	((HE_MESSAGE_89*) msg)->destination_building_id = *(int*) (out + 8);
	((HE_MESSAGE_HEADER*) msg)->actor_entity_id = *(int*) (out + 4);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}

/* ADDRESS: GOLD 0x00490560 */
/* ADDRESS: GOLDTL 0x0048fb10 */
/* ADDRESS: GOLDDETL 0x0047e9e0 */
/* ADDRESS: GOLDDE 0x00490570 */
int ai_PlanDeathPact(int unused, char* actor, char* req, char* out)
{
	char* worker;

	*(int*) (req + 0x10) = 3;
	*(int*) (req + 0xc) = ((BUILDING_RECORD*) actor)->entity_id.s32;
	if (!gm_ff_Objekt(((BUILDING_RECORD*) actor)->object_list_head.s32, 2, 0, 0x1fb, 6)) {
		return 0;
	}
	worker = (char*) ai_PickIdleGraveyardWorker((int) actor);
	if (!worker) {
		return 0;
	}
	if (he_ff_Handlung(2, 0, 0x8a, 3, ((BUILDING_RECORD*) actor)->entity_id.s32)) {
		return 0;
	}
	*(int*) (out + 4) = *(int*) (worker + 4);
	return !gm_RandomMod(3);
}

/* ADDRESS: GOLD 0x004905f0 */
/* ADDRESS: GOLDTL 0x0048fba0 */
/* ADDRESS: GOLDDETL 0x0047ea70 */
/* ADDRESS: GOLDDE 0x00490600 */
int ai_RunDeathPact(char* actor, char* home, int req, char* out)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x8a;
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = ((BUILDING_RECORD*) home)->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	*(int*) (msg + 0x58) = *(int*) (out + 4);
	((HE_MESSAGE_HEADER*) msg)->actor_entity_id = *(int*) (out + 4);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}

/* ADDRESS: GOLD 0x00490680 */
/* ADDRESS: GOLDDETL 0x0047eb00 */
/* ADDRESS: GOLDDE 0x00490690 */
int ai_StartGraveyardOwner(int action, char* e, int busy, Blk24* o1, Blk24* o2)
{
	char* target;
	int res[4];
	int targetId;
	Blk24 b1[4];
	Blk24 b2[4];
	int k;
	int n;
	F8 f;

	res[0] = 0;
	res[1] = 0;
	res[2] = 0;
	res[3] = 0;
	f.mask = 0x20000000;
	f.b = 0;
	if (busy != 0) {
		return 0;
	}
	if (action != 0x3d && action != 0) {
		return 0;
	}
	if (e[2] == 3) {
		return 0;
	}
	if (gm_CheckStatLevel(((ENTITY_SLOT*) e)->entity_index.u16, 0xd) == 0) {
		return 0;
	}
	if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 amt_SelectBuilding)(e, 4, f, 0, 100.0f, &targetId) == 0) {
		return 0;
	}
	gm_FindById((void**) (&target), 0, 0, targetId);
	if (target == 0) {
		return 0;
	}
	res[0] = ai_FindGraveyardTargets(e, (BUILDING_RECORD*) target, &b1[0], &b2[0]);
	res[1] = ai_PlanGraveyardAction0x90(e, (BUILDING_RECORD*) target, (char*) &b1[1], (char*) &b2[1]);
	res[2] = ai_PlanHauchDesVerfalls(e, (BUILDING_RECORD*) target, &b1[2], &b2[2]);
	res[3] = ai_PlanDeathPact((int) e, target, (char*) &b1[3], (char*) &b2[3]);
	k = gm_RandomMod(4);
	for (n = 4; n != 0;) {
		if (res[k] != 0) {
			*o1 = b1[k];
			*o2 = b2[k];
			return 0x3d;
		}
		n--;
		k = (k + 1) % 4;
	}
	return 0;
}

/* SIZE 0x18 */
/* ADDRESS: GOLD 0x00490820 */
/* ADDRESS: GOLDTL 0x0048fdd0 */
/* ADDRESS: GOLDDETL 0x0047eca0 */
/* ADDRESS: GOLDDE 0x00490830 */
int ai_RunGraveyardOwner(char* e, Msg* m, Msg* out)
{
	{
		char* home;

		gm_FindById((void**) (&home), 0, 0, m->c);
		if (home != 0) {
			switch (m->d) {
			case 0:
				return ai_SendHeimsuchung(e, home, (int) m, (char*) out);
			case 1:
				return ai_SendNecromancerFog(e, home, (int) m, (char*) out);
			case 2:
				return ai_SendHauchDesVerfalls(e, home, (int) m, (char*) out);
			case 3:
				return ai_RunDeathPact(e, home, (int) m, (char*) out);
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0048fe70 */
/* ADDRESS: GOLDDETL 0x0047ed40 */
/* ADDRESS: GOLDDE 0x004908d0 */
/* ADDRESS: GOLD 0x004908c0 */
int ai_StartHandleGrave(int unused0, char* actorEntity, int busy, int* out1, int* out2, int* out3)
{
	int cand[8];
	char* rec;
	int* graveSlot;
	GV_SLOT_ENTRY* targetSlot;
	int n;
	int i;
	int grade;
	int out;
	int treasury;
	graveSlot = 0;
	if (busy != 0) {
		return 0;
	}
	if (unused0 != 0) {
		return 0;
	}
	if (*(unsigned short*) (actorEntity + 0x50) == 0x7fff) {
		return 0;
	}
	if ((*(int*) ((int) &gm_ClockTimestampNow + 0x4) & 0xffff) % 6 != (unsigned) (*(int*) (actorEntity + 4)) % 6) {
		return 0;
	}
	if (*(int*) &gm_ClockTimestampNow % 3 != (unsigned) (*(int*) (actorEntity + 4)) % 3) {
		return 0;
	}
	if (actorEntity[2] != 5) {
		rec = (char*) gm_LookupEntityRecordById(*(int*) (actorEntity + 0x5c));
		if (rec != 0) {
			if (rec[2] == 5) {
				return 0;
			}
			if (rec[9] == 0 && ai_IsSimulated(rec) != 0) {
				return 0;
			}
		}
	}
	rec = (char*) spiel_BuildingStateData.lpGebaeudeINST;
	for (i = 0; i < 8; i++) {
		cand[i] = 0;
	}
	n = 0;
	busy = 0;
	do {
		if (*rec != 0 && (rec[0x5a] & 1) == 0 &&
			((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(unsigned char) *rec].category == 0x1d) {
			if (n < 8) {
				cand[n] = (int) rec;
				n++;
			}
			graveSlot = (int*) gv_FindSlotEntryFiltered(actorEntity, rec, 0, (int) gv_MatchEntityGraveyardSlot, 0xff);
			if (graveSlot != 0) {
				break;
			}
		}
		rec += 0xa9;
		busy++;
	} while (busy < 0x100);

	if (graveSlot != 0) {
		if (*graveSlot == 3) {
			return 0;
		}
		grade = 3;
		if (*graveSlot >= 3) {
			return 0;
		}
		do {
			targetSlot = gv_FindSlotEntryFiltered(0, rec, 0, (int) gv_eval_SlotFrei, grade);
			if (targetSlot != 0) {
				break;
			}
			grade--;
		} while (grade > *graveSlot);
		if (targetSlot != 0) {
			out = gv_CalcGraveUpgradePrice((int) actorEntity, *graveSlot, targetSlot->slot_type, &busy);
			treasury = gm_GetSeasonTreasury((int) actorEntity, gm_ActiveTownIndex);
			if ((int) (treasury * 0.22f) <= out) {
				return 0;
			}
			out1[4] = 5;
			*(int*) ((char*) out1 + 0xc) = *(int*) (rec + 1);
			out1[1] = targetSlot->slot_type;
			out1[2] = out;
			out2[1] = *graveSlot;
			out2[4] = gm_GetEntitySlotIndex(*(int*) (rec + 0x65), graveSlot);
			return 0x3e;
		}
	}
	else if (n != 0 && 0x23 <= (gm_RandomMod(8) & 0xffff) + *(unsigned short*) (actorEntity + 0xa)) {
		graveSlot = (int*) cand[gm_RandomMod(n) & 0xffff];
		targetSlot = gv_FindSlotEntryFiltered(0, (char*) graveSlot, 0, (int) gv_eval_SlotFrei, 0xff);
		if (targetSlot != 0) {
			int price, dummy;
			price = gv_CalcGravePrice((int) actorEntity, 0xff, targetSlot->slot_type, 1, &dummy);
			treasury = gm_GetSeasonTreasury((int) actorEntity, gm_ActiveTownIndex);
			if ((int) (treasury * 0.22f) < price) {
				return 0;
			}
			out1[4] = 4;
			*(int*) ((char*) out1 + 0xc) = *(int*) ((char*) graveSlot + 1);
			out1[1] = targetSlot->slot_type;
			out1[2] = price;
			return 0x3e;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x00490b80 */
/* ADDRESS: GOLDTL 0x00490130 */
/* ADDRESS: GOLDDETL 0x0047f000 */
/* ADDRESS: GOLDDE 0x00490b90 */
int ai_RunHandleGrave(int actor_id, char* action_request, char* related_request)
{
	int target_entity;

	gm_FindById((void**) (&target_entity), 0, 0, *(int*) (action_request + 0xc));
	if (!target_entity) {
		return 0;
	}
	if (*(int*) (action_request + 0x10) == 4) {
		gv_RequestRentGrave(actor_id, target_entity, *(int*) (action_request + 4), 10, *(int*) (action_request + 8));
		return 0x3e;
	}
	if (*(int*) (action_request + 0x10) == 5) {
		gv_SendMoveSlotEntry(
			actor_id,
			*(int*) (action_request + 4),
			target_entity,
			*(int*) (related_request + 4),
			*(int*) (related_request + 0x10),
			*(int*) (action_request + 8)
		);
		return 0x3e;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004901b0 */
int ai_StartUseSeance(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x004901c0 */
int ai_RunUseSeance(void)
{
	return 0;
}

/* ADDRESS: GOLD 0x00490c00 */
/* ADDRESS: GOLDTL 0x004901d0 */
/* ADDRESS: GOLDDETL 0x0047f080 */
/* ADDRESS: GOLDDE 0x00490c10 */
int ai_RegisterGraveyardMethods(char* read_profile)
{
	AM_METHOD method;

	{
		char* method_bytes;
		int method_size;

		method_size = sizeof(method);
		method_bytes = (char*) &method;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* destination = (char*) (method_bytes);
			int remaining = (int) (method_size);

			while (remaining-- > 0) {
				*destination++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, method_bytes           ; edi = destination
			mov ebx, method_size         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	method.type = 0x3d;
	strcpy(method.name, "Graveyard Owner");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartGraveyardOwner;
	method.run = ai_RunGraveyardOwner;
	method.flags = 0x1c3;
	if (am_RegisterMethod(&method, read_profile) == 0) {
		return 0;
	}
	{
		char* method_bytes;
		int method_size;

		method_size = sizeof(method);
		method_bytes = (char*) &method;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* destination = (char*) (method_bytes);
			int remaining = (int) (method_size);

			while (remaining-- > 0) {
				*destination++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, method_bytes           ; edi = destination
			mov ebx, method_size         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	method.type = 0x3e;
	strcpy(method.name, "Handle Grave");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartHandleGrave;
	method.run = ai_RunHandleGrave;
	method.flags = 1;
	if (am_RegisterMethod(&method, read_profile) == 0) {
		return 0;
	}
	{
		char* method_bytes;
		int method_size;

		method_size = sizeof(method);
		method_bytes = (char*) &method;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* destination = (char*) (method_bytes);
			int remaining = (int) (method_size);

			while (remaining-- > 0) {
				*destination++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, method_bytes           ; edi = destination
			mov ebx, method_size         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L3         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L3:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	method.type = 0x3f;
	strcpy(method.name, "Use Seance");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartUseSeance;
	method.run = ai_RunUseSeance;
	method.flags = 1;
	return am_RegisterMethod(&method, read_profile) != 0;
}
