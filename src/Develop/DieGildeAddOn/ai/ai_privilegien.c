/* clang-format off */
#include <stdlib.h>
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/he_message_35.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */

#define max(a, b) ((a) > (b) ? (a) : (b))
#define min(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
	unsigned short id;
	char pad2[2];
	int entity_id;
	char pad8[0x54];
	int x5c;
	char pad60[0xd0];
	unsigned char x130;
	char pad131[0x35];
	unsigned char x166;
	unsigned char x167;
	unsigned char x168;
	char pad169[0xb3];
} Ent;

/* SIZE 0x21c */
typedef struct {
	int x0;
	int id;
	unsigned char x8;
	char pad9[7];
	unsigned char x10;
	char pad11[7];
} Rec;

/* SIZE 0x18 */
typedef struct {
	int kind;
	char pad4[0x218];
	Ent* ent;
} Req;

/* SIZE 0x220 */
typedef struct {
	unsigned char type;
	char pad1[3];
	int entity_id;
} Order;

typedef struct F8 {
	int mask;
	int b;
} F8;

typedef struct Info {
	int pad0[2];
	unsigned char level;
	char pad9[0x18 - 9];
} Info;

typedef struct Ent_ai_PreparePrivWerbung {
	unsigned short id;
	char pad2[2];
	int seed;
	char pad8[0x1c8 - 8];
	int flags;
	char pad1cc[0x21c - 0x1cc];
} Ent_ai_PreparePrivWerbung;

typedef struct {
	char text[0x21c];
	int found;
} sel_ctx;

typedef struct Query {
	int kind;
	int a;
	int b;
	char padc[0x214 - 0xc];
	int c;
	int d;
	char* p;
} Query;

typedef struct {
	int type;
	int pad[0x86];
	int* ptr;
} SAVE_REC;

struct OFFICE_SLOT_INFO {
	int pad0[2];
	unsigned char kind;
	char pad9[15];
};

typedef struct Kind {
	char pad0[0x247];
	unsigned char cap;
	char pad248[0x24d - 0x248];
} Kind;

#pragma pack(push, 1)
/* SIZE 0xe */
/* SIZE 0xf8 */
typedef struct {
	int hdr;
	unsigned char type;
	char pad0[3];
	int from;
	int to;
	char pad1[0x18];
	pos14_7f4c00 stamp;
	unsigned char mode;
	char pad2[0x25];
	int to2;
	int with;
	char pad3[0x94];
} MsgF8;

#pragma pack(pop)
typedef struct Rec18 {
	char pad0[8];
	unsigned char x8;
	char pad9[0xf];
} Rec18;

typedef struct Bld24d {
	char pad0[0x247];
	unsigned char x247;
	char pad248[5];
} Bld24d;

struct BUY_GOOD_MSG {
	int tag;
	int who;
	int where;
	int what;
	int amount;
};

/* SIZE 0x8 */
int amt_GetRoleTemplate(int idx, void* out);
void* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
unsigned short gm_RandomMod(int n);
int ai_SelectRankedCandidates(void* e, int a, int* b, int c, float r, void* out);
extern char* ai_FeudTargetEntity;
/* SIZE 0x8 */
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
char* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int id);
HE_ACTION_RECORD* he_StartHandlungSearch(int a, int b, int c);
HE_ACTION_RECORD* he_fn_Handlung(void);
int he_HasNoActiveEvent04b(char* e, ENTITY_RECORD* t);
float gm_RandomFloat01(void);
int gm_CheckPrivilege(int, void*, int);

#if defined(REBREW_GOLDDETL)
int gm_AlwaysAllowSpecialObjectUse();
#endif
int he_HasNoActiveAction0x88(ENTITY_RECORD* t, char* e);
int he_HasNoActiveAction0x2e(char* a, char* b);
void cm_SendLogAction(char* s);
void cm_SendCopyEntityData(char* msg);
void cm_SendTraceEnd(char* s);
void cm_RequestModifyHealth(int id, int k);
int gm_HasActiveSpecialObject(void*, int);
int amt_FindOfficeSlotByKey(int, void*);
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
OBJECT_INSTANCE* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
void gm_ModifyHealth(int id, int v);
int gm_AccumulateTyped2(void*);
int gm_GetStraftatEvidenceOffer(int id, short* referenceId, int* a2, short* outEntityId, int* outCode);
void cm_RequestElectionOrTrade(void* msg);
void cm_RequestLinkEvidence(int, int);
void cm_RequestTransferCurrencyNoKill(int, int, int, int);

static int ai_PrivilegeIds[19] =
	{0x12, 0x13, 0x14, 0x1c, 0x1d, 0x21, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x31, 0x32, 0x35, 0x37};
static int ai_PrivTargetIds[3] = {0, 3, 7};

