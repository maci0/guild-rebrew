/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/client_types.h"
/* clang-format on */

/* SIZE 0x18 */
typedef struct {
	unsigned char c0;
	char pad1[3];
	int id;
	char pad8[0x10];
} rec18;

struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	GM_CLOCK_TIMESTAMP when;
	unsigned char code;
	char pad37[0x21];
	int who;
	int other;
	char pad60[0x98];
};

/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x78];
	unsigned char mood[5];
	char pad85[0xdf];
	unsigned char trade;
	char pad165[7];
	char* site;
	char pad170[0xac];
};

typedef struct house_he_SendZigeunerMsg9e house_he_SendZigeunerMsg9e;

/* SIZE 0x21c */
struct house_he_SendZigeunerMsg9e {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x214];
};

typedef struct msg_he_SendZigeunerMsg9f msg_he_SendZigeunerMsg9f;

/* SIZE 0xf8 */
struct msg_he_SendZigeunerMsg9f {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	GM_CLOCK_TIMESTAMP pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

typedef struct Node_he_UpdateEvent09e {
	char pad0[0x52];
	char f52[0x1e];
	int f70;
	char pad74[0x38];
	int fac;
	int fb0;
} Node_he_UpdateEvent09e;

typedef unsigned char u8;

typedef unsigned short u16;

typedef struct {
	int id;
	int availability_value;
	int object_entity_id;
	char* item;
} HE_YIELD_SLOT;

typedef struct {
	int total;
	int blocked;
	int free;
} HE_YIELD_COUNTS;

struct offer {
	int good;
	int b;
	int c;
	char* seller;
};

/* SIZE 0xc */
struct level {
	int value;
	int b;
	int c;
};

int he_Register(int, void*, void*);
void he_UpdateEvent09e(Node_he_UpdateEvent09e* o);
void he_UpdateEvent0a3(char* a);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void he_FreeHandlungsEinheit(char*);
void gm_AddTime(GM_CLOCK_TIMESTAMP*, int, int, int);
unsigned short gm_RandomMod(int);
int gm_ApplyRandomDisease(char* entity, unsigned int* selectionOut, float* valueOut);
void io_sprintf(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
int amt_GetAmtProtByAmtType(int, rec18*);
void amt_ChangeGunstInKammer(ENTITY_RECORD*, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_SendCopyEntityData(struct msg*);
void gm_ModifyHealth(int, int);
HE_ACTION_RECORD* he_ff_Handlung(int, int, int, int, int);
extern int gm_AllEntitiesControllable;
int gm_GetBuildingBonusTier(int);
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
BUILDING_RECORD* gm_SearchTable67(int);
OBJECT_INSTANCE* gm_ff_Objekt(int, int, int, int);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, char*, char*);
int init_GetObjectUniverse(int);
void d3_SelectUniverse(int, int);
EVT_SCRIPT_RECORD* evt_OpenScript(char*);
void evt_RunScriptWithCommandline(void*, int, int);
void gm_GenerateShuffledIndices(int, int*);
void amt_GetPlayerInventoryInfo(char* entity, int slotCount, HE_YIELD_SLOT* slots, HE_YIELD_COUNTS* counts);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
float gm_GetSeasonPrice(int id, unsigned char a);
int gm_IsEntityAtBuilding(char*, char*);
unsigned short* gm_SetupEntityQuery(unsigned char*);
int ch_StartMovement(int, int, int, char*, int, char*);
int gm_StartFilteredEntitySearch(int, int, int);
int gm_GetBuildingTechEffect(int, int, int);
float gm_RandomFloat01(void);
void he_DispatchZigeunerEvent(void* actor, void* target, int kind);
void he_ApplyZigeunerFavorPenalty(ENTITY_RECORD* a, ENTITY_RECORD* b);
void he_ApplyZigeunerBetrothal(struct house* a, struct house* b);
void he_SendZigeunerMsg9e(struct house_he_SendZigeunerMsg9e* a, struct house_he_SendZigeunerMsg9e* b);
void he_InitEvent09e(char* o);
void he_InitEvent0a3(char* o);
void he_InitEvent0a4(char* o);
void he_UpdateEvent0a4(char* o);
void he_RewardRandomItemOrGold0a4(ENTITY_SLOT* h);
void he_GrantSmallSkillOrFavor0a4(ENTITY_SLOT* entry);
void he_GrantScaledGold0a4(ENTITY_SLOT* e);

/* ADDRESS: GOLDDETL 0x005619f0 */
/* ADDRESS: GOLDDE 0x005733c0 */
int he_RegisterZigeunerHandlers(void)
{
	if (he_Register(0x9d, (void*) he_StartAction0x9d, (void*) he_RunAction0x9d) != 0 ||
		he_Register(0x9e, (void*) he_InitEvent09e, (void*) he_UpdateEvent09e) != 0 ||
		he_Register(0x9f, (void*) he_ScheduleZigeunerActionExpiry, (void*) he_RunAction0x9f) != 0 ||
		he_Register(0xa0, (void*) he_InitEvent0a0, (void*) he_UpdateEvent0a0) != 0 ||
		he_Register(0xa1, (void*) he_InitEvent0a1, (void*) he_UpdateEvent0a1) != 0 ||
		he_Register(0xa3, (void*) he_InitEvent0a3, (void*) he_UpdateEvent0a3) != 0 ||
		he_Register(0xa4, (void*) he_InitEvent0a4, (void*) he_UpdateEvent0a4) != 0) {
		return 1;
	}
	he_RegisterActionMeta(0xa1, 0, 0, 0x50f, -1);
	return 0;
}

/* ADDRESS: GOLDDETL 0x00561ae0 */
/* ADDRESS: GOLDDE 0x005734b0 */
void he_StartAction0x9d(char* o)
{
	ENTITY_SLOT* x;
	int id;

	((HE_ACTION_RECORD*) o)->action_state = 0;
	if (o[0x78] & 4) {
		return;
	}
	*(GM_CLOCK_TIMESTAMP*) (o + 0x44) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	x = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_b0);
	if (x == 0) {
		((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(-1, o);
		return;
	}
	if (x->current_building.p != 0) {
		id = *(int*) (x->current_building.p + 1);
	}
	else {
		id = -1;
	}
	gm_TryRecordCrime(0x1c, 1, ((HE_ACTION_RECORD*) o)->owner, x->entity_id.s32, id);
	((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(0, o);
}

/* ADDRESS: GOLDDETL 0x00561bb0 */
/* ADDRESS: GOLDDE 0x00573580 */
void he_RunAction0x9d(char* u)
{
	char* h2;
	ENTITY_RECORD* h;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (u[0x78] & 4) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->pending_command_id != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->pending_command_id) == 0) {
			return;
		}
		((HE_ACTION_RECORD*) u)->pending_command_id = -1;
		*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
		h2 = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
		if (h2 == 0 || (&((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house])
							   ->entity_index == 0xffff) {
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			return;
		}
		h = ((ENTITY_RECORD*) &(
			(ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable
		)[((HE_ACTION_RECORD*) u)->house]);
		switch (((HE_ACTION_RECORD*) u)->action_state) {
		case 0:
			he_DispatchZigeunerEvent(h, h2, ((HE_ACTION_RECORD*) u)->f_ac.s32);
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (u + 0x52), 0x18, 0, 0);
			((HE_ACTION_RECORD*) u)->due_hour.s16 = 6;
			((HE_ACTION_RECORD*) u)->due_minute = gm_RandomMod(4) * 15 + 5;
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(1, u);
			break;
		case 1:
			he_ChargeOrCurseZigeuner((char*) h, ((HE_ACTION_RECORD*) u)->f_ac.s32);
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			break;
		}
	}
	else {
		he_FreeHandlungsEinheit(u);
	}
}

/* ADDRESS: GOLDDETL 0x00561d00 */
/* ADDRESS: GOLDDE 0x005736d0 */
void he_DispatchZigeunerEvent(void* actor, void* target, int kind)
{
	if (kind == 0) {
		he_ShowZigeunerMessage((char*) actor, (char*) target);
	}
	else if (kind == 1) {
		he_ApplyZigeunerFavorPenalty((ENTITY_RECORD*) actor, (ENTITY_RECORD*) target);
	}
	else if (kind == 2) {
		he_ApplyZigeunerBetrothal((struct house*) actor, (struct house*) target);
	}
	else if (kind == 3) {
		he_SwapZigeunerMoods((struct house*) actor, (struct house*) target);
	}
	else if (kind == 4) {
		he_SendZigeunerMsg9e((struct house_he_SendZigeunerMsg9e*) actor, (struct house_he_SendZigeunerMsg9e*) target);
	}
	else {
		he_SendZigeunerMsg9f((char*) actor, (char*) target);
	}
}

/* ADDRESS: GOLDDETL 0x00561d90 */
/* ADDRESS: GOLDDE 0x00573760 */
void he_ShowZigeunerMessage(char* a, char* b)
{
	int selection;
	int value;
	char tag[100];
	char buf1[0x400];
	char buf2[0x400];
	int id;

	if (gm_ApplyRandomDisease(b, (unsigned int*) &selection, (float*) &value) != 0) {
		if (b == a) {
			id = 0x41dd;
			memcpy(tag, "_NACHRICHTEN_ZIGEUNER_02", 25);
		}
		else {
			id = 0x41dc;
			memcpy(tag, "_NACHRICHTEN_ZIGEUNER_01", 25);
		}
		io_sprintf(buf1, 0x41de, selection + 0x1632);
		io_sprintf(buf2, id, buf1);
		he_PostEntityMessage(((ENTITY_SLOT*) b)->entity_id.s32, -1, buf2, 1, 0x5fb, tag);
	}
}

/* ADDRESS: GOLDDETL 0x00561e50 */
/* ADDRESS: GOLDDE 0x00573820 */
void he_ApplyZigeunerFavorPenalty(ENTITY_RECORD* a, ENTITY_RECORD* b)
{
	rec18 r;
	char text1[0x400];
	char text2[0x400];
	int i;
	int d;
	int p;
	int id;

	if (amt_GetAmtProtByAmtType(b->role_flags[1], &r) != 0 && (p = r.id) != 0) {
		amt_ChangeGunstInKammer(b, p, -20 - gm_RandomMod(0x10));
	}
	else if (b->entity_state != 6 && b->entity_state != 7 && b->entity_state != 5) {
		amt_ChangeGunstInKammer(b, gm_RandomMod(3) + 1, gm_RandomMod(0x10) + 0x14);
	}
	else {
		d = -20 - gm_RandomMod(0x10);
		for (i = 0; i < 768; i++) {
			if (i != b->entity_index &&
				(((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_type == 6 ||
				 ((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_type == 7 ||
				 ((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_type == 5)) {
				cm_RequestCopyEntityData(
					b->entity_id,
					((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_id,
					d,
					1
				);
			}
		}
	}
	if (b == a) {
		id = 0x41dd;
	}
	else {
		id = 0x41dc;
	}
	io_sprintf(text1, 0x41df);
	io_sprintf(text2, id, text1);
	he_PostEntityMessage(b->entity_id, -1, text2, 1, 0x5fb, 0);
}

/* ADDRESS: GOLDDETL 0x00561fa0 */
/* ADDRESS: GOLDDE 0x00573970 */
void he_ApplyZigeunerBetrothal(struct house* a, struct house* b)
{
	struct msg m;
	char name[0x64];
	char text1[0x400];
	char text2[0x400];
	struct house* h;
	int i;
	int id;

	h = 0;
	for (i = 0; i < 768; i++) {
		if (((struct house*) spiel_ActorSlots.gm_EntitySlotTable)[i].type == 0 &&
			((struct house*) spiel_ActorSlots.gm_EntitySlotTable)[i].site != 0 &&
			((struct house*) spiel_ActorSlots.gm_EntitySlotTable)[i].trade == 0 &&
			*(unsigned short*) (((struct house*) spiel_ActorSlots.gm_EntitySlotTable)[i].site + 0x27) == b->id) {
			h = &((struct house*) spiel_ActorSlots.gm_EntitySlotTable)[i];
			break;
		}
	}
	if (h == 0) {
		return;
	}
	memset(&m, 0, sizeof(m));
	m.kind = 0x33;
	m.owner = b->owner;
	m.target = *(int*) (h->site + 1);
	m.when = gm_ClockTimestampNow;
	m.code = 1;
	m.who = h->owner;
	cm_SendCopyEntityData((struct msg*) &m);
	if (b == a) {
		id = 0x41dd;
		strcpy(name, "_NACHRICHTEN_ZIGEUNER_02");
	}
	else {
		id = 0x41dc;
		strcpy(name, "_NACHRICHTEN_ZIGEUNER_01");
	}
	io_sprintf(text1, 0x41e0, h->id, h->site);
	io_sprintf(text2, id, text1);
	he_PostEntityMessage(b->owner, -1, text2, 1, 0x5fb, name);
}

/* ADDRESS: GOLDDETL 0x00562110 */
/* ADDRESS: GOLDDE 0x00573ae0 */
void he_SwapZigeunerMoods(struct house* a, struct house* b)
{
	char name[0x64];
	char text1[0x400];
	char text2[0x400];
	int i;
	int hi;
	int lo;
	int hii;
	int loi;
	int id;

	lo = 0xff;
	hi = -1;
	loi = -1;
	hii = -1;
	for (i = 0; i < 5; i++) {
		if (b->mood[i] > hi) {
			hi = b->mood[i];
			hii = i;
		}
		if (b->mood[i] < lo) {
			lo = b->mood[i];
			loi = i;
		}
	}
	if (loi == hii || loi <= -1 || hii <= -1) {
		return;
	}
	cm_RequestModifyEntityLevel(b->owner, loi, hi - lo);
	cm_RequestModifyEntityLevel(b->owner, hii, lo - hi);
	if (b == a) {
		id = 0x41dd;
		strcpy(name, "_NACHRICHTEN_ZIGEUNER_02");
	}
	else {
		id = 0x41dc;
		strcpy(name, "_NACHRICHTEN_ZIGEUNER_01");
	}
	io_sprintf(text1, 0x41e1, loi + 0x16b7, hii + 0x16b7);
	io_sprintf(text2, id, text1);
	he_PostEntityMessage(b->owner, -1, text2, 1, 0x5fb, name);
}

/* ADDRESS: GOLDDETL 0x00562250 */
/* ADDRESS: GOLDDE 0x00573c20 */
void he_SendZigeunerMsg9e(struct house_he_SendZigeunerMsg9e* a, struct house_he_SendZigeunerMsg9e* b)
{
	struct msg m;
	char name[0x64];
	char text1[0x400];
	char text2[0x400];
	int id;

	memset(&m, 0, sizeof(m));
	m.kind = 0x9e;
	m.owner = b->owner;
	m.target = -1;
	m.when = gm_ClockTimestampNow;
	m.code = 1;
	m.who = a == b ? -1 : a->owner;
	m.other = b->owner;
	cm_SendCopyEntityData((struct msg*) &m);
	if (b == a) {
		id = 0x41dd;
		strcpy(name, "_NACHRICHTEN_ZIGEUNER_02");
	}
	else {
		id = 0x41dc;
		strcpy(name, "_NACHRICHTEN_ZIGEUNER_01");
	}
	io_sprintf(text1, 0x41e2);
	io_sprintf(text2, id, text1);
	he_PostEntityMessage(b->owner, -1, text2, 1, 0x5fb, name);
}

/* ADDRESS: GOLDDETL 0x00562360 */
/* ADDRESS: GOLDDE 0x00573d30 */
void he_SendZigeunerMsg9f(char* a, char* b)
{
	struct msg_he_SendZigeunerMsg9f m;
	char tag[100];
	char buf1[0x400];
	char buf2[0x400];
	int id;

	memset(&m, 0, sizeof(m));
	m.b4 = 0x9f;
	m.f8 = ((ENTITY_SLOT*) b)->entity_id.s32;
	m.fc = -1;
	m.pos = gm_ClockTimestampNow;
	m.b36 = 1;
	cm_SendCopyEntityData((struct msg*) &m);
	if (b == a) {
		id = 0x41dd;
		memcpy(tag, "_NACHRICHTEN_ZIGEUNER_02", 25);
	}
	else {
		id = 0x41dc;
		memcpy(tag, "_NACHRICHTEN_ZIGEUNER_01", 25);
	}
	io_sprintf(buf1, 0x41e3);
	io_sprintf(buf2, id, buf1);
	he_PostEntityMessage(((ENTITY_SLOT*) b)->entity_id.s32, -1, buf2, 1, 0x5fb, tag);
}

/* ADDRESS: GOLDDETL 0x00562460 */
/* ADDRESS: GOLDDE 0x00573e30 */
void he_ChargeOrCurseZigeuner(char* o, int lvl)
{
	char buf[0x200];
	int n;

	if (lvl < 2) {
		n = gm_RandomMod(2) + 2;
	}
	else if (lvl == 2) {
		n = gm_RandomMod(2) + 3;
	}
	else if (lvl == 3) {
		n = gm_RandomMod(lvl) + lvl;
	}
	else {
		n = gm_RandomMod(4);
		if (lvl == 4) {
			n += 3;
		}
		else {
			n += 4;
		}
	}
	if (((ENTITY_SLOT*) o)->action_points.s32 >= n) {
		gm_ModifyHealth(((ENTITY_SLOT*) o)->entity_id.s32, -n);
		io_sprintf(buf, 0x41db, n);
		he_PostEntityMessage(((ENTITY_SLOT*) o)->entity_id.s32, -1, buf, 1, 0x5fa, "_NACHRICHTEN_ZIGEUNER_00");
	}
	else {
		he_DispatchZigeunerEvent(o, o, lvl);
	}
}

/* ADDRESS: GOLDDETL 0x00562550 */
/* ADDRESS: GOLDDE 0x00573f20 */
void he_InitEvent09e(char* action)
{
	((HE_ACTION_RECORD*) action)->action_state = 0;
	*(GM_CLOCK_TIMESTAMP*) (action + 0x44) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (action + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (action + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) action)->due_hour.s16 = 6;
	((HE_ACTION_RECORD*) action)->due_minute = gm_RandomMod(0x10) + 5;
}

/* ADDRESS: GOLDTL 0x0057c7b0 */
/* ADDRESS: GOLD 0x00574270 */
/* ADDRESS: GOLDDETL 0x005625e0 */
/* ADDRESS: GOLDDE 0x00573fb0 */
void he_UpdateEvent09e(Node_he_UpdateEvent09e* o)
{
	int n;
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int h;
	int m;

	n = o->f70;
	if (n == -1 || n == -2) {
		goto cleanup;
	}
	o->f70 = n + 1;
	a = gm_LookupEntityRecordById(o->fb0);
	b = gm_LookupEntityRecordById(o->fac);
	if (a == 0) {
		goto cleanup;
	}
	h = a->action_points.s32;
	if (h != 0) {
		gm_ModifyHealth(a->entity_id.s32, -h);
		m = h / 2;
		if (m <= 2) {
			m = 2;
		}
		if (b != 0) {
			gm_ModifyHealth(b->entity_id.s32, m);
		}
	}
	if (o->f70 < 2) {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) o->f52, 0x18, 0, 0);
		return;
	}
cleanup:
	he_FreeHandlungsEinheit((char*) o);
}

/* ADDRESS: GOLD 0x00574320 */
/* ADDRESS: GOLDTL 0x0057c860 */
/* ADDRESS: GOLDDETL 0x00562690 */
/* ADDRESS: GOLDDE 0x00574060 */
void he_ScheduleZigeunerActionExpiry(char* o)
{
	*(int*) (o + 0x70) = -1;
	*(GM_CLOCK_TIMESTAMP*) (o + 0x44) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0x18, 0, 0);
}

/* ADDRESS: GOLDDETL 0x00562700 */
/* ADDRESS: GOLDDE 0x005740d0 */
int he_RunAction0x9f(int* event)
{
	int state;

	state = ((HE_ACTION_RECORD*) event)->action_state;
	if (state == -1 || state == -2) {
		return ((int (*)(int*)) he_FreeHandlungsEinheit)(event);
	}
	return state;
}

/* ADDRESS: GOLDDETL 0x00562720 */
/* ADDRESS: GOLDDE 0x005740f0 */
int he_HasZigeunerAction0x9f(ENTITY_SLOT* entity)
{
	return he_ff_Handlung(2, 0, 0x9f, 2, entity->entity_index.u16) != 0;
}

/* ADDRESS: GOLDDETL 0x00562750 */
/* ADDRESS: GOLDDE 0x00574120 */
void he_InitEvent0a0(char* o)
{
	if (o[0x78] & 4) {
		return;
	}
	*(GM_CLOCK_TIMESTAMP*) (o + 0x44) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	if (gm_AllEntitiesControllable != 0) {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 1, 0, 0);
	}
	else {
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) o)->due_hour.s16 = gm_RandomMod(2) + 0x13;
	}
	((HE_ACTION_RECORD*) o)->due_minute = 0;
	((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(0, o);
}

/* ADDRESS: GOLDDETL 0x00562800 */
/* ADDRESS: GOLDDE 0x005741d0 */
void he_HasActiveAction0xa0(char* entity)
{
	he_ff_Handlung(2, 0, 0xa0, 3, *(int*) (entity + 1));
}

/* ADDRESS: GOLD 0x005744b0 */
/* ADDRESS: GOLDTL 0x0057c9f0 */
/* ADDRESS: GOLDDETL 0x00562820 */
/* ADDRESS: GOLDDE 0x005741f0 */
void he_AwardEvent0a0Bonus(char* action)
{
	char buf[512];
	int handle;
	int bonus;
	float radius;
	unsigned int level;
	int kind;
	int count;
	int found;
	int total;
	ENTITY_SLOT* ent;
	char* p;

	gm_FindById((void**) &handle, 0, 0, ((HE_ACTION_RECORD*) action)->target_entity_id);
	if (handle == 0) {
		return;
	}
	ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->owner);
	if (ent == 0) {
		return;
	}
	kind = gm_GetBuildingBonusTier(handle);
	if (kind == 3) {
		int base;
		int bonusMod;
		level = ((HE_ACTION_RECORD*) action)->f_ac.s32;
		base = 0;
		bonusMod = 0;
		if (level < 4) {
			base = 0x14;
			bonusMod = -0xf;
		}
		else if (level < 7) {
			base = 0xa;
			bonusMod = -5;
		}
		bonus = bonusMod + 0x19;
		radius = (float) base + 40.0f;
		count = (gm_RandomMod(0x18) + 0xf) * 32;
	}
	else if (kind == 2) {
		int base;
		int bonusMod;
		level = ((HE_ACTION_RECORD*) action)->f_ac.s32;
		base = 0;
		bonusMod = 0;
		if (level < 4) {
			base = 0xa;
			bonusMod = -5;
		}
		radius = (float) base + 50.0f;
		bonus = bonusMod + 0xf;
		count = (gm_RandomMod(0x10) + 0xc) * 32;
	}
	else {
		radius = 70.0f;
		bonus = 0xa;
		count = (gm_RandomMod(8) + 0xa) * 32;
	}
	found = 0;
	for (p = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
		 (int) p < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65400);
		 p += 0x21c) {
		if (*(unsigned short*) p != 0xffff && p != (char*) ent && *(unsigned char*) (p + 2) < 0xa &&
			radius < gm_CalcEntityFavor(ent->entity_index.u16, *(unsigned short*) p, 1)) {
			found++;
		}
	}
	found += bonus;
	total = found * count;
	io_sprintf(buf, 0x41fa, handle, found, total);
	he_PostEntityMessage(ent->entity_id.s32, -1, buf, 1, 0x5fa, 0);
	cm_RequestTransferCurrencyNoKill(ent->entity_id.s32, -1, gm_ActiveTownIndex, total);
}

/* ADDRESS: GOLD 0x00574680 */
/* ADDRESS: GOLDTL 0x0057cbc0 */
/* ADDRESS: GOLDDETL 0x005629f0 */
/* ADDRESS: GOLDDE 0x005743c0 */
void he_UpdateEvent0a0(char* p)
{
	char buf[0x400];
	BUILDING_RECORD* s;
	OBJECT_INSTANCE* wnd;
	EVT_SCRIPT_RECORD* e;
	ENTITY_SLOT* tbl;
	int w;
	int r;
	int gfx;

	if (((HE_ACTION_RECORD*) p)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->pending_command_id) == 0) {
		return;
	}
	if (((HE_ACTION_RECORD*) p)->action_state == -1 || ((HE_ACTION_RECORD*) p)->action_state == -2) {
		he_FreeHandlungsEinheit(p);
		return;
	}
	if (((HE_ACTION_RECORD*) p)->action_state == 0) {
		wnd = 0;
		s = gm_SearchTable67(((HE_ACTION_RECORD*) p)->target_entity_id);
		if (s != 0) {
			wnd = gm_ff_Objekt(s->object_list_head.s32, 1, 0, 0x27f);
		}
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (p + 0x52), 2, 0, 0);
		if (wnd != 0) {
			w = s->slot_index.u16;
			tbl = ((ENTITY_SLOT*) &((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[w]);
			io_sprintf(buf, 0x4205, s);
			he_MessageBoxQuickjump(
				tbl->entity_id.s32,
				tbl->entity_id.s32,
				buf,
				0,
				0x5fc,
				s->entity_id.s32,
				wnd->entity_id.s32,
				"",
				""
			);
			gfx = d3_CurrentContextIndex;
			r = init_GetObjectUniverse((int) wnd);
			d3_SelectUniverse(r, 1);
			e = evt_OpenScript("locations/zirkuszelt/theaterauffuehrung.esc");
			if (e != 0) {
				e->context = wnd->entity_id.s32;
				e->f_c8c = 1;
				evt_RunScriptWithCommandline(e, 1, ((HE_ACTION_RECORD*) p)->f_ac.s32);
			}
			d3_SelectUniverse(gfx, 1);
		}
		((HE_ACTION_RECORD*) p)->due_minute = 0;
		((HE_ACTION_RECORD*) p)->action_state = 1;
		return;
	}
	if (((HE_ACTION_RECORD*) p)->action_state == 1 && (((HE_ACTION_RECORD*) p)->flags.u8 & 4) == 0) {
		he_AwardEvent0a0Bonus(p);
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(-1, p);
	}
}

/* ADDRESS: GOLDDETL 0x00562b80 */
/* ADDRESS: GOLDDE 0x00574550 */
void he_InitEvent0a1(char* u)
{
	short kinds[4];
	int pick[4];
	ENTITY_SLOT* h;
	int i;

	kinds[0] = 7;
	kinds[1] = 0x16;
	kinds[2] = 0xf;
	kinds[3] = 0xa;
	for (i = 0; i < 4; i++) {
		h = gm_LookupEntityRecordById(*(int*) (u + 0x8c + i * 4));
		if (h != 0 && h->home_building.p != 0 &&
			*(int*) (h->home_building.p + 1) == ((HE_ACTION_RECORD*) u)->target_entity_id) {
			*(GM_CLOCK_TIMESTAMP*) (u + 0x44) = gm_ClockTimestampNow;
			*(GM_CLOCK_TIMESTAMP*) (u + 0x52) = gm_ClockTimestampNow;
			gm_GenerateShuffledIndices(4, pick);
			*(short*) (u + 0xce) = 0;
			*(short*) (u + 0xc0) = kinds[pick[0]];
			*(short*) (u + 0xc2) = kinds[pick[1]];
			((HE_ACTION_RECORD*) u)->f_c4.s16 = kinds[pick[2]];
			*(short*) (u + 0xc6) = kinds[pick[3]];
			((HE_ACTION_RECORD*) u)->f_cc.s16 = 0;
			*(short*) (u + 0xca) = 0;
			((HE_ACTION_RECORD*) u)->f_c8.s16 = 0;
			((HE_ACTION_RECORD*) u)->f_ac.s32 = 0;
			((HE_ACTION_RECORD*) u)->f_b0 = 0xf0;
			((HE_ACTION_RECORD*) u)->f_b4.s32 = 0xf0;
			((HE_ACTION_RECORD*) u)->f_bc = 0;
			((HE_ACTION_RECORD*) u)->f_d0.s32 = -1;
			((HE_ACTION_RECORD*) u)->action_state = 0;
			return;
		}
	}
	he_FreeHandlungsEinheit(u);
}

/* ADDRESS: GOLDTL 0x0057ceb0 */
/* ADDRESS: GOLDDETL 0x00562ce0 */
/* ADDRESS: GOLDDE 0x005746b0 */
void he_AwardEvent0a1Yield(char* entity)
{
	char message[0x200];
	char yield_text[0x100];
	HE_YIELD_SLOT slots[4];
	HE_YIELD_COUNTS counts;
	int sale_ids[4];
	ENTITY_SLOT* ownerRec;
	unsigned short* object_id;
	char* item;
	int slot_count;
	int sale_count;
	int remaining;
	void* resolvedTarget;
	HE_YIELD_SLOT* slot;

	ownerRec = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->owner);
	if (ownerRec == 0) {
		return;
	}
	gm_FindById(&resolvedTarget, 0, 0, ((HE_ACTION_RECORD*) entity)->target_entity_id);
	if (resolvedTarget == 0) {
		return;
	}
	memset(slots, 0, sizeof(slots));
	slot_count = 0;
	slot = slots;
	object_id = (unsigned short*) (entity + 0xc8);
	for (remaining = 4; remaining != 0; remaining--) {
		if (*object_id != 0) {
			slot->id = *object_id;
			slot_count++;
			slot++;
		}
		object_id++;
	}
	if (slot_count != 0) {
		amt_GetPlayerInventoryInfo((char*) ownerRec, slot_count, slots, &counts);
		sale_count = 0;
		for (slot = slots, object_id = (unsigned short*) (entity + 0xc8); slot_count > 0;
			 object_id++, slot++, slot_count--) {
			if (*object_id != 0) {
				item = slot->item;
				if (item != 0) {
					if (*(int*) (item + 0xe) >= 3) {
						((HE_ACTION_RECORD*) entity)->f_ac.s32 +=
							(int) gm_GetSeasonPrice(*object_id, gm_ActiveTownIndex);
					}
					else {
						cm_SendSellObjekt(
							ownerRec->entity_id.s32,
							-1,
							sale_ids[sale_count++] = *object_id,
							1,
							gm_ActiveTownIndex,
							0
						);
					}
				}
				else if (counts.total >= 6) {
					((HE_ACTION_RECORD*) entity)->f_ac.s32 += (int) gm_GetSeasonPrice(*object_id, gm_ActiveTownIndex);
				}
				else {
					counts.total++;
					cm_SendSellObjekt(
						ownerRec->entity_id.s32,
						-1,
						sale_ids[sale_count++] = *object_id,
						1,
						gm_ActiveTownIndex,
						0
					);
				}
			}
		}
		if (sale_count != 0) {
			io_sprintf(yield_text, 0x41f2, *(unsigned int*) (entity + 0xac));
			goto done_format;
		}
	}
	io_sprintf(yield_text, 0x41f1, *(unsigned int*) (entity + 0xac));
done_format:
	cm_RequestTransferCurrencyNoKill(ownerRec->entity_id.s32, -1, gm_ActiveTownIndex, *(unsigned int*) (entity + 0xac));
	io_sprintf(message, 0x41f0, resolvedTarget, yield_text);
	he_PostEntityMessage(ownerRec->entity_id.s32, -1, message, 0, 0x5ff, 0);
}

/* ADDRESS: GOLDTL 0x0057d0d0 */
/* ADDRESS: GOLDDETL 0x00562f00 */
/* ADDRESS: GOLDDE 0x005748d0 */
void he_UpdateEvent0a1(char* entity)
{
	int found;
	int mode;
	int flag;
	int i;
	int n;
	int k;
	int v;
	char* o;
	char* q;

	int* ids;

	n = 0;
	found = 0;
	mode = 0;
	{
		int objs[4];
		ids = (int*) (entity + 0x8c);
		memset(objs, 0, sizeof(objs));
		i = 4;
		do {
			v = *ids;
			if (v != -1) {
				o = (char*) gm_LookupEntityRecordById(v);
				if (o != 0) {
					objs[n] = (int) o;
					n++;
				}
			}
			ids++;
			i--;
		} while (i != 0);
		v = ((HE_ACTION_RECORD*) entity)->action_state;
		if (v == -1 || v == -2 || n == 0) {
			for (i = 0; i < n; i++) {
				he_AssignActionSlot(0, 0, *(unsigned short*) objs[i], 0);
			}
			he_FreeHandlungsEinheit(entity);
			return;
		}
		if (v == 0) {
			mode = -1;
			if (((HE_ACTION_RECORD*) entity)->f_b0 > 0) {
				found = he_FindNextTargetBuilding0a1(entity);
				flag = 1;
				((HE_ACTION_RECORD*) entity)->f_bc = ((HE_ACTION_RECORD*) entity)->f_bc + 1;
			}
			else {
				gm_FindById((void**) &found, 0, 0, ((HE_ACTION_RECORD*) entity)->target_entity_id);
				flag = 0;
				if (found != 0) {
					q = (char*) gm_SetupEntityQuery((unsigned char*) found);
					if (q != 0) {
						mode = *(int*) (q + 2);
					}
				}
			}
			if (found == 0) {
				((HE_ACTION_RECORD*) entity)->action_state = -1;
				*(GM_CLOCK_TIMESTAMP*) (entity + 0x52) = gm_ClockTimestampNow;
				return;
			}
			((HE_ACTION_RECORD*) entity)->f_d0.s32 = *(int*) (found + 1);
			for (i = 0; i < n; i++) {
				o = (char*) objs[i];
				he_AssignActionSlot(0, 0, *(unsigned short*) o, entity);
				cm_SendCancelCharacterActions(*(int*) (o + 4));
				ch_StartMovement(*(int*) (o + 4), *(int*) (found + 1), mode, 0, flag, "Bettler");
			}
			((HE_ACTION_RECORD*) entity)->action_state = 1;
			*(GM_CLOCK_TIMESTAMP*) (entity + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (entity + 0x52), 0, 10, 0);
			return;
		}
		gm_FindById((void**) &found, 0, 0, ((HE_ACTION_RECORD*) entity)->f_d0.s32);
		if (found == 0) {
			((HE_ACTION_RECORD*) entity)->action_state = -1;
			*(GM_CLOCK_TIMESTAMP*) (entity + 0x52) = gm_ClockTimestampNow;
			return;
		}
		if (((HE_ACTION_RECORD*) entity)->action_state == 1) {
			char anim[10][64] = {
				"zirkus/anfeuern",
				"zirkus/handstand",
				"zirkus/handstand2",
				"zirkus/lachen",
				"zirkus/lang_winken",
				"zirkus/posieren",
				"zirkus/ruecksalto",
				"zirkus/ruecksalto2",
				"zirkus/stehend_beschwoeren",
				"zirkus/tief_verbeugen"
			};

			for (i = 0; i < n; i++) {
				if (gm_IsEntityAtBuilding((char*) objs[i], (char*) found) == 0) {
					((HE_ACTION_RECORD*) entity)->action_state = 1;
					*(GM_CLOCK_TIMESTAMP*) (entity + 0x52) = gm_ClockTimestampNow;
					gm_AddTime((GM_CLOCK_TIMESTAMP*) (entity + 0x52), 0, 5, 0);
					return;
				}
			}
			if (((HE_ACTION_RECORD*) entity)->f_b0 <= 0) {
				for (i = 0; i < n; i++) {
					he_AssignActionSlot(0, 0, *(unsigned short*) objs[i], 0);
				}
				he_AwardEvent0a1Yield(entity);
				((HE_ACTION_RECORD*) entity)->action_state = -1;
				*(GM_CLOCK_TIMESTAMP*) (entity + 0x52) = gm_ClockTimestampNow;
				return;
			}
			*(GM_CLOCK_TIMESTAMP*) (entity + 0x52) = gm_ClockTimestampNow;
			gm_AddTime((GM_CLOCK_TIMESTAMP*) (entity + 0x52), 2, 0, 0);
			((HE_ACTION_RECORD*) entity)->action_state = 2;
			for (i = 0; i < n; i++) {
				o = (char*) objs[i];
				if (*(int*) (o + 0x184) != 0) {
					k = 8;
					do {
						((void (*)(int, char*, int)) cm_RequestPlayAnimation)(
							*(int*) (o + 4),
							anim[gm_RandomMod(10) & 0xffff],
							(gm_RandomMod(2) & 0xffff) + 1
						);
						k--;
					} while (k != 0);
				}
			}
			return;
		}
		if (((HE_ACTION_RECORD*) entity)->action_state == 2) {
			for (i = 0; i < n; i++) {
				cm_SendCancelCharacterActions(*(int*) (objs[i] + 4));
			}
			he_AccumulateEvent0a1Yield(entity, n);
			((HE_ACTION_RECORD*) entity)->f_b0 = ((HE_ACTION_RECORD*) entity)->f_b0 - 0x78;
			*(GM_CLOCK_TIMESTAMP*) (entity + 0x52) = gm_ClockTimestampNow;
			((HE_ACTION_RECORD*) entity)->action_state = 0;
		}
	}
}

/* ADDRESS: GOLDDETL 0x00563610 */
/* ADDRESS: GOLDDE 0x00574fe0 */
int he_FindNextTargetBuilding0a1(char* e)
{
	int idx;
	int n;
	int r;

	idx = ((HE_ACTION_RECORD*) e)->f_bc;
	r = 0;
	n = 3;
	do {
		if (n == 0) {
			break;
		}
		r = gm_StartFilteredEntitySearch(1, 5, *(unsigned short*) (e + idx * 2 + 0xc0));
		n--;
		idx = idx % 4 + 1;
	} while (r == 0);
	return r;
}

/* ADDRESS: GOLDDETL 0x00563660 */
/* ADDRESS: GOLDDE 0x00575030 */
void he_AccumulateEvent0a1Yield(char* u, int count)
{
	int found;
	float sq;
	char* h;
	int n;
	float mult;
	float g;
	int i;

	h = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
	if (h == 0) {
		return;
	}
	gm_FindById((void**) (&found), 0, 0, ((HE_ACTION_RECORD*) u)->target_entity_id);
	if (found == 0) {
		return;
	}
	n = gm_GetBuildingTechEffect(found, 0x1d, 1);
	mult = n * 0.016666668f + 1.0f;
	g = gm_GetEntitySkill(h, 2);
	sq = g * g;
	for (i = count; i > 0; i--) {
		((HE_ACTION_RECORD*) u)->f_ac.s32 += (int) (((gm_RandomFloat01() + sq) * 75.0 + 25.0) * mult) << 5;
	}
	if (gm_RandomFloat01() + 1.0f < mult) {
		for (i = 0; i < 4; i++) {
			if (*(unsigned short*) (u + 0xc8 + i * 2) == 0) {
				if (gm_RandomFloat01() > 0.4) {
					*(unsigned short*) (u + 0xc8 + i * 2) = gm_PickUniqueOfferId(i, (unsigned short*) (u + 0xc8));
				}
				break;
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00563780 */
/* ADDRESS: GOLDDE 0x00575150 */
void he_InitEvent0a3(char* o)
{
	*(GM_CLOCK_TIMESTAMP*) (o + 0x44) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	*(int*) (o + 0x70) = 0;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), gm_RandomMod(2), gm_RandomMod(0x1e), 0);
}

/* ADDRESS: GOLDDETL 0x00563810 */
/* ADDRESS: GOLD 0x005754a0 */
/* ADDRESS: GOLDDE 0x005751e0 */
void he_UpdateEvent0a3(char* a)
{
	ENTITY_SLOT* e;
	int v;
	char buf[0x400];

	e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) a)->owner);
	if (((HE_ACTION_RECORD*) a)->action_state == -1 || ((HE_ACTION_RECORD*) a)->action_state == -2 ||
		((HE_ACTION_RECORD*) a)->action_state > 3 || e == 0) {
		he_FreeHandlungsEinheit(a);
		return;
	}
	((HE_ACTION_RECORD*) a)->action_state = ((HE_ACTION_RECORD*) a)->action_state + 1;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (a + 0x52), gm_RandomMod(3) + 3, 0, 0);
	if (e->action_points.s32 >= 1) {
		v = ((gm_RandomMod(2) + 1) < e->action_points.s32) ? (gm_RandomMod(2) + 1) : e->action_points.s32;
		gm_ModifyHealth(e->entity_id.s32, -v);
		if (e->entity_state.c == 6 || e->entity_state.c == 7) {
			io_sprintf(buf, 0x1008, v);
			he_PostEntityMessage(e->entity_id.s32, -1, buf, 0, 0x5fb, 0);
		}
		if (((HE_ACTION_RECORD*) a)->action_state > 3) {
			*(GM_CLOCK_TIMESTAMP*) (a + 0x52) = gm_ClockTimestampNow;
		}
	}
}

/* ADDRESS: GOLDDETL 0x00563950 */
/* ADDRESS: GOLDDE 0x00575320 */
void he_InitEvent0a4(char* o)
{
	*(GM_CLOCK_TIMESTAMP*) (o + 0x44) = gm_ClockTimestampNow;
	*(GM_CLOCK_TIMESTAMP*) (o + 0x52) = gm_ClockTimestampNow;
	*(int*) (o + 0x70) = 0;
	gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), gm_RandomMod(0x20), 0, 0);
}

