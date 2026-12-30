/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/method_ids.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/he_message_99.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include <stdio.h>
/* clang-format on */

typedef struct {
	unsigned char kind;
	char pad1[3];
	int f1;
	int f2;
	int f_c[3];
} DOMIZIL_REQUEST;

typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;

typedef struct Ent {
	unsigned short id;
	char pad2[0x178 - 2];
	int stock;
} Ent;

typedef struct F8 {
	int mask;
	int b;
} F8;

/* SIZE 0x8 */
typedef struct Msg_ai_StartCannonTower {
	char kind;
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg_ai_StartCannonTower;

typedef struct {
	unsigned char unknown00[0x247];
	unsigned char level;
	unsigned char unknown248[5];
} BUILDING_ROW;

typedef struct Rec6 {
	int v[6];
} Rec6;

typedef struct Slot {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot;

/* SIZE 0x10 */
typedef struct Counts {
	int total;
	int blocked;
	int free;
} Counts;

typedef struct Req {
	unsigned short* s;
	int id;
	int arg;
	int dir;
	int pad;
} Req;

void* gm_StartFilteredEntitySearch(int a, int b, int c, int d, int id);
int he_ff_Handlung(int, ...);
int gm_CalcBuildingCost(char*, int);
int gm_SumQueryEntryValues(int, unsigned char);
int amt_PssblGebaeudeBauen(int, char*, int, void*, void*, int);
int am_PssblKreditNehmen(int code, short* target, char* ent, char* out1, char* out2);

void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_SendCopyEntityData(char* msg);
int amt_ExecGebaeudeBauen(int actor, char* building_spec, char* site_spec);
OBJECT_INSTANCE* gm_ff_Objekt(int, int, int, int, int);
unsigned short gm_RandomMod(int n);
int amt_SelectPlayerCsh(char* e, int a, int* b, int c, float r, int* out);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void gm_ModifyHealth(int, int);
/* SIZE 0x8 */
int amt_SelectBuilding(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_SendSlotAddNCta(void*);
int __ftol(void);
extern char* ai_FeudTargetEntity;
void amt_GetPlayerInventoryInfo(char* e, int n, Slot* slots, Counts* cnt);
/* SIZE 0x14 */
float* ob_ObjectIsPotion(int id);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
int ai_PrepareSecretRoomAction0(char* actor, char* action_out, char* target_out);
int ai_SetupSecretRoomMode1(char* e, char* action, char* target);
int ai_SetupSecretRoomMode2(char* actor, char* thresholdOut, char* resultOut);
int ai_SetupSecretRoomMode3(Ent* e, char* firstOut, char* secondOut);

int gm_LastDomizilActionTick = -1;
int gm_DomizilActionCounter = 0;

/* ADDRESS: GOLD 0x0048e060 */
/* ADDRESS: GOLDTL 0x0048d610 */
/* ADDRESS: GOLDDETL 0x0047c4e0 */
/* ADDRESS: GOLDDE 0x0048e070 */
int gm_CheckDomizilActionState(ENTITY_RECORD* entity, int* out)
{
	int i;
	int r;

	if (gm_LastDomizilActionTick < (*(int*) &gm_ClockTimestampNow)) {
		gm_DomizilActionCounter = 0;
		for (i = 0; i < 768; i++) {
			if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_type == 6 ||
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_type == 7 ||
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_type == 5) {
				gm_DomizilActionCounter++;
			}
		}
		gm_LastDomizilActionTick = (*(int*) &gm_ClockTimestampNow);
	}
	if (entity->entity_state == 3) {
		return 0;
	}
	r = (int) gm_StartFilteredEntitySearch(2, 5, 0x1e, 4, entity->entity_index);
	if (out) {
		*out = r;
	}
	if (r) {
		return 2;
	}
	if (entity->entity_state == 5) {
		return 1;
	}
	if ((entity->entity_state == 2 || entity->entity_state == 4) && entity->mode > 6) {
		return 1;
	}
	return 0;
}

/* action_phase and actor_or_home are reused as money values once their first
 * use is over: the native body keeps those values in the argument slots. */
/* ADDRESS: GOLDTL 0x0048d6c0 */
/* ADDRESS: GOLD 0x0048e110 */
/* ADDRESS: GOLDDETL 0x0047c590 */
/* ADDRESS: GOLDDE 0x0048e120 */
int ai_StartDomizil(
	int action_code,
	char* actor_or_home,
	int action_phase,
	int* out_action_request,
	int* out_site_request
)
{
	DOMIZIL_REQUEST build;
	DOMIZIL_REQUEST site;
	int available_funds;
	DOMIZIL_REQUEST* site_request_source;
	char* entity = actor_or_home;

	if (gm_CheckDomizilActionState((ENTITY_RECORD*) actor_or_home, (int*) &actor_or_home) && action_phase == 0 &&
		(action_code == 0x40 || action_code == 0) && he_ff_Handlung(2, 0, 0xd, 2, *(unsigned short*) entity) == 0) {
		if (actor_or_home != 0) {
			if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) actor_or_home].level <
					3 &&
				!(actor_or_home[0x5a] & 0x41)) {
				build.f1 = *(unsigned char*) actor_or_home + 1;
				build.f2 = 1;
				site.kind = 4;
				site.f1 = *(int*) (actor_or_home + 1);
				site.f2 = 1;
				actor_or_home = (char*) gm_GetTypeProductValue(build.f1);
				action_phase = ((int) actor_or_home * 0.3f);
				if (amt_PssblGebaeudeBauen(action_code, entity, 0, (int*) &build, (int*) &site, 0) != 0) {
					actor_or_home = (char*) gm_SumQueryEntryValues(*(int*) (entity + 0x178), gm_ActiveTownIndex);
					available_funds = ((int) actor_or_home * 0.95f);
					if (available_funds < action_phase) {
						actor_or_home = (char*) (action_phase - available_funds);
						if ((float) (int) actor_or_home / action_phase < 0.25f) {
							((DOMIZIL_REQUEST*) out_action_request)->kind = 0x12;
							((DOMIZIL_REQUEST*) out_action_request)->f2 = (int) actor_or_home;
							return ((int (*)(int, char*, int, int*, int*))
										am_PssblKreditNehmen)(0x40, entity, 0, out_action_request, out_site_request);
						}
						return 0;
					}
					else {
						*(DOMIZIL_REQUEST*) out_action_request = build;
						site_request_source = &site;
						goto do_copy40;
					}
				}
			}
		}
		else {
			site.kind = 5;
			site.f1 = 0x4b;
			site.f2 = 1;
			if (amt_PssblGebaeudeBauen(action_code, entity, 0, (int*) &site, (int*) &build, 1) != 0) {
				action_phase = gm_CalcBuildingCost(entity, site.f1);
				actor_or_home = (char*) gm_SumQueryEntryValues(*(int*) (entity + 0x178), gm_ActiveTownIndex);
				available_funds = ((int) actor_or_home * 0.95f);
				if (available_funds < action_phase) {
					actor_or_home = (char*) (action_phase - available_funds);
					if ((float) (int) actor_or_home / action_phase < 0.25f) {
						((DOMIZIL_REQUEST*) out_action_request)->kind = 0x12;
						((DOMIZIL_REQUEST*) out_action_request)->f2 = action_phase - available_funds;
						return ((int (*)(int, char*, int, int*, int*))
									am_PssblKreditNehmen)(0x40, entity, 0, out_action_request, out_site_request);
					}
					return 0;
				}
				else {
					*(DOMIZIL_REQUEST*) out_action_request = site;
					site_request_source = &build;
				do_copy40:
					*(DOMIZIL_REQUEST*) out_site_request = *site_request_source;
					return 0x40;
				}
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0047c7e0 */
/* ADDRESS: GOLDDE 0x0048e370 */
int ai_RunDomizil(char* kontext, char* ziel, char* aktion)
{
	char msg[0xf8];

	if (*aktion == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (kontext + 4);
		((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (aktion + 4);
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		*(int*) (msg + 0x58) = *(int*) (aktion + 4);
		cm_SendLogAction("building_upgrade");
		cm_RequestMoveCredits(
			-1,
			*(int*) (kontext + 4),
			((char) gm_ActiveTownIndex),
			(gm_GetTypeProductValue(*(int*) (ziel + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd("building_upgrade");
		return 0x40;
	}
	return ((int (*)(char* a1, char* a2, char* a3)) amt_ExecGebaeudeBauen)(kontext, ziel, aktion) ? 0x40 : 0;
}

/* ADDRESS: GOLDTL 0x0048da10 */
/* ADDRESS: GOLD 0x0048e460 */
/* ADDRESS: GOLDDETL 0x0047c8e0 */
/* ADDRESS: GOLDDE 0x0048e470 */
int ai_StartSecretRoom(int kind, char* e, int busy, Msg* out1, Msg* out2)
{
	Msg a;
	Msg b;
	BUILDING_RECORD* t;
	int r;

	if (e[2] == 3 || busy != 0 || (kind != 0x41 && kind != 0)) {
		return 0;
	}
	t = gm_StartFilteredEntitySearch(2, 5, 0x1e, 4, *(unsigned short*) e);
	if (t == 0) {
		return 0;
	}
	if (gm_ff_Objekt(t->object_list_head.s32, 2, 6, 0, 0x266) == 0) {
		a.type = 2;
		a.a = 0x266;
		a.b = 1;
		a.f = 0.22f;
		b.type = 4;
		b.a = t->entity_id.s32;
		b.b = 1;
		r = ai_SelectBestMethod(0x41, *(unsigned short*) e, 1, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	if (he_HasActiveAction0x99(t->entity_id.s32) != 0) {
		return 0;
	}
	switch (gm_RandomMod(4)) {
	case 0:
		r = ai_PrepareSecretRoomAction0(e, (char*) &a, (char*) &b);
		break;
	case 1:
		r = ai_SetupSecretRoomMode1(e, (char*) &a, (char*) &b);
		break;
	case 2:
		r = ai_SetupSecretRoomMode2(e, (char*) &a, (char*) &b);
		break;
	case 3:
		r = ai_SetupSecretRoomMode3((Ent*) e, (char*) &a, (char*) &b);
		break;
	default:
		return 0;
	}
	if (r == 0) {
		return 0;
	}
	*out1 = a;
	*out2 = b;
	out1->c = t->entity_id.s32;
	return 0x41;
}

/* ADDRESS: GOLDDETL 0x0047ca90 */
/* ADDRESS: GOLDDE 0x0048e620 */
int ai_PrepareSecretRoomAction0(char* actor, char* action_out, char* target_out)
{
	int mask;
	int idx;
	ENTITY_RECORD* t;
	int have;
	int need;

	if (*(int*) (actor + 0x194) < 16) {
		return 0;
	}
	mask = 0xf00500;
	if (amt_SelectPlayerCsh(actor, 1, &mask, 0, gm_RandomMod(0x20) + 25.0f, &idx) == 0) {
		return 0;
	}
	t = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(unsigned short) idx]);
	have = (gm_SumQueryEntryValues(*(int*) (actor + 0x178), ((char) gm_ActiveTownIndex)) * 0.25f);
	need = gm_CalcPersonWealth(*(unsigned short*) actor);
	need = ((gm_CalcPersonWealth(t->entity_index) + need) * 0.02f);
	if (have < need) {
		return 0;
	}
	*(int*) (target_out + 8) = need;
	*(int*) (action_out + 8) = 0;
	*(int*) (target_out + 0xc) = t->entity_id;
	*(int*) (target_out + 0x10) = 0;
	*(int*) (action_out + 0x10) = 0;
	return 1;
}

/* ADDRESS: GOLDDETL 0x0047cba0 */
/* ADDRESS: GOLDDE 0x0048e730 */
int ai_SetupSecretRoomMode1(char* e, char* action, char* target)
{
	int mask;
	int idx;
	int thr[3];
	ENTITY_RECORD* t;
	int n;
	int k;

	mask = 0xf00500;
	if (amt_SelectPlayerCsh(e, 1, &mask, 0, gm_RandomMod(0x20) + 25.0f, &idx) == 0) {
		return 0;
	}
	t = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(unsigned short) idx]);
	n = amt_GetLevelOfAmt(t->role_flags[1]) / 3 + 2;
	thr[0] = n + 3;
	thr[1] = n + 5;
	thr[2] = n + 8;
	if (*(int*) (e + 0x194) >= thr[2]) {
		k = 2;
	}
	else if (*(int*) (e + 0x194) >= thr[1]) {
		k = 1;
	}
	else if (*(int*) (e + 0x194) >= thr[0]) {
		k = 0;
	}
	else {
		return 0;
	}
	*(int*) (action + 8) = thr[k];
	*(int*) (target + 0xc) = t->entity_id;
	*(int*) (target + 0x10) = k;
	*(int*) (action + 0x10) = 1;
	return 1;
}

/* ADDRESS: GOLD 0x0048e820 */
/* ADDRESS: GOLDTL 0x0048ddd0 */
/* ADDRESS: GOLDDETL 0x0047cca0 */
/* ADDRESS: GOLDDE 0x0048e830 */
int ai_SetupSecretRoomMode2(char* actor, char* thresholdOut, char* resultOut)
{
	int mask;
	ENTITY_RECORD* target;
	int n;
	int nv;
	int tot[3];
	int thr[3];
	int total;

	mask = 0xf00500;
	{
		int idx;
		if (amt_SelectPlayerCsh(actor, 1, &mask, 0, gm_RandomMod(0x20) + 32.0f, &idx) == 0) {
			return 0;
		}
		target = ((ENTITY_RECORD*) &(
			(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[(unsigned short) idx]);
	}
	n = amt_GetLevelOfAmt(target->role_flags[1]) / 3 + 2;
	thr[0] = (float) n;
	thr[1] = ((float) n * 1.5f);
	thr[2] = ((float) n * 2);
	if (*(int*) (actor + 0x194) >= thr[2]) {
		n = 2;
	}
	else if (*(int*) (actor + 0x194) >= thr[1]) {
		n = 1;
	}
	else if (*(int*) (actor + 0x194) >= thr[0]) {
		n = 0;
	}
	else {
		return 0;
	}
	gm_SumQueryEntryValues(*(int*) (actor + 0x178), *(char*) &gm_ActiveTownIndex);
	total = gm_CalcPersonWealth(*(unsigned short*) actor);
	total += gm_CalcPersonWealth(target->entity_index);
	tot[0] = ((float) total * 0.01f);
	tot[1] = ((float) total * 0.015f);
	tot[2] = ((float) total * 0.02f);
	if (total >= thr[2]) {
		nv = 2;
	}
	else if (total >= thr[1]) {
		nv = 1;
	}
	else if (total >= thr[0]) {
		nv = 0;
	}
	else {
		return 0;
	}
	if (nv >= n) {
		nv = n;
	}
	*(int*) (resultOut + 8) = tot[nv];
	*(int*) (thresholdOut + 8) = thr[nv];
	*(int*) (resultOut + 0xc) = target->entity_id;
	*(int*) (resultOut + 0x10) = nv;
	*(int*) (thresholdOut + 0x10) = 2;
	return 1;
}

/* ADDRESS: GOLD 0x0048e9e0 */
/* ADDRESS: GOLDTL 0x0048df90 */
/* ADDRESS: GOLDDETL 0x0047ce60 */
/* ADDRESS: GOLDDE 0x0048e9f0 */
int ai_SetupSecretRoomMode3(Ent* e, char* firstOut, char* secondOut)
{
	int t;
	int thr[3];
	int m;
	int v;
	int i;

	t = gm_CalcPersonWealth(e->id);
	m = gm_SumQueryEntryValues(e->stock, gm_ActiveTownIndex);
	v = (m * 0.25f);
	thr[0] = (t * 0.01f);
	thr[1] = (t * 0.015f);
	thr[2] = (t * 0.02f);
	if (v > thr[2]) {
		i = 2;
	}
	else if (v > thr[1]) {
		i = 1;
	}
	else if (v > thr[0]) {
		i = 0;
	}
	else {
		return 0;
	}
	*(int*) (firstOut + 0x10) = 3;
	*(int*) (secondOut + 0x10) = i;
	*(int*) (secondOut + 8) = thr[i];
	return 1;
}

/* ADDRESS: GOLD 0x0048eaa0 */
/* ADDRESS: GOLDTL 0x0048e050 */
/* ADDRESS: GOLDDETL 0x0047cf20 */
/* ADDRESS: GOLDDE 0x0048eab0 */
int ai_RunSecretRoom(int actor, char* ctx, int entry)
{
	switch (*(int*) (ctx + 0x10)) {
	case 0:
		return ai_RunSecretRoomDomizilAttack((char*) actor, ctx, (char*) entry) ? 0x41 : 0;
	case 1:
		return ai_RunSecretRoomMode1((char*) actor, ctx, (char*) entry) ? 0x41 : 0;
	case 2:
		return ai_RunSecretRoomMode2((char*) actor, ctx, (char*) entry) ? 0x41 : 0;
	case 3:
		return ai_RunSecretRoomSpyKiller((char*) actor, ctx, (char*) entry) ? 0x41 : 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0048eb40 */
/* ADDRESS: GOLDTL 0x0048e0f0 */
/* ADDRESS: GOLDDETL 0x0047cfc0 */
/* ADDRESS: GOLDDE 0x0048eb50 */
int ai_RunSecretRoomDomizilAttack(char* actor, char* ctx, char* entry)
{
	int found;
	char msg[0xf8];
	ENTITY_SLOT* p;
	F8 f;

	p = gm_LookupEntityRecordById(*(int*) (ctx + 0xc));
	if (p == 0) {
		return 0;
	}
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (actor + 4), ((char) gm_ActiveTownIndex), *(int*) (entry + 8));
	gm_ModifyHealth(*(int*) (actor + 4), -16);
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x99;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (ctx + 0xc);
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg[0x36] = 2;
	((HE_MESSAGE_99*) msg)->target_entity_id = p->entity_id.s32;
	((HE_MESSAGE_99*) msg)->assassin_entity_id = -1;
	((HE_MESSAGE_99*) msg)->home_building_id = *(int*) (ctx + 0xc);
	((HE_MESSAGE_99*) msg)->mission_mode = 4;
	((HE_MESSAGE_99*) msg)->mission_param = 0;
	if (p->current_building.p != 0) {
		((HE_MESSAGE_99*) msg)->destination_building_id = *(int*) (p->current_building.p + 1);
	}
	else if (p->home_building.p != 0) {
		((HE_MESSAGE_99*) msg)->destination_building_id = *(int*) (p->home_building.p + 1);
	}
	else {
		found = -1;
		f.mask = 0x7b4c4a0;
		f.b = 0;
		((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 amt_SelectBuilding)((char*) p, 0, f, 0, 100.0f, &found);
		((HE_MESSAGE_99*) msg)->destination_building_id = found;
	}
	cm_SendCopyEntityData(msg);
	return 1;
}

/* ADDRESS: GOLD 0x0048ec80 */
/* ADDRESS: GOLDTL 0x0048e230 */
/* ADDRESS: GOLDDETL 0x0047d100 */
/* ADDRESS: GOLDDE 0x0048ec90 */
int ai_RunSecretRoomMode1(char* entity, char* request, char* params)
{
	int found;
	char msg[0xf8];
	ENTITY_SLOT* p;
	F8 f;

	p = gm_LookupEntityRecordById(*(int*) (request + 0xc));
	if (p == 0) {
		return 0;
	}
	gm_ModifyHealth(*(int*) (entity + 4), -*(int*) (request + 8));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x99;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (request + 0xc);
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg[0x36] = 2;
	((HE_MESSAGE_99*) msg)->target_entity_id = p->entity_id.s32;
	((HE_MESSAGE_99*) msg)->home_building_id = *(int*) (request + 0xc);
	((HE_MESSAGE_99*) msg)->assassin_entity_id = -1;
	((HE_MESSAGE_99*) msg)->mission_mode = 1;
	((HE_MESSAGE_99*) msg)->mission_param = *(int*) (params + 0x10);
	if (p->current_building.p != 0) {
		((HE_MESSAGE_99*) msg)->destination_building_id = *(int*) (p->current_building.p + 1);
	}
	else if (p->home_building.p != 0) {
		((HE_MESSAGE_99*) msg)->destination_building_id = *(int*) (p->home_building.p + 1);
	}
	else {
		found = -1;
		f.mask = 0x7b4c4a0;
		f.b = 0;
		((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 amt_SelectBuilding)((char*) p, 0, f, 0, 100.0f, &found);
		((HE_MESSAGE_99*) msg)->destination_building_id = found;
	}
	cm_SendCopyEntityData(msg);
	return 1;
}

/* ADDRESS: GOLD 0x0048edb0 */
/* ADDRESS: GOLDTL 0x0048e360 */
/* ADDRESS: GOLDDETL 0x0047d230 */
/* ADDRESS: GOLDDE 0x0048edc0 */
int ai_RunSecretRoomMode2(char* entity, char* request, char* params)
{
	int found;
	char msg[0xf8];
	ENTITY_SLOT* p;
	F8 f;

	p = gm_LookupEntityRecordById(*(int*) (request + 0xc));
	if (p == 0) {
		return 0;
	}
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (entity + 4), ((char) gm_ActiveTownIndex), *(int*) (params + 8));
	gm_ModifyHealth(*(int*) (entity + 4), -*(int*) (request + 8));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x99;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (request + 0xc);
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg[0x36] = 2;
	((HE_MESSAGE_99*) msg)->target_entity_id = p->entity_id.s32;
	((HE_MESSAGE_99*) msg)->home_building_id = *(int*) (request + 0xc);
	((HE_MESSAGE_99*) msg)->assassin_entity_id = -1;
	((HE_MESSAGE_99*) msg)->mission_mode = 2;
	((HE_MESSAGE_99*) msg)->mission_param = *(int*) (params + 0x10);
	if (p->current_building.p != 0) {
		((HE_MESSAGE_99*) msg)->destination_building_id = *(int*) (p->current_building.p + 1);
	}
	else if (p->home_building.p != 0) {
		((HE_MESSAGE_99*) msg)->destination_building_id = *(int*) (p->home_building.p + 1);
	}
	else {
		found = -1;
		f.mask = 0x7b4c4a0;
		f.b = 0;
		((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 amt_SelectBuilding)((char*) p, 0, f, 0, 100.0f, &found);
		((HE_MESSAGE_99*) msg)->destination_building_id = found;
	}
	cm_SendCopyEntityData(msg);
	return 1;
}

/* ADDRESS: GOLD 0x0048ef00 */
/* ADDRESS: GOLDTL 0x0048e4b0 */
/* ADDRESS: GOLDDETL 0x0047d380 */
/* ADDRESS: GOLDDE 0x0048ef10 */
int ai_RunSecretRoomSpyKiller(char* entity, char* request, char* params)
{
	int found;
	char msg[0xf8];
	F8 filter;

	cm_RequestTransferCurrencyNoKill(-1, *(int*) (entity + 4), ((char) gm_ActiveTownIndex), *(int*) (params + 8));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x99;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (request + 0xc);
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg[0x36] = 2;
	((HE_MESSAGE_99*) msg)->home_building_id = *(int*) (request + 0xc);
	((HE_MESSAGE_99*) msg)->target_entity_id = -1;
	((HE_MESSAGE_99*) msg)->assassin_entity_id = -1;
	((HE_MESSAGE_99*) msg)->mission_mode = 3;
	((HE_MESSAGE_99*) msg)->mission_param = *(int*) (params + 0x10);
	found = -1;
	filter.mask = 0x7b4c4a0;
	filter.b = 0;
	((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
		 amt_SelectBuilding)(entity, 0, filter, 0, 100.0f, &found);
	((HE_MESSAGE_99*) msg)->destination_building_id = found;
	cm_SendCopyEntityData(msg);
	return 1;
}

/* ADDRESS: GOLD 0x0048f000 */
/* ADDRESS: GOLDTL 0x0048e5b0 */
/* ADDRESS: GOLDDETL 0x0047d480 */
/* ADDRESS: GOLDDE 0x0048f010 */
int ai_StartCannonTower(int action, char* actor, int busy, char* firstAction, char* secondAction)
{
	char* p;
	BUILDING_RECORD* e;
	Msg_ai_StartCannonTower m1;
	Msg_ai_StartCannonTower m2;
	F8 f;
	int out;
	int r;

	(void) busy;
	p = actor;
	if (p[2] == 3) {
		return 0;
	}
	if (action != 0x42 && action != 0) {
		return 0;
	}
	e = gm_StartFilteredEntitySearch(2, 5, 0x1e, 4, *(unsigned short*) p);
	if (e == 0) {
		return 0;
	}
	if (gm_ff_Objekt(e->object_list_head.s32, 2, 6, 0, 0x256) == 0) {
		m1.kind = 2;
		m1.a = 0x256;
		m1.b = 1;
		m1.f = 0.22f;
		m2.kind = 4;
		m2.a = e->entity_id.s32;
		m2.b = 1;
		r = ai_SelectBestMethod(0x42, *(unsigned short*) p, 1, &m1, &m2);
		if (r != 0) {
			memcpy(firstAction, &m1, 24);
			memcpy(secondAction, &m2, 24);
			return r;
		}
		goto result;
	}
	if (gm_LookupSlot170ByKey(e->entity_id.s32) == 0 && (*(int*) (p + 0x1cc) & 0x80000000) == 0) {
		cm_RequestChangeBits(*(int*) (p + 4), 0x1e8, 4, 0x80000000, 0);
		cm_SendSlotAddNCta(e);
		return 0;
	}

	f.mask = 0xe07c43b4;
	f.b = 1;
	if (((int (*)(char*, int, F8, int, float, int*))
			 amt_SelectBuilding)(p, 6, f, 0, ((gm_RandomMod(0x20) & 0xffff) + 0x20), &out) == 0) {
		return 0;
	}
	gm_FindById((void**) &actor, 0, 0, out);
	if (actor == 0) {
		return 0;
	}
	if (gm_ComputeCannonShot(p, (char*) e, (int) actor) == 0) {
		return 0;
	}
	*firstAction = 4;
	*(int*) (firstAction + 4) = e->entity_id.s32;
	*secondAction = 4;
	*(int*) (secondAction + 4) = *(int*) (actor + 1);
	r = 0x42;
result:
	return r;
}

/* ADDRESS: GOLD 0x0048f1d0 */
/* ADDRESS: GOLDTL 0x0048e780 */
/* ADDRESS: GOLDDETL 0x0047d650 */
/* ADDRESS: GOLDDE 0x0048f1e0 */
int ai_RunCannonTower(int actor, char* cannon_entry, char* secondary_entry)
{
	int cannon;
	int secondary_entity;

	if (cannon_entry[0] != 4 || secondary_entry[0] != 4) {
		return 0;
	}
	gm_FindById((void**) (&cannon), 0, 0, *(int*) (cannon_entry + 4));
	if (!cannon) {
		return 0;
	}
	gm_FindById((void**) (&secondary_entity), 0, 0, *(int*) (secondary_entry + 4));
	if (!secondary_entity) {
		return 0;
	}
	return ai_FireCannonVolley((char*) actor, (char*) cannon) ? 0x42 : 0;
}

/* ADDRESS: GOLD 0x0048f240 */
/* ADDRESS: GOLDTL 0x0048e7f0 */
/* ADDRESS: GOLDDETL 0x0047d6c0 */
/* ADDRESS: GOLDDE 0x0048f250 */
int ai_CheckSculptureEligibility(char* entity, unsigned short** out)
{
	unsigned short* building;

	if (entity[2] == 3) {
		return 0;
	}
	building = gm_StartFilteredEntitySearch(2, 5, 0x21, 4, *(unsigned short*) entity);
	if (out != 0) {
		*out = building;
	}
	if (building != 0) {
		return 2;
	}
	if (entity[2] == 5) {
		return 1;
	}
	if ((entity[2] == 2 || entity[2] == 4) && (unsigned char) entity[0xd] > 6) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0048e850 */
/* ADDRESS: GOLDDETL 0x0047d720 */
/* ADDRESS: GOLDDE 0x0048f2b0 */
int ai_StartSculpture(int action, char* ent, char* opt, char* out1, char* out2)
{
	Rec6 rec1;
	Rec6 rec2;
	int c;
	char* e;
	int need;
	int have;
	Rec6* second;

	e = ent;
	if (ai_CheckSculptureEligibility(ent, (unsigned short**) &ent) != 0) {
		if (opt == 0 && (action == 0x43 || action == 0)) {
			if (he_ff_Handlung(2, 0, 0xd, 2, *(unsigned short*) e) == 0) {
				if (ent != 0) {
					c = *(unsigned char*) ent;
					if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[c].level < 3 &&
						(*(unsigned char*) (ent + 0x5a) & 0x41) == 0) {
						*(rec2.v + 1) = c + 1;
						*(rec2.v + 2) = 1;
						*(unsigned char*) rec1.v = 4;
						*(rec1.v + 1) = *(int*) (ent + 1);
						*(rec1.v + 2) = 1;
						ent = (char*) gm_GetTypeProductValue(c + 1);
						need = ((float) (int) ent * 0.3f);
						opt = (char*) need;
						if (amt_PssblGebaeudeBauen(action, e, 0, (char*) rec2.v, (char*) rec1.v, 0) != 0) {
							ent = (char*) gm_SumQueryEntryValues(*(int*) (e + 0x178), gm_ActiveTownIndex);
							have = ((float) (int) ent * 0.5f);
							if (have < need) {
								ent = (char*) (need - have);
								if ((float) (int) ent / (float) (int) opt < 0.25f) {
									*(int*) (out1 + 8) = (int) ent;
									*(unsigned char*) out1 = 0x12;
									return ((int (*)(int a, char* e, int b, char* out1, char* out2))
												am_PssblKreditNehmen)(0x43, e, 0, out1, out2);
								}
								return 0;
							}
							else {
								*(Rec6*) out1 = rec2;
								second = &rec1;
								goto done;
							}
						}
					}
				}
				else {
					*(unsigned char*) rec1.v = 5;
					*(rec1.v + 1) = 0x54;
					*(rec1.v + 2) = 1;
					if (amt_PssblGebaeudeBauen(action, e, 0, (char*) rec1.v, (char*) rec2.v, 1) != 0) {
						need = gm_CalcBuildingCost(e, *(rec1.v + 1));
						opt = (char*) need;
						ent = (char*) gm_SumQueryEntryValues(*(int*) (e + 0x178), gm_ActiveTownIndex);
						have = ((float) (int) ent * 0.5f);
						if (have < need) {
							ent = (char*) (need - have);
							if ((float) (int) ent / (float) (int) opt < 0.25f) {
								*(int*) (out1 + 8) = need - have;
								*(unsigned char*) out1 = 0x12;
								return ((int (*)(int a, char* e, int b, char* out1, char* out2))
											am_PssblKreditNehmen)(0x43, e, 0, out1, out2);
							}
							return 0;
						}
						else {
							*(Rec6*) out1 = rec1;
							second = &rec2;
							goto done;
						}
					}
				}
			}
		}
	}
	return 0;
done:
	*(Rec6*) out2 = *second;
	return 0x43;
}

/* ADDRESS: GOLDDETL 0x0047d970 */
/* ADDRESS: GOLDDE 0x0048f500 */
int ai_RunSculpture(char* actor, char* ctx, char* entry)
{
	char msg[0xf8];

	if (*entry == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (actor + 4);
		((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (entry + 4);
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		*(int*) (msg + 0x58) = *(int*) (entry + 4);
		cm_SendLogAction("building_upgrade");
		cm_RequestMoveCredits(
			-1,
			*(int*) (actor + 4),
			((char) gm_ActiveTownIndex),
			(gm_GetTypeProductValue(*(int*) (ctx + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd("building_upgrade");
		return 0x43;
	}
	return ((int (*)(char* actor, char* ctx, char* entry)) amt_ExecGebaeudeBauen)(actor, ctx, entry) ? 0x43 : 0;
}

/* ADDRESS: GOLDTL 0x0048eba0 */
/* ADDRESS: GOLD 0x0048f5f0 */
/* ADDRESS: GOLDDETL 0x0047da70 */
/* ADDRESS: GOLDDE 0x0048f600 */
int ai_StartAlchemistryItems(int kind, char* e, int busy, Msg* a, Msg* b)
{
	Slot slot[0xf];
	Counts cnt;

	int idx;

	if (busy != 0) {
		return 0;
	}
	if (kind != 0x48 && kind != 0) {
		return 0;
	}
	memset(slot, 0, sizeof slot);
	slot[0].special_object_id = 0x2b8;
	slot[1].special_object_id = 0x2bb;
	slot[2].special_object_id = 0x2bc;
	slot[3].special_object_id = 0x2bf;
	slot[4].special_object_id = 0x2c2;
	slot[5].special_object_id = 0x2c3;
	slot[6].special_object_id = 0x2bd;
	slot[7].special_object_id = 0x2c1;
	slot[8].special_object_id = 0x2c4;
	slot[9].special_object_id = 0x2c5;
	slot[10].special_object_id = 0x2c6;
	slot[11].special_object_id = 0x2ba;
	slot[12].special_object_id = 0x2c0;
	slot[13].special_object_id = 0x2be;
	slot[14].special_object_id = 0x2b9;
	amt_GetPlayerInventoryInfo(e, 0xf, slot, &cnt);
	if ((cnt.total != 6 || cnt.free != 0) && cnt.blocked != 0xf) {
		if (cnt.total < 6) {
			if (cnt.free == 0) {
				if (*(int*) &gm_ClockTimestampNow < 0x14) {
					return 0;
				}
				if (*(unsigned char*) (e + 0xd) <= 4) {
					return 0;
				}
				if (*(int*) &gm_ClockTimestampNow % 8 != (*(unsigned int*) (e + 4) & 7)) {
					return 0;
				}
				if (*(unsigned int*) (e + 0x1cc) & 0x40000000) {
					return 0;
				}
				idx = gm_RandomMod(0xf);
				while (slot[idx].availability_value != 0) {
					idx = (idx + 1) % 0xf;
				}
				a->type = 2;
				a->b = 1;
				a->a = slot[idx].special_object_id;
				a->f = 0.05f;
				a->d = 1;
				b->type = 0;
				return 0x48;
			}
		}
		else if (cnt.free == 0) {
			return 0;
		}
		idx = gm_RandomMod(0xf);
		while (slot[idx].availability_value < 1) {
			idx = (idx + 1) % 0xf;
		}
		a->type = 1;
		a->b = 1;
		a->a = slot[idx].object_entity_id;
		a->f = 0.05f;
		a->d = 3;
		b->type = 0;
		b->a = -1;
		b->b = -1;
		if (idx < 6) {
			int picked;
			int mask;
			mask = 0xf00500;
			if (amt_SelectPlayerCsh(e, 1, &mask, 0, (float) gm_RandomMod(0x20) + 10.0f, &picked)) {
				b->type = 7;
				b->a = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + (picked & 0xffff) * 0x21c);
				b->b = -1;
				b->d = 0x48;
				return 0x48;
			}
		}
		else {
			if (idx == 6) {
				int out;
				F8 f;
				f.mask = 0xa0744380;
				f.b = 1;
				out = -1;
				if (ai_FeudTargetEntity != 0) {
					((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
						 amt_SelectBuilding)(ai_FeudTargetEntity, 4, f, 0, 100.0f, &out);
				}
				if (out != -1 || ((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
									  amt_SelectBuilding)(e, 6, f, 0, (float) gm_RandomMod(0x20) + 16.0f, &out)) {
					b->type = 4;
					b->a = out;
					b->b = -1;
					b->d = 0x48;
					return 0x48;
				}
				return 0;
			}
			if (idx == 7 && *(int*) (e + 0x194) < 3) {
				return 0;
			}
			b->d = 0x48;
			return 0x48;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0048f980 */
/* ADDRESS: GOLDTL 0x0048ef30 */
/* ADDRESS: GOLDDETL 0x0047de00 */
/* ADDRESS: GOLDDE 0x0048f990 */
int ai_RunAlchemistryItems(char* e, char* p, char* q)
{
	float* d;
	OBJECT_INSTANCE* s;
	char* t;
	Req request;

	if (*p == 2) {
		if (*(int*) (p + 0x10) == 1) {
			cm_SendSellObjekt(*(int*) (e + 4), -1, *(int*) (p + 4), 1, gm_ActiveTownIndex, 0);
			cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x40000000, 0);
			return 0x48;
		}
		if (*(int*) (p + 0x10) != 2 || *q != 4) {
			return 0;
		}
		t = gm_StartFilteredEntitySearch(2, 1, *(int*) (q + 0xc), 5, 0x1e);
		if (t == 0) {
			return 0;
		}
		s = (OBJECT_INSTANCE*) gm_ff_Objekt(*(int*) (t + 0x5d), 2, 6, 0, 0x2a);
		if (s == 0) {
			return 0;
		}
		t = (char*) gm_ff_Objekt(s->children, 2, 6, 0, *(int*) (p + 4));
		if (t == 0 || *(int*) (t + 0xe) <= 1) {
			return 0;
		}
		cm_SendSellObjekt(*(int*) (e + 4), s->entity_id.s32, *(int*) (p + 4), 1, gm_ActiveTownIndex, 0);
		return 0x48;
	}
	if (*p != 1) {
		return 0;
	}
	s = (OBJECT_INSTANCE*) ((char* (*)(int, int, int, ...)) gm_ff_Objekt)(*(int*) (e + 0x178), 1, 1, *(int*) (p + 4));
	if (!s) {
		return 0;
	}
	d = ob_ObjectIsPotion(s->type.u16);
	if (d) {
		request.s = (unsigned short*) s;
		request.id = *(int*) (q + 4);
		request.arg = *(int*) (q + 8);
		request.dir = 0;
		request.pad = 0;
		if (ob_UseObject((struct Ent*) e, (struct Cmd*) &request) == 1) {
			if (request.dir == 1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_ALCHEMISTRY_ITEMS].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_ALCHEMISTRY_ITEMS].effects[0].value * d[3];
				return 0x1c;
			}
			if (request.dir == -1) {
				ai_method_Tables.am_Methods[am_METHOD_USE_ALCHEMISTRY_ITEMS].saved_effects[0].value =
					ai_method_Tables.am_Methods[am_METHOD_USE_ALCHEMISTRY_ITEMS].effects[0].value * d[3] * -0.5f;
			}
			return 0x1c;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0048f110 */
/* ADDRESS: GOLDDETL 0x0047dfe0 */
/* ADDRESS: GOLDDE 0x0048fb70 */
int ai_RegisterDomizilMethods(char* read_profile)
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
	method.type = 0x40;
	strcpy(method.name, "Build Domizil");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartDomizil;
	method.run = ai_RunDomizil;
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
	method.type = 0x41;
	strcpy(method.name, "UseSecretRoom");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartSecretRoom;
	method.run = ai_RunSecretRoom;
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
	method.type = 0x42;
	strcpy(method.name, "UseCannonTower");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartCannonTower;
	method.run = ai_RunCannonTower;
	method.flags = 0x1c1;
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
			jle short L4         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L4:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	method.type = 0x43;
	strcpy(method.name, "BuildSculpture");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartSculpture;
	method.run = ai_RunSculpture;
	method.flags = 3;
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
			jle short L5         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L5:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	method.type = 0x48;
	strcpy(method.name, "UseAlchemistryItems");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartAlchemistryItems;
	method.run = ai_RunAlchemistryItems;
	method.flags = 0x1c3;
	return am_RegisterMethod(&method, read_profile) != 0;
}