/* ADDRESS: GOLDDETL 0x00496bd0 */
/* ADDRESS: GOLD 0x004a8760 */
/* ADDRESS: GOLDDE 0x004a8760 */
int ai_CheckAction012Predicate(int unused1, Ent* e, Req* req, int unused4, Order* out)
{
	Ent* candidate_entity;
	int entity_id;
	int role_kind;
	int i;
	int n;
	int cnt;
	int tries;
	float score;
	Ent* p;
	Ent* list[6];
	Rec info;
	Rec other;
	OFFICE_SLOT recs[6];

	candidate_entity = 0;
	if (req->kind == 1) {
		if (e->x168 != 0) {
			return 0;
		}
		entity_id = e->entity_id;
		role_kind = e->x166;
	}
	else if (req->kind == 2) {
		if (req->ent == 0) {
			return 0;
		}
		role_kind = req->ent->x166;
		entity_id = req->ent->entity_id;
	}
	else {
		return 0;
	}
	if (amt_GetRoleTemplate(role_kind, &info) == 0) {
		return 0;
	}
	n = amt_FindOfficeSlotsByKind(info.id, 6, recs);
	for (i = 0, cnt = 0; i < n; i++) {
		if (recs[i].status == 2) {
			cnt++;
			if (recs[i].mplayerid == entity_id) {
				return 0;
			}
		}
	}
	if (cnt > 2) {
		return 0;
	}
	for (i = 0; i < n; i++) {
		list[i] = gm_LookupEntityRecordById(recs[i].mplayerid);
	}
	for (i = n; i < 6; i++) {
		list[i] = 0;
	}
	i = gm_RandomMod(6);
	for (tries = 6; tries != 0; i = (i + 1) % 6) {
		if (list[i] != 0 && entity_id != list[i]->entity_id && gm_CalcEntityFavor(list[i]->id, e->id, 1) < 33.0f &&
			recs[i].status == 1) {
			candidate_entity = list[i];
			break;
		}
		tries--;
	}
	if (candidate_entity != 0 && e->x5c != candidate_entity->entity_id) {
		out->type = 7;
		out->entity_id = candidate_entity->entity_id;
		return 1;
	}
	if (info.x8 == 3 || info.x8 == 6 || info.x8 == 9) {
		return 0;
	}
	if (e->x130 != 7) {
		return 0;
	}
	i = gm_RandomMod(6);
	for (tries = 6; tries != 0; i = (i + 1) % 6) {
		p = list[i];
		if (p != 0 && entity_id != p->entity_id) {
			if (amt_GetRoleTemplate(p->x166, &other) == 0) {
				return 0;
			}
			if (other.x8 > info.x8 && recs[i].status == 1) {
				score = gm_CalcEntityFavor(p->id, e->id, 1);
				if (gm_RandomMod(0x20) + 40.0f > score) {
					candidate_entity = list[i];
					break;
				}
			}
		}
		tries--;
	}
	if (candidate_entity != 0 && e->x5c != candidate_entity->entity_id) {
		out->type = 7;
		out->entity_id = candidate_entity->entity_id;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a8b70 */
/* ADDRESS: GOLDDETL 0x00496ec0 */
/* ADDRESS: GOLDDE 0x004a8a50 */
int ai_CheckLawActionPredicate(int unused1, int actor, char* ctx, int unused4, char* out)
{
	GM_LAW_ENTRY st;

	if (gm_GetLawEntry(*(int*) (ctx + 4), &st) && st.check(actor, st.id, (int*) &ctx)) {
		if ((int) ctx != st.value && (int) ctx >= st.minimum && (int) ctx <= st.maximum) {
			out[0] = 0x11;
			*(int*) (out + 4) = st.id;
			*(int*) (out + 8) = (int) ctx;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00496f40 */
/* ADDRESS: GOLDDE 0x004a8ad0 */
int ai_CheckAction01cPredicate(char* unused1, char* actor, char* ctx, char* unused4, char* out)
{
	int mask;
	int idx;

	if (*(int*) (actor + 0x194) < 3) {
		return 0;
	}
	mask = actor[9] ? 0xf00501 : 0xf00502;
	if (ai_SelectRankedCandidates(actor, 1, &mask, 0, gm_RandomMod(0x40), &idx) == 0) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) =
		((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(unsigned short) idx].entity_id;
	*(int*) (out + 8) = min(max(gm_RandomMod(*(int*) (actor + 0x194) / 2), 1), 5);
	return 1;
}

/* ADDRESS: GOLDDETL 0x00497060 */
/* ADDRESS: GOLDDE 0x004a8bf0 */
int ai_CheckAction01dPredicate(void)
{
	return gm_RandomMod(4) == 0;
}

#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004a8d30 */
/* ADDRESS: GOLD 0x004a8c10 */
/* ADDRESS: GOLDDE 0x004a8c10 */
int ai_PrivilegeAction33AlwaysAllowed(void)
{
	return 1;
}
#else
int ai_PrivilegeAction33AlwaysAllowed(void);
#endif

/* ADDRESS: GOLDTL 0x004a8d40 */
/* ADDRESS: GOLDDETL 0x00497080 */
/* ADDRESS: GOLDDE 0x004a8c20 */
int ai_CheckUseTrankPredicate(int unused, char* entity)
{
	if (*(unsigned int*) (entity + 4) % 4 == (unsigned int) ((*(int*) &gm_ClockTimestampNow) % 4) &&
		*(unsigned int*) (entity + 4) % 8 ==
			(unsigned int) ((unsigned short) (*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) % 8)) {
		return gm_RandomMod(4) == 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004a8c80 */
/* ADDRESS: GOLDTL 0x004a8da0 */
/* ADDRESS: GOLDDETL 0x004970e0 */
/* ADDRESS: GOLDDE 0x004a8c80 */
int ai_CheckAction025Predicate(int unused1, int actor, int unused3, int unused4, char* out)
{
	unsigned short ids[2];
	int lim[2];

	lim[0] = 0xf00500;
	lim[1] = 0xf00500;
	if (!ai_SelectRankedCandidates((void*) actor, 2, lim, 0, gm_RandomMod(0x40), ids)) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[ids[0]].entity_id;
	*(int*) (out + 8) = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[ids[1]].entity_id;
	return 1;
}

/* ADDRESS: GOLD 0x004a8d20 */
/* ADDRESS: GOLDTL 0x004a8e40 */
/* ADDRESS: GOLDDETL 0x00497180 */
/* ADDRESS: GOLDDE 0x004a8d20 */
int ai_CheckAction027Predicate(int unused1, char* e, int unused3, int unused4, char* out)
{
	int lim;
	unsigned short id;

	if (*(int*) (e + 0x194) < 3) {
		return 0;
	}
	lim = 0xf00500;
	if (!ai_SelectRankedCandidates(e, 1, &lim, 0.0f, (float) gm_RandomMod(0x12) + 32.0f, &id)) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id;
	return 1;
}

/* ADDRESS: GOLDTL 0x004a8ed0 */
/* ADDRESS: GOLDDETL 0x00497210 */
/* ADDRESS: GOLDDE 0x004a8db0 */
int ai_CheckAction028Predicate(char* unused1, char* actor, char* unused3, char* unused4, char* out)
{
	int found;
	char* q;
	ENTITY_RECORD* t;
	int i;
	int n;
	F8 f;

	f.mask = 0x807d4190;
	f.b = 1;
	if (ai_FeudTargetEntity != 0) {
		((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(ai_FeudTargetEntity, 4, f, 0, 100.0f, &found);
	}
	if (found == -1 && ((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
							ai_FindEntityInFavorRange)(actor, 6, f, 0, gm_RandomMod(0x20) + 32.0f, &found) == 0) {
		return 0;
	}
	q = gm_StartFilteredEntitySearch(1, 1, found);
	if (q == 0) {
		return 0;
	}
	t = 0;
	i = gm_RandomMod(0x300);
	for (n = 0x300; n != 0;) {
		if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].home_building_ptr == q &&
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state == 0) {
			t = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
			break;
		}
		n--;
		i = (i + 1) % 0x300;
	}
	if (t == 0) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = t->entity_id;
	*(int*) (out + 8) = ((BUILDING_RECORD*) q)->entity_id.s32;
	return 1;
}

/* ADDRESS: GOLDTL 0x004a9000 */
/* ADDRESS: GOLDDETL 0x00497340 */
/* ADDRESS: GOLDDE 0x004a8ee0 */
int ai_CheckAction029Predicate(int unused, char* e)
{
	if (gm_MapEntityStatRange(*(unsigned char*) (e + 0x164)) == 7 && gm_RandomMod(3) != 0) {
		return 1;
	}
	return gm_RandomMod(4) == 0;
}

/* ADDRESS: GOLDDETL 0x00497380 */
/* ADDRESS: GOLDDE 0x004a8f20 */
int ai_CheckAction02aPredicate(char* unused1, char* e, char* ctx, char* unused2, char* out)
{
	unsigned short idx[2];
	int mask[2];
	float d1;
	float d2;

	mask[0] = 0xf00500;
	mask[1] = 0xf00500;
	if (((int (*)(char*, int, int*, float, float, unsigned short*))
			 ai_SelectRankedCandidates)(e, 2, mask, 33.0f, gm_RandomMod(0x18) + 77.0f, idx) == 0) {
		return 0;
	}
	d1 = gm_CalcEntityFavor(idx[0], idx[1], 1);
	d2 = gm_CalcEntityFavor(idx[1], idx[0], 1);
	if (!(d1 > 60.0f) || !(d2 > 60.0f)) {
		out[0] = 7;
		*(int*) (out + 4) = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx[0]].entity_id;
		*(int*) (out + 8) = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx[1]].entity_id;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a9150 */
/* ADDRESS: GOLDDETL 0x00497490 */
/* ADDRESS: GOLDDE 0x004a9030 */
int ai_CheckAction02bPredicate(int a, char* e, int b, char* out)
{
	int n;
	int h;

	if (*(int*) (e + 0x194) < 2) {
		return 0;
	}
	n = gm_CountStraftatenForEntity(*(int*) (e + 4));
	if (n <= 0) {
		return 0;
	}
	h = *(int*) (e + 0x194) / 2;
	if (h >= n) {
		h = n;
	}
	*(int*) (out + 0x10) = h;
	return 1;
}

/* ADDRESS: GOLD 0x004a9080 */
/* ADDRESS: GOLDTL 0x004a91a0 */
/* ADDRESS: GOLDDETL 0x004974e0 */
/* ADDRESS: GOLDDE 0x004a9080 */
int ai_CheckAction02cPredicate(int unused1, char* e, int unused3, int unused4, char* out)
{
	int d[32];
	int ids[32];
	int remaining;
	int i;
	int count;
	int threshold;
	ENTITY_SLOT* p;

	threshold = gm_RandomMod(4) + 2;
	if (e[0x166] == 0xd) {
		return 0;
	}
	count = gm_CollectFrequentCrimeTargets(ids, d, *(unsigned short*) e);
	if (!count) {
		return 0;
	}
	i = 0;
	remaining = count;
	do {
		if (d[i] >= threshold) {
			p = gm_LookupEntityRecordById(ids[i]);
			if (p && p->entity_state.c != 0xf && p->health.c && p->f_166.c != 0xd && p->f_166.c != 0x1b &&
				p->f_166.c != 0xf && p->f_166.c != 0x15) {
				out[0] = 7;
				*(int*) (out + 4) = p->entity_id.s32;
				return 1;
			}
		}
		remaining--;
		i = (i + 1) % count;
	} while (remaining);
	return 0;
}

/* ADDRESS: GOLD 0x004a9150 */
/* ADDRESS: GOLDTL 0x004a9270 */
/* ADDRESS: GOLDDETL 0x004975b0 */
/* ADDRESS: GOLDDE 0x004a9150 */
int ai_CheckAction02dPredicate(int unused, char* actor)
{
	if (*(int*) (actor + 0x194) >= 8 &&
		*(unsigned int*) (actor + 4) % 4 == (unsigned int) ((*(int*) &gm_ClockTimestampNow) % 4) &&
		gm_RandomMod(4) == 0) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004a91a0 */
/* ADDRESS: GOLDTL 0x004a92c0 */
/* ADDRESS: GOLDDETL 0x00497600 */
/* ADDRESS: GOLDDE 0x004a91a0 */
int ai_PreparePrivWerbung(int unused1, char* actor, int ctx, int unused4, char* out)
{
	unsigned short ids[12];
	HE_ACTION_RECORD* p;
	int n;
	int kind;

	if ((*(int*) &gm_ClockTimestampNow) % 4 == (*(int*) (actor + 4) & 3) &&
		!gm_LookupEntityRecordById(*(int*) (actor + 0x5c))) {
		for (p = he_StartHandlungSearch(1, 0, 0x41); p; p = he_fn_Handlung()) {
			if (p->f_b0 == *(int*) (actor + 4) || p->f_ac.s32 == *(int*) (actor + 4)) {
				return 0;
			}
		}
		kind = (actor[9] ? -1 : 0) + 0xc0140a;
		n = gm_FindSimilarEntities((unsigned short*) actor, 0xc, kind, 30.0f, 100.0f, (unsigned short*) ids);
		if (n) {
			out[0] = 7;
			*(int*) (out + 4) =
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[ids[gm_RandomMod(n)]].entity_id;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004a9280 */
/* ADDRESS: GOLDTL 0x004a93a0 */
/* ADDRESS: GOLDDETL 0x004976e0 */
/* ADDRESS: GOLDDE 0x004a9280 */
int ai_PreparePriv0x03(int unused1, char* actor, int unused2, int unused3, char* out)
{
	int d[32];
	int ids[32];
	int remaining;
	int i;
	int count;
	int thr;
	ENTITY_SLOT* candidate;

	thr = gm_RandomMod(8) + 5;
	if (actor[0x166] == 0xd) {
		return 0;
	}
	count = gm_CollectFrequentCrimeTargets(ids, d, *(unsigned short*) actor);
	if (count <= 0) {
		return 0;
	}
	i = 0;
	remaining = count;
	do {
		if (d[i] >= thr) {
			candidate = gm_LookupEntityRecordById(ids[i]);
			if (candidate && candidate->entity_state.c != 0xf && candidate->health.c && candidate->f_166.c != 0xd &&
				candidate->f_166.c != 0x1b && candidate->f_166.c != 0xf && candidate->f_166.c != 0x15) {
				out[0] = 7;
				*(int*) (out + 4) = candidate->entity_id.s32;
				return 1;
			}
		}
		remaining--;
		i = (i + 1) % count;
	} while (remaining);
	return 0;
}

/* ADDRESS: GOLD 0x004a9350 */
/* ADDRESS: GOLDTL 0x004a9470 */
/* ADDRESS: GOLDDETL 0x004977b0 */
/* ADDRESS: GOLDDE 0x004a9350 */
int ai_PreparePrivErpressung(int unused1, char* actor, int unused3, int unused4, char* out)
{
	Info info;
	int d[32];
	int ids[32];
	int n;
	int i;
	int k;
	ENTITY_SLOT* target;

	if (*(int*) (actor + 0x194) < 2 || (*(int*) (actor + 0x1c8) & 0x100)) {
		return 0;
	}
	n = gm_CollectFrequentCrimeTargets(ids, d, *(unsigned short*) actor);
	if (n <= 0) {
		return 0;
	}
	i = 0;
	k = n;
	do {
		if (d[i] >= 4) {
			target = gm_LookupEntityRecordById(ids[i]);
			if (target && !(target->f_1c8.s32 & 0x200) && amt_GetRoleTemplate(target->f_166.u8, &info) &&
				info.level >= 4) {
				out[0] = 7;
				*(int*) (out + 4) = target->entity_id.s32;
				return 1;
			}
		}
		k--;
		i = (i + 1) % n;
	} while (k);
	return 0;
}

/* ADDRESS: GOLDTL 0x004a9540 */
/* ADDRESS: GOLDDETL 0x00497880 */
/* ADDRESS: GOLDDE 0x004a9420 */
int ai_PreparePrivFurchtEinfloessen(int unused1, char* actor, int unused3, int unused4, char* out)
{
	int filterMask;
	unsigned short targetId;

	if (*(int*) (actor + 0x194) < 2) {
		return 0;
	}
	filterMask = 0xf00500;
	if (!ai_SelectRankedCandidates(actor, 1, &filterMask, 0.0f, (float) gm_RandomMod(0x20) + 40.0f, &targetId)) {
		return 0;
	}
	if (!he_HasNoActiveEvent04b(
			actor,
			((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[targetId])
		)) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[targetId].entity_id;
	return 1;
}

/* ADDRESS: GOLDTL 0x004a9600 */
/* ADDRESS: GOLDDETL 0x00497940 */
/* ADDRESS: GOLDDE 0x004a94e0 */
int ai_PreparePrivBeleidigung(int unused1, char* actor, int unused3, int unused4, char* out)
{
	int mask;
	unsigned short targetId;
	float duelScore;

	if (*(int*) (actor + 0x194) >= 3 && !(*(int*) (actor + 0x1c8) & 0x400)) {
		mask = 0xf00500;
		if (ai_SelectRankedCandidates(actor, 1, &mask, 0.0f, (float) gm_RandomMod(0x20) + 18.0f, &targetId) &&
			!(((Ent_ai_PreparePrivWerbung*) &(
				   (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			   )[targetId])
				  ->flags &
			  0x400)) {
			duelScore = gm_CalcSkillDuelScore(
				actor,
				(char*) &((Ent_ai_PreparePrivWerbung*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[targetId],
				3
			);
			if (gm_RandomFloat01() + duelScore >= 1.0f) {
				out[0] = 7;
				*(int*) (out + 4) = ((Ent_ai_PreparePrivWerbung*) &(
										 (ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									 )[targetId])
										->seed;
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004a95d0 */
/* ADDRESS: GOLDTL 0x004a96f0 */
/* ADDRESS: GOLDDETL 0x00497a30 */
/* ADDRESS: GOLDDE 0x004a95d0 */
int ai_CheckAction031Predicate(int unused1, char* e, int unused3, int unused4, char* out)
{
	int lim;
	unsigned short id;

	if (*(int*) (e + 0x1cc) & 0x80000) {
		return 0;
	}
	lim = 0xf00d00;
	if (!((int (*)(char*, int, int*, float, float, unsigned short*))
			  ai_SelectRankedCandidates)(e, 1, &lim, 20.0f, (float) gm_RandomMod(0x20) + 32.0f, &id)) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id;
	return 1;
}

/* ADDRESS: GOLDTL 0x004a9780 */
/* ADDRESS: GOLDDETL 0x00497ac0 */
/* ADDRESS: GOLDDE 0x004a9660 */
int ai_CheckDunkleEckePredicate(int unused1, char* entity, int unused3, int unused4, char* out)
{
	int searchFilter;
	unsigned short id;

	if (*(int*) (entity + 0x1cc) & 0x40000) {
		return 0;
	}
	if (*(int*) (entity + 0x194) < 8) {
		return 0;
	}
	searchFilter = 0xf00d00;
	if (!ai_SelectRankedCandidates(entity, 1, &searchFilter, 0.0f, (float) gm_RandomMod(0x10) + 18.0f, &id)) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = (&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])->entity_id;
	return 1;
}

/* ADDRESS: GOLDDETL 0x00497b60 */
/* ADDRESS: GOLDDE 0x004a9700 */
int ai_CheckAction035Predicate(char* unused, char* entity, char* ctx, char* unused2, char* out)
{
	int id;
	float favor_score;
	char* candidate_entities[6];
	OFFICE_SLOT office_slots[6];
	int office_slot_count;
	int office_slot_index;
	int candidate_index;
	int remaining_candidates;
	char* candidate_entity;

	if (*(int*) (entity + 0x1c8) & 0x100) {
		return 0x20;
	}
	if (*(int*) (entity + 0x194) < 4) {
		return 0x20;
	}
	if (*(int*) ctx == 1) {
		id = *(int*) (entity + 4);
	}
	else if (*(int*) ctx == 2 && *(char**) (ctx + 0x21c) != 0) {
		id = *(int*) (*(char**) (ctx + 0x21c) + 4);
	}
	else {
		return 0;
	}
	office_slot_count = amt_FindOfficeSlotsByKind(4, 6, office_slots);
	for (office_slot_index = 0; office_slot_index < office_slot_count; office_slot_index++) {
		candidate_entities[office_slot_index] = gm_LookupEntityRecordById(office_slots[office_slot_index].mplayerid);
	}
	for (office_slot_index = office_slot_count; office_slot_index < 6; office_slot_index++) {
		candidate_entities[office_slot_index] = 0;
	}
	candidate_index = gm_RandomMod(6);
	for (remaining_candidates = 6; remaining_candidates != 0;) {
		candidate_entity = candidate_entities[candidate_index];
		if (candidate_entity != 0 && id != *(int*) (candidate_entity + 4)) {
			favor_score = gm_CalcEntityFavor(*(unsigned short*) candidate_entity, *(unsigned short*) entity, 1);
			if (gm_RandomMod(0x10) + 16.0f > favor_score) {
				candidate_entity = candidate_entities[candidate_index];
				if (candidate_entity == 0 || *(int*) (entity + 0x5c) == *(int*) (candidate_entity + 4)) {
					return 0;
				}
				out[0] = 7;
				*(int*) (out + 4) = *(int*) (candidate_entity + 4);
				return 1;
			}
		}
		remaining_candidates--;
		candidate_index = (candidate_index + 1) % 6;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00497ce0 */
/* ADDRESS: GOLDDE 0x004a9880 */
int ai_SelectAction037Target(char* unused1, char* e, char* context, char* unused2, char* out)
{
	int id;
	float d;
	char* cands[6];
	OFFICE_SLOT recs[6];
	int n;
	int i;
	int k;
	int tries;
	char* c;

	if (*(int*) (e + 0x1c8) & 0x100) {
		return 0x20;
	}
	if (*(int*) (e + 0x194) < 4) {
		return 0x20;
	}
	if (*(int*) context == 1) {
		id = *(int*) (e + 4);
	}
	else if (*(int*) context == 2 && *(char**) (context + 0x21c) != 0) {
		id = *(int*) (*(char**) (context + 0x21c) + 4);
	}
	else {
		return 0;
	}
	n = amt_FindOfficeSlotsByKind(5, 6, recs);
	for (i = 0; i < n; i++) {
		cands[i] = gm_LookupEntityRecordById(recs[i].mplayerid);
	}
	for (i = n; i < 6; i++) {
		cands[i] = 0;
	}
	k = gm_RandomMod(6);
	for (tries = 6; tries != 0;) {
		c = cands[k];
		if (c != 0 && id != *(int*) (c + 4)) {
			d = gm_CalcEntityFavor(*(unsigned short*) c, *(unsigned short*) e, 1);
			if (gm_RandomMod(0x10) + 16.0f > d) {
				c = cands[k];
				if (c == 0 || *(int*) (e + 0x5c) == *(int*) (c + 4)) {
					return 0;
				}
				out[0] = 7;
				*(int*) (out + 4) = *(int*) (c + 4);
				return 1;
			}
		}
		tries--;
		k = (k + 1) % 6;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a9b20 */
/* ADDRESS: GOLDDETL 0x00497e60 */
/* ADDRESS: GOLDDE 0x004a9a00 */
int ai_SelectPrivilegeAction(char* unused0, char* actorEntity, int unused2, char* ctx, int unused4)
{
	sel_ctx c;
	int ids1[19];
	int ids2[19];
	int i;
	int n1;
	int n2 = 0;
	int id;
	int sel;
	HE_ACTION_RECORD* e;
	int r;

	memset(&c, 0, sizeof(c));
	c.found = 0;
	if (*(int*) (actorEntity + 0x1c8) & 0x100) {
		e = he_StartHandlungSearch(1, 0, 0x45);
		while (e != 0) {
			if (e->f_ac.s32 == *(int*) (actorEntity + 4)) {
				c.found = (int) gm_LookupEntityRecordById(e->f_b0);
				break;
			}
			e = he_fn_Handlung();
		}
	}
	if (*ctx == 0) {
		*(int*) c.text = 1;
		n1 = 0;
		for (i = 0; i < 19; i++) {
			if (gm_CheckPrivilege(ai_PrivilegeIds[i], actorEntity, (int) &c) & 2) {
				ids1[n1] = ai_PrivilegeIds[i];
				n1++;
			}
		}
		if (c.found != 0) {
			*(int*) c.text = 2;
			n2 = 0;
			for (i = 0; i < 19; i++) {
				if (gm_CheckPrivilege(ai_PrivilegeIds[i], actorEntity, (int) &c) & 2) {
					ids2[n2] = ai_PrivilegeIds[i];
					n2++;
				}
			}
		}
		if (n1 != 0) {
			r = 0;
			if (n2 != 0) {
				r = gm_RandomMod(2);
			}
		}
		else {
			if (n2 == 0) {
				return 0;
			}
			r = 1;
		}
		if (r == 0) {
			*(int*) c.text = 1;
			id = ids1[gm_RandomMod(n1)];
			sel = 3;
			if (!(gm_CheckPrivilege(id, actorEntity, (int) &c) & 2)) {
				return 0;
			}
		}
		else {
			*(int*) c.text = 2;
			id = ids2[gm_RandomMod(n2)];
			sel = 4;
			if (!(gm_CheckPrivilege(id, actorEntity, (int) &c) & 2)) {
				return 0;
			}
		}
		*ctx = 0x10;
		*(int*) (ctx + 4) = id;
		*(int*) (ctx + 8) = sel;
	}
	else if (*ctx == 0x10) {
		id = *(int*) (ctx + 4);
		*(int*) c.text = 1;
		if (gm_CheckPrivilege(id, actorEntity, (int) &c) & 2) {
			*(int*) (ctx + 8) = 3;
		}
		else {
			*(int*) c.text = 2;
			if (!(gm_CheckPrivilege(id, actorEntity, (int) &c) & 2)) {
				return 0;
			}
			*(int*) (ctx + 8) = 4;
		}
	}
	else {
		return 0;
	}
	r = 0;
	switch (id) {
	case 0x12:
		r = ai_CheckAction012Predicate((int) unused0, (void*) actorEntity, (void*) &c, (int) ctx, (void*) unused4);
		break;
	case 0x13:
	case 0x14:
		r = ai_CheckLawActionPredicate((int) unused0, (int) actorEntity, (void*) &c, (int) ctx, (void*) unused4);
		break;
	case 0x1c:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction01cPredicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x1d:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction01dPredicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x21:
#if defined(REBREW_GOLDDETL)
		r = ((int (*)(char*, char*, int, char*, int))
				 gm_AlwaysAllowSpecialObjectUse)(unused0, actorEntity, (int) &c, ctx, unused4);
#else
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_PrivilegeAction33AlwaysAllowed)(unused0, actorEntity, (int) &c, ctx, unused4);
#endif
		break;
	case 0x24:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckUseTrankPredicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x25:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction025Predicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x27:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction027Predicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x28:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction028Predicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x29:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction029Predicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x2a:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction02aPredicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x2b:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction02bPredicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x2c:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction02cPredicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x2d:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction02dPredicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x31:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction031Predicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x32:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckDunkleEckePredicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x35:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_CheckAction035Predicate)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	case 0x37:
		r = ((int (*)(char*, char*, int, char*, int))
				 ai_SelectAction037Target)(unused0, actorEntity, (int) &c, ctx, unused4);
		break;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00498400 */
/* ADDRESS: GOLDDE 0x004a9fa0 */
int ai_ExecuteAmtAction(char* entity, char* cmd, char* params)
{
	Query query;
	HE_ACTION_RECORD* r;
	int k;

	if (*cmd != 0x10) {
		return 0;
	}
	memset(&query, 0, sizeof(query));
	query.p = 0;
	if ((*(int*) (entity + 0x1c8) & 0x100) && *(int*) (cmd + 8) == 4) {
		for (r = he_StartHandlungSearch(1, 0, 0x45); r != 0; r = he_fn_Handlung()) {
			if (r->f_ac.s32 == *(int*) (entity + 4)) {
				break;
			}
		}
		if (r == 0) {
			return 0;
		}
		query.p = gm_LookupEntityRecordById(r->f_b0);
	}
	query.kind = *(int*) (cmd + 8);
	k = *(int*) (cmd + 4);
	switch (k) {
	case 0x13:
	case 0x14:
		query.a = *(int*) (params + 4);
		query.b = *(int*) (params + 8);
		break;
	case 0x1c:
		query.c = *(int*) (params + 4);
		query.a = *(int*) (params + 8);
		break;
	case 0x27:
		query.c = *(int*) (params + 4);
		break;
	case 0x25:
	case 0x28:
	case 0x2a:
		query.c = *(int*) (params + 4);
		query.d = *(int*) (params + 8);
		break;
	case 0x2b:
		query.a = *(int*) (cmd + 0x10);
		break;
	case 0x12:
	case 0x2c:
	case 0x31:
	case 0x32:
	case 0x35:
	case 0x37:
		query.c = *(int*) (params + 4);
		break;
	case 0x1d:
	case 0x21:
	case 0x24:
	case 0x29:
	case 0x2d:
		break;
	default:
		return 0;
	}
	return !(gm_CheckPrivilege(k, (void*) entity, (int) &query) & 0x60);
}

/* ADDRESS: GOLDTL 0x004aa240 */
/* ADDRESS: GOLDDETL 0x00498580 */
/* ADDRESS: GOLDDE 0x004aa120 */
unsigned int ai_SelectPrivTarget(int unused0, int entity, int unused2, char* request, int extraOut)
{
	SAVE_REC rec;
	int ids2[3];
	int ids1[3];
	int i;
	int n1;
	int n2;
	int id;
	int sel;
	HE_ACTION_RECORD* q;
	int pick;
	int r;

	memset(&rec, 0, sizeof rec);
	n2 = 0;
	rec.ptr = 0;
	if (*(int*) (entity + 0x1c8) & 0x100) {
		q = he_StartHandlungSearch(1, 0, 0x45);
		while (q) {
			if (q->f_ac.s32 == *(int*) (entity + 4)) {
				rec.ptr = gm_LookupEntityRecordById(q->f_b0);
				break;
			}
			q = he_fn_Handlung();
		}
	}
	if (*request == 0) {
		rec.type = 1;
		n1 = 0;
		for (i = 0; i < 3; i++) {
			if (gm_CheckPrivilege(ai_PrivTargetIds[i], (void*) entity, (int) &rec) & 2) {
				ids1[n1] = ai_PrivTargetIds[i];
				n1++;
			}
		}
		if (rec.ptr != 0) {
			rec.type = 2;
			n2 = 0;
			for (i = 0; i < 3; i++) {
				if (gm_CheckPrivilege(ai_PrivTargetIds[i], (void*) entity, (int) &rec) & 2) {
					ids2[n2] = ai_PrivTargetIds[i];
					n2++;
				}
			}
		}
		if (n1 != 0) {
			pick = 0;
			if (n2 != 0) {
				pick = gm_RandomMod(2);
			}
		}
		else {
			if (n2 == 0) {
				return 0;
			}
			pick = 1;
		}
		if (pick == 0) {
			rec.type = 1;
			id = ids1[gm_RandomMod(n1)];
			sel = 3;
			if (!(gm_CheckPrivilege(id, (void*) entity, (int) &rec) & 2)) {
				return 0;
			}
		}
		else {
			rec.type = 2;
			id = ids2[gm_RandomMod(n2)];
			sel = 4;
			if (!(gm_CheckPrivilege(id, (void*) entity, (int) &rec) & 2)) {
				return 0;
			}
		}
		r = 0;
		*request = 0x10;
		*(int*) (request + 4) = id;
		*(int*) (request + 8) = sel;
	}
	else if (*request == 0x10) {
		id = *(int*) (request + 4);
		rec.type = 1;
		if (gm_CheckPrivilege(id, (void*) entity, (int) &rec) & 2) {
			*(int*) (request + 8) = 3;
		}
		else {
			rec.type = 2;
			if (!(gm_CheckPrivilege(id, (void*) entity, (int) &rec) & 2)) {
				return 0;
			}
			*(int*) (request + 8) = 4;
		}
	}
	else {
		return 0;
	}
	switch (id) {
	case 0:
		r = ai_PreparePrivWerbung(unused0, (char*) entity, (int) &rec, (int) request, (char*) extraOut);
		break;
	case 3:
		r = ai_PreparePriv0x03(unused0, (char*) entity, (int) &rec, (int) request, (char*) extraOut);
		break;
	case 4:
		r = ai_PreparePrivErpressung(unused0, (char*) entity, (int) &rec, (int) request, (char*) extraOut);
		break;
	case 7:
		r = ai_PreparePrivFurchtEinfloessen(unused0, (char*) entity, (int) &rec, (int) request, (char*) extraOut);
		break;
	case 8:
		r = ai_PreparePrivBeleidigung(unused0, (char*) entity, (int) &rec, (int) request, (char*) extraOut);
		break;
	}
	return r;
}

/* ADDRESS: GOLD 0x004aa430 */
/* ADDRESS: GOLDTL 0x004aa550 */
/* ADDRESS: GOLDDETL 0x00498890 */
/* ADDRESS: GOLDDE 0x004aa430 */
int ai_DispatchPrivilege(unsigned short* actor, char* request, char* context)
{
	char privilege_label[0x40];
	char privilege_query[0x220];
	char npc_selection_text[0x100];
	HE_ACTION_RECORD* matching_action;
	unsigned char privilege_result;

	if (*request != 0x10) {
		return 0;
	}
	memset(privilege_query, 0, sizeof(privilege_query));
	*(int*) (privilege_query + 0x21c) = 0;
	if ((*(int*) ((char*) actor + 0x1c8) & 0x100) && *(int*) (request + 8) == 4) {
		matching_action = he_StartHandlungSearch(1, 0, 0x45);
		while (matching_action != 0) {
			if (matching_action->f_ac.s32 == *(int*) ((char*) actor + 4)) {
				*(int*) (privilege_query + 0x21c) = (int) gm_LookupEntityRecordById(matching_action->f_b0);
				break;
			}
			matching_action = he_fn_Handlung();
		}
		if (matching_action == 0) {
			return 0;
		}
	}
	*(int*) privilege_query = *(int*) (request + 8);
	switch (*(int*) (request + 4)) {
	case 0:
		sprintf(privilege_label, "prva_WERBUNG");
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	case 3:
		sprintf(privilege_label, "prva_ANKLAGE_ERHEBEN");
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	case 4:
		sprintf(privilege_label, "prva_ERPRESSUNG");
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	case 7:
		sprintf(privilege_label, "prva_FURCHT_EINFLOESSEN");
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	case 8:
		sprintf(privilege_label, "prva_BELEIDIGUNG");
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	default:
		return 0;
	}
	sprintf(npc_selection_text, "NPC %s <%i> w\xe4hlt %s", actor + 0x18, (int) *actor, privilege_label);
	privilege_result = gm_CheckPrivilege(*(int*) (request + 4), actor, (int) privilege_query);
	return 0 == (privilege_result & 0x60);
}

/* ADDRESS: GOLDDETL 0x004989e0 */
/* ADDRESS: GOLDDE 0x004aa580 */
int ai_SelectPamphletTarget(char* actor, char* unused, char* out)
{
	int cnt;
	int mask;
	int idx;

	cnt = 0;
	if (*(int*) (actor + 0x194) < 1) {
		return 0;
	}
	mask = 0xf00500;
	if (ai_SelectRankedCandidates(actor, 1, &mask, 0, gm_RandomMod(0x40), &idx) == 0) {
		return 0;
	}
	if (he_CountEntityActions(
			(unsigned short*) actor,
			(char*) ((ENTITY_RECORD*) &(
				(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
			)[(unsigned short) idx]),
			&cnt
		) == 0) {
		return 0;
	}
	if (he_HasNoActiveAction0x88(
			((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*)
														   spiel_ActorSlots.gm_EntitySlotTable))[(unsigned short) idx]),
			actor
		) == 0) {
		return 0;
	}
	if (cnt > 3) {
		return 0;
	}
	if (gm_RandomFloat01() < cnt * 0.25f) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) =
		((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(unsigned short) idx].entity_id;
	return 1;
}

/* ADDRESS: GOLD 0x004aa6a0 */
/* ADDRESS: GOLDTL 0x004aa7c0 */
/* ADDRESS: GOLDDETL 0x00498b00 */
/* ADDRESS: GOLDDE 0x004aa6a0 */
int ai_SelectDrohenTarget(char* entity, char* res, char* out)
{
	int d[32];
	int ids[32];
	int vb[2]; /* holds the double result of gm_CalcEntityFavor; an aligned double local forces an EBP frame */
	int remaining;
	int i;
	int count;
	int r;
	ENTITY_SLOT* target;

	if (*(int*) (entity + 0x194) < 2) {
		return 0;
	}
	count = gm_CollectFrequentCrimeTargets(ids, d, *(unsigned short*) entity);
	if (!count) {
		return 0;
	}
	i = gm_RandomMod(count);
	remaining = count;
	do {
		target = gm_LookupEntityRecordById(ids[i]);
		if (!target) {
			return 0;
		}
		if (!he_HasNoActiveAction0x2e(entity, (char*) target)) {
			return 0;
		}
		*(double*) vb = gm_CalcEntityFavor(*(unsigned short*) entity, target->entity_index.u16, 1);
		r = gm_RandomMod(0x3d) & 0xffff;
		if ((double) r + 20.0 > *(double*) vb) {
			r = gm_RandomMod(4) & 0xffff;
			if (d[i] < r + 2) {
				out[0] = 7;
				*(int*) (out + 4) = target->entity_id.s32;
				*(int*) (out + 0x10) = target->entity_index.u16;
				*(int*) (res + 8) =
					(((unsigned short (*)(unsigned short)) gm_RandomMod)(*(unsigned short*) &d[i]) & 0xffff) + 1;
				*(int*) (res + 0x10) = gm_RandomMod(3) & 0xffff;
				return 1;
			}
		}
		remaining--;
		i = (i + 1) % count;
	} while (remaining);
	return 0;
}

/* ADDRESS: GOLDTL 0x004aa920 */
/* ADDRESS: GOLDDETL 0x00498c60 */
/* ADDRESS: GOLDDE 0x004aa800 */
int ai_SelectAnschwaerzenTargets(short* entity, int unused, char* result)
{
	unsigned short dst;
	unsigned short ids[4];
	unsigned short src;
	float f;

	ids[0] = 0xffff;
	ids[1] = 0xffff;
	ids[2] = 0xffff;
	ids[3] = 0xffff;
	if (*(int*) ((char*) entity + 0x194) < 3) {
		return 0;
	}
	ids[0] = *entity;
	if (gm_FindEntityCandidate(entity, 0xf00500, 4, (char*) ids, 0.0f, (float) (gm_RandomMod(0x10) + 33.0), &src) ==
		0) {
		return 0;
	}
	ids[1] = src;
	if (gm_FindEntityCandidate(entity, 0xf00500, 4, (char*) ids, 50.0f, 100.0f, &dst) == 0) {
		return 0;
	}
	result[0] = 7;
	*(int*) (result + 4) =
		*(int*) (((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[src]) + 4);
	f = gm_CalcSkillDuelScore(
		(char*) entity,
		((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[src]),
		4
	);
	if (!(gm_RandomFloat01() + f >= 1.0f)) {
		return 0;
	}
	*(int*) (result + 8) =
		*(int*) (((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[dst]) + 4);
	return 1;
}

/* ADDRESS: GOLDTL 0x004aaa60 */
/* ADDRESS: GOLDDETL 0x00498da0 */
/* ADDRESS: GOLDDE 0x004aa940 */
int aip_ExecPamphlet(char* actor, int unused, char* x)
{
	char msg[0xf8];
	ENTITY_SLOT* target;

	(void) unused;

	if (x[0] != 7) {
		return 0;
	}
	target = gm_LookupEntityRecordById(*(int*) (x + 4));
	if (!target) {
		return 0;
	}
	gm_StartFilteredEntitySearch(1, 5, 0xa);
	msg[4] = 0x35;
	msg[0x36] = 2;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_35*) msg)->f_58 = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_35*) msg)->f_5c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_35*) msg)->f_60 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_35*) msg)->f_64 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg[0x6d] = gm_RandomMod(0x1d);
	((HE_MESSAGE_35*) msg)->f_68 = target->entity_id.s32;
	cm_SendLogAction("aip_ExecPamphlet");
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd("aip_ExecPamphlet");
	return 1;
}

/* ADDRESS: GOLDTL 0x004aab30 */
/* ADDRESS: GOLDDETL 0x00498e70 */
/* ADDRESS: GOLDDE 0x004aaa10 */
int aip_ExecDrohen(char* actor, int unused, char* x)
{
	char msg[0xf8];
	float f;
	ENTITY_SLOT* target;

	(void) unused;

	if (x[0] != 7) {
		return 0;
	}
	target = gm_LookupEntityRecordById(*(int*) (x + 4));
	if (!target) {
		return 0;
	}
	cm_SendLogAction("aip_ExecDrohen");
	f = gm_CalcSkillDuelScore(actor, (char*) target, 4);
	if (gm_RandomFloat01() + f >= 1.0f) {
		msg[4] = 0x2e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = target->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		msg[0x36] = 2;
		*(int*) (msg + 0x5c) = *(int*) (actor + 4);
		*(int*) (msg + 0x58) = target->entity_id.s32;
		cm_SendCopyEntityData(msg);
	}
	cm_RequestModifyHealth(*(int*) (actor + 4), -2);
	cm_SendTraceEnd("aip_ExecDrohen");
	return 1;
}

/* ADDRESS: GOLDTL 0x004aac00 */
/* ADDRESS: GOLDDETL 0x00498f40 */
/* ADDRESS: GOLDDE 0x004aaae0 */
int aip_ExecAnschwaerzen(char* actor, int unused, char* x)
{
	char msg[0xf8];

	(void) unused;

	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (x + 8);
	*(int*) (msg + 0x5c) = *(int*) (actor + 4);
	*(int*) (msg + 0x58) = *(int*) (x + 4);
	*(int*) (msg + 0x60) = *(int*) (x + 8);
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	msg[4] = 0x2f;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	cm_SendLogAction("aip_ExecAnschwaerzen");
	cm_SendCopyEntityData(msg);
	cm_RequestModifyHealth(*(int*) (actor + 4), -3);
	cm_SendTraceEnd("aip_ExecAnschwaerzen");
	return 1;
}

/* ADDRESS: GOLDTL 0x004aacb0 */
/* ADDRESS: GOLDDETL 0x00498ff0 */
/* ADDRESS: GOLDDE 0x004aab90 */
int ai_CompareOfficeCandidates(
	unsigned short* subjectEntity,
	unsigned short* candidateA,
	unsigned short* candidateB,
	int* comparisonOut
)
{
	float d2;
	float q2;
	float d3;
	float q3;
	float s2;
	float s3;

	*comparisonOut = 0;
	if (subjectEntity == candidateB) {
		return 0;
	}
	if (subjectEntity == candidateA) {
		return 1;
	}
	d2 = (gm_CalcEntityFavor(*candidateA, *subjectEntity, 1));
	q2 = gm_GetEntitySkill((char*) candidateA, 4);
	d3 = (gm_CalcEntityFavor(*candidateB, *subjectEntity, 1));
	q3 = gm_GetEntitySkill((char*) candidateB, 4);
	s2 = (q2 * 0.34 + d2 * 0.66);
	s3 = (q3 * 0.34 + d3 * 0.66);
	if (gm_HasActiveSpecialObject(candidateA, 0x2be) != 0) {
		d2 += 0.2f;
	}
	if (gm_HasActiveSpecialObject(candidateB, 0x2be) != 0) {
		d3 += 0.2f;
	}
	if (abs((d2 - d3)) * 0.66 > abs((q2 - q3)) * 0.33) {
		*comparisonOut = 1;
	}
	else {
		*comparisonOut = 2;
	}
	if (s2 - 5.0f > s3) {
		return 1;
	}
	if (s3 - 5.0f > s2) {
		return 0;
	}
	return 2;
}

/* SIZE 0x18 */
/* ADDRESS: GOLDTL 0x004aae50 */
/* ADDRESS: GOLDDETL 0x00499190 */
/* ADDRESS: GOLDDE 0x004aad30 */
int ai_SelectOfficeCandidate(int officeKey, unsigned short* referenceId, int* candidateIds, int* unusedOut)
{
	float score[4];
	char* candidates[4];
	struct OFFICE_SLOT_INFO info;
	float bonus;
	float best;
	char* candidate;
	int i;
	int tie;
	int idx;
	int k;

	*unusedOut = 0;
	if (amt_FindOfficeSlotByKey(officeKey, &info) == 0) {
		return -1;
	}
	for (i = 0; i < 4; i++) {
		candidate = gm_LookupEntityRecordById(candidateIds[i]);
		candidates[i] = candidate;
		if (candidate != 0 && amt_GetOfficeAffinity((unsigned char*) candidate, info.kind, &bonus) != 0) {
			score[i] = gm_CalcEntityFavor(((ENTITY_SLOT*) candidate)->entity_index.u16, *referenceId, 1) + bonus;
			if (gm_HasActiveSpecialObject(candidate, 0x2be) != 0) {
				score[i] += 0.2f;
			}
			if ((((ENTITY_SLOT*) candidate)->entity_flags.s32 & 0x400000) != 0) {
				score[i] -= 0.2f;
			}
		}
		else {
			score[i] = -1000.0f;
		}
	}
	best = -10.0f;
	tie = 0;
	idx = -1;
	for (i = 0; i < 4; i++) {
		if (candidates[i] != 0 && score[i] > best) {
			best = score[i];
			tie = 0;
			idx = i;
		}
		else if (candidates[i] != 0 && score[i] == best) {
			tie = 1;
		}
	}
	if (idx < 0) {
		return -1;
	}
	if (tie == 0) {
		return *(int*) (candidates[idx] + 4);
	}
	idx = -1;
	i = gm_RandomMod(4);
	for (k = 4; k != 0; k--, i = (i + 1) % 4) {
		if (score[i] == best && candidates[i] != 0) {
			idx = i;
			break;
		}
	}
	if (idx < 0) {
		return -1;
	}
	return *(int*) (candidates[idx] + 4);
}

/* ADDRESS: GOLDTL 0x004ab010 */
/* ADDRESS: GOLDDETL 0x00499350 */
/* ADDRESS: GOLDDE 0x004aaef0 */
int ai_FindDunkleEckeTarget(unsigned short* actor, AM_METHOD_RESULT* first_out, AM_METHOD_RESULT* second_out)
{
	BUILDING_RECORD* building;
	OBJECT_INSTANCE* room;

	for (building =
			 ((BUILDING_RECORD * (*)(int, int, int, int, int) ) gm_StartFilteredEntitySearch)(2, 4, *actor, 5, 0x16);
		 building;
		 building = gm_FindNextFilteredEntity()) {
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[building->type.u8].level > 1) {
			room = gm_QueryEntities(building->object_list_head.s32, 1, 0, 0x120);
			if (room && gm_QueryEntities(room->children, 1, 0, 0x12c) &&
				!((HE_ACTION_RECORD * (*)(int, int, int, int, int) )
					  he_StartHandlungSearch)(2, 0, 0x74, 3, building->entity_id.s32)) {
				first_out->type = 4;
				first_out->object = building->entity_id.s32;
				second_out->type = 1;
				second_out->object = room->entity_id.s32;
				return 1;
			}
		}
	}
	return 0;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x00499410 */
/* ADDRESS: GOLDDE 0x004aafb0 */
int ai_DispatchDunkleEcke(char* actor, char* target, char* secondary)
{
	MsgF8 m;
	int flen;
	MsgF8* fdest;

	flen = sizeof(m);
	fdest = &m;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fdest);
		int fill_len_ = (int) (flen);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, fdest       ; edi = destination
		mov ebx, flen        ; ebx = byte count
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
	m.type = 0x74;
	m.mode = 2;
	m.from = *(int*) (actor + 4);
	m.to = *(int*) (target + 4);
	m.stamp.a = (*(int*) &gm_ClockTimestampNow);
	m.stamp.b = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	m.stamp.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	m.stamp.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	m.to2 = *(int*) (target + 4);
	m.with = *(int*) (secondary + 4);
	cm_SendCopyEntityData((char*) &m);
	gm_ModifyHealth(*(int*) (actor + 4), -1);
	return 1;
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x004ab1a0 */
/* ADDRESS: GOLDDETL 0x004994e0 */
/* ADDRESS: GOLDDE 0x004ab080 */
int ai_FindDunkleEckeStraftat(unsigned short* subject, AM_METHOD_RESULT* firstMessage, AM_METHOD_RESULT* secondMessage)
{
	Rec18 rec;
	int found[16];
	int* pair;
	int total;
	int val;
	int n;
	int i;
	int k;
	int tries;
	int g;
	unsigned int out2;
	unsigned int out1;
	unsigned char* ent;
	unsigned char* obj;

	if ((*(unsigned int*) ((char*) subject + 0x1cc) & 0x2000000) == 0) {
		g = *(unsigned int*) ((char*) &gm_ClockTimestampNow + 0x4);
		if ((unsigned short) g >= 0x15 && (g & 0xffff) % 3 == *(unsigned int*) ((char*) subject + 4) % 3) {
			total = gm_AccumulateTyped2(subject);
			for (k = 0; k < 16; k++) {
				found[k] = 0;
			}
			n = 0;
			ent = gm_StartFilteredEntitySearch(1, 5, 0x16);
			if (ent != 0) {
				do {
					if (*(unsigned short*) (ent + 0x27) != 0xffff && *(unsigned short*) (ent + 0x27) != *subject &&
						((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*ent].level > 1 &&
						(obj = (unsigned char*) gm_QueryEntities(*(unsigned int*) (ent + 0x5d), 1, 0, 0x120)) != 0 &&
						(obj = (unsigned char*) gm_QueryEntities(*(unsigned int*) (obj + 0x14), 1, 0, 300)) != 0) {
						found[n * 2] = (int) ent;
						found[n * 2 + 1] = (int) obj;
						n++;
					}
					ent = (unsigned char*) gm_FindNextFilteredEntity();
				} while (ent != 0);
				if (n != 0) {
					k = gm_RandomMod(n) & 0xffff;
					pair = &found[k * 2];
					i = gm_RandomMod(3);
					ent = (unsigned char*) pair[0];
					obj = (unsigned char*) pair[1];
					tries = 3;
					do {
						if (gm_GetStraftatEvidenceOffer(
								*(unsigned int*) (obj + 0x1c + i * 4),
								(void*) ((unsigned int) *(unsigned short*) (ent + 0x27) * 0x21c +
										 ((int) ((char*) &gm_ClockTimestampNow + 0x4) + 0x9c)),
								&val,
								(unsigned short*) &out2,
								&out1
							) != 0 &&
							!((float) total * 0.05f < (float) val)) {
							amt_GetRoleTemplate(
								*(unsigned char*) ((out2 & 0xffff) * 0x21c +
												   ((int) ((char*) &gm_ClockTimestampNow + 0x4) + 0x202)),
								&rec
							);
							if (gm_RandomMod(0xc) > (unsigned short) rec.x8) {
								return 0;
							}
							if ((float) gm_RandomFloat01() < 0.5f) {
								memset(firstMessage, 0, 0x18);
								memset(secondMessage, 0, 0x18);
							}
							else {
								firstMessage->type = 0x13;
								firstMessage->object = *(unsigned int*) (obj + 0x1c + i * 4);
								firstMessage->param = val;
								secondMessage->type = 4;
								secondMessage->object = *(unsigned int*) (ent + 1);
							}
							return 1;
						}
						tries--;
						i = (i + 1) % 3;
					} while (tries != 0);
				}
			}
		}
	}
	return 0;
}

/* SIZE 0x14 */
/* ADDRESS: GOLD 0x004ab2c0 */
/* ADDRESS: GOLDTL 0x004ab3e0 */
/* ADDRESS: GOLDDETL 0x00499720 */
/* ADDRESS: GOLDDE 0x004ab2c0 */
int ai_RequestBuyGood(char* actor, char* good, char* target)
{
	struct BUY_GOOD_MSG msg;
	BUILDING_RECORD* found;
	char* entry;
	int i;

	found = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (target + 4));
	if (found == 0) {
		return 0;
	}
	entry = (char*) gm_QueryEntities(found->object_list_head.s32, 1, 0, 0x120);
	if (entry == 0) {
		return 0;
	}
	entry = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) entry)->children, 1, 0, 0x12c);
	if (entry == 0) {
		return 0;
	}
	for (i = 0; i < 3; i++) {
		if (*(int*) (entry + 0x1c + i * 4) == *(int*) (good + 4)) {
			break;
		}
	}
	if (i == 3) {
		return 0;
	}
	msg.tag = 0x62757920;
	msg.where = found->entity_id.s32;
	msg.who = *(int*) (actor + 4);
	msg.what = *(int*) (good + 4);
	msg.amount = *(int*) (good + 0x10);
	cm_SendLogAction("buy dunkle ecke");
	cm_RequestElectionOrTrade(&msg);
	cm_RequestLinkEvidence(*(int*) (good + 4), *(int*) (actor + 4));
	cm_RequestTransferCurrencyNoKill(
		((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[found->slot_index.u16].entity_id,
		*(int*) (actor + 4),
		0,
		*(int*) (good + 0x10)
	);
	cm_SendTraceEnd("buy dunkle ecke");
	return 1;
}

#if defined(REBREW_GOLDDETL)
int ai_PrivilegeAction33AlwaysAllowed(void)
{
	return 1;
}
#endif