/* ADDRESS: GOLDDETL 0x005639d0 */
/* ADDRESS: GOLDDE 0x005753a0 */
void he_UpdateEvent0a4(char* o)
{
	ENTITY_SLOT* x;
	float r;

	x = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->owner);
	if (((HE_ACTION_RECORD*) o)->action_state != -1 && ((HE_ACTION_RECORD*) o)->action_state != -2 && x != 0) {
		r = gm_RandomFloat01();
		if (r > 0.8f) {
			he_RewardRandomItemOrGold0a4(x);
		}
		else if (r > 0.4f) {
			he_GrantSmallSkillOrFavor0a4(x);
		}
		else {
			he_GrantScaledGold0a4(x);
		}
	}
	he_FreeHandlungsEinheit(o);
}

/* ADDRESS: GOLDDETL 0x00563a60 */
/* ADDRESS: GOLDDE 0x00575430 */
void he_RewardRandomItemOrGold0a4(ENTITY_SLOT* h)
{
	struct level lv;
	struct offer o;

	memset(&o, 0, sizeof(o));
	o.good = gm_PickRandomOfferId(3, 6);
	amt_GetPlayerInventoryInfo((char*) h, 1, (HE_YIELD_SLOT*) &o, (HE_YIELD_COUNTS*) &lv);
	if (o.seller != 0) {
		if (*(int*) (o.seller + 0xe) >= 3) {
			cm_RequestTransferCurrencyNoKill(
				h->entity_id.s32,
				-1,
				gm_ActiveTownIndex,
				gm_GetSeasonPrice((unsigned short) o.good, gm_ActiveTownIndex)
			);
		}
		else {
			cm_SendSellObjekt(h->entity_id.s32, -1, o.good, 1, gm_ActiveTownIndex, 0);
		}
	}
	else if (lv.value >= 6) {
		cm_RequestTransferCurrencyNoKill(
			h->entity_id.s32,
			-1,
			gm_ActiveTownIndex,
			gm_GetSeasonPrice(o.good, gm_ActiveTownIndex)
		);
	}
	else {
		cm_SendSellObjekt(h->entity_id.s32, -1, o.good, 1, gm_ActiveTownIndex, 0);
	}
}

/* ADDRESS: GOLDDETL 0x00563b70 */
/* ADDRESS: GOLDDE 0x00575540 */
void he_GrantSmallSkillOrFavor0a4(ENTITY_SLOT* entry)
{
	gm_ModifyHealth(entry->entity_id.s32, (gm_RandomMod(4) & 0xffff) + 3);
}

/* ADDRESS: GOLDDETL 0x00563ba0 */
/* ADDRESS: GOLDDE 0x00575570 */
void he_GrantScaledGold0a4(ENTITY_SLOT* e)
{
	float v;

	v = gm_GetSeasonPrice(0x2b7, ((char) gm_ActiveTownIndex));
	cm_RequestTransferCurrencyNoKill(
		e->entity_id.s32,
		-1,
		((char) gm_ActiveTownIndex),
		((gm_RandomFloat01() * 2.0f + 1.0f) * v)
	);
}
