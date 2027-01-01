/* clang-format off */
#define gm_CalcProzessBasePenalty gm_CalcProzessBasePenalty_in_header
#include <string.h>
#include "Units/units_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
typedef struct TRIAL_EVENT_VIEW {
	int event_kind;
	float severity;
	int unknown_08;
	char unknown_0c[8];
	int accuser_id;
	int accused_id;
	int judge_id;
	char unknown_20[8];
	int torturer_id;
	char unknown_2c[0x18];
	int unknown_44;
	int unknown_48;
} TRIAL_EVENT_VIEW;
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* GOLDTL 0x664260: 7 entries looked up by key. */
typedef struct {
	int key;
	int mult;
	float b;
	float c;
} GM_TORTURE_MULTIPLIER;
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#undef gm_CalcProzessBasePenalty
/* clang-format on */

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Deal {
	int price;
	int tax;
	int active;
	unsigned char* seller;
	int x10;
	int seller_id;
	char pad18[0x10];
	int x28;
	int x2c;
	unsigned char* buyer;
	int x34;
	int buyer_id;
	char pad3c[0x10];
	int x4c;
	int x50;
	int x54;
} Deal;

typedef struct {
	char pad0[0xc];
	void* first_player;
	unsigned char first_card_count;
	char pad11[3];
	int f14;
	unsigned char first_card_values[0x10];
	int first_strategy_mode;
	char pad2c[4];
	void* second_player;
	unsigned char second_card_count;
	char pad35[3];
	int f38;
	unsigned char second_card_values[0x10];
	int second_strategy_mode;
} BLACKJACK_STATE;

/* SIZE 0x110 */
typedef struct Unit {
	unsigned short id;
	char pad2[0x1a];
	float bonus;
	char pad20[4];
	int base;
	char pad28[0xe4];
	float mood;
} Unit;

typedef struct Action {
	int event_type;
	float amount;
	int fields_08[4];
	int entity_id;
} Action;

typedef struct AI_LEVEL_TRAINING_MSG {
	int f0;                     /* 0x00 */
	unsigned char message_type; /* 0x04 */
	char pad5[3];
	int candidate_entity_id; /* 0x08 */
	int fc;                  /* 0x0c */
	char pad10[0x18];
	int f28;            /* 0x28 */
	int f2c;            /* 0x2c */
	int f30;            /* 0x30 */
	unsigned short f34; /* 0x34 */
	unsigned char f36;  /* 0x36 */
	char pad37[0x21];
	int selected_entity_id;      /* 0x58 */
	unsigned char range_stat_id; /* 0x5c */
	char pad5d[3];
	int wealth_score; /* 0x60 */
	char pad64[0x94];
} AI_LEVEL_TRAINING_MSG;
typedef struct Player {
	char pad0[0x40];
	int x;
	int y;
	char pad48[0x2f4 - 0x48];
} Player;

/* SIZE 0x2f4 */
typedef struct STUDIUM_OFFER {
	int tuition_cost;
	int stat_id;
	int goal_stat_id;
} STUDIUM_OFFER;

/* SIZE 0x21c */
typedef struct {
	unsigned short slot;
	unsigned char type;
	char pad3;
	int id;
	char pad8[0x214];
} BANQUET_ENTITY;

/* SIZE 0x8 */
typedef struct {
	BANQUET_ENTITY* ent;
	int value;
} BANQUET_GUEST;

/* SIZE 0x34 */
typedef struct {
	BANQUET_ENTITY* ent;
	BANQUET_GUEST members[4];
	unsigned a;
	unsigned b;
	int text;
	unsigned char count;
} BANQUET_PARTY;

typedef BANQUET_PARTY Party;

unsigned short gm_RandomMod(int n);
double gm_RandomFloat01(void);
int gm_AmountToUnits(int a, unsigned char k);
int gm_ConvertUnitsToAmount(int a, unsigned char k);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void* gm_LookupEntityRecordById(int id);
int amt_GetAmtProtByAmtType(int kind, int* out);
int amt_GetAmtGroupByClass(int kind, int max, void* out);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
unsigned int amt_SelectPlayer(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
void cm_AppendPacketFieldDelta(int a, int b, int offset, void* value);
void cm_RequestChangeAttribute(void);
int cut_rnd(int);
int ob_PotionActive(char* entity, int objId);

HE_ACTION_RECORD* he_ff_Handlung(int, int, int, int, int);
unsigned char gm_GetRangeStatId(int, int);
void cm_SendCopyEntityData(AI_LEVEL_TRAINING_MSG*);
float gm_GetTileDistance(int x0, int y0, int x1, int y1);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
int prv_EvalPriv(int index, char* entity, int context);
GM_TORTURE_MULTIPLIER* gm_LookupTortureRecord(int key);

/* Dice value and stage that go together. */
const int gm_ValidDiceStageTable[9][2] = {
	{0, 1},
	{1, 2},
	{1, 3},
	{1, 4},
	{2, 2},
	{2, 3},
	{2, 4},
	{3, 3},
	{3, 4},
};
/* Cumulated probability of the six faces for each skill tier. */
const float ai_DiceFaceProbabilities[5][6] = {
	{0.2f, 0.3787f, 0.5444f, 0.711f, 0.8999f, 1.0f},
	{0.19f, 0.3565f, 0.5222f, 0.6898f, 0.8666f, 1.0f},
	{0.1678f, 0.3343f, 0.5f, 0.6676f, 0.8444f, 1.0f},
	{0.1456f, 0.311f, 0.4888f, 0.6442f, 0.8222f, 1.0f},
	{0.1234f, 0.2998f, 0.4666f, 0.622f, 0.8111f, 1.0f},
};
const GM_TORTURE_MULTIPLIER gm_TortureMultipliers[7] = {
	{0, 10, 20.0f, 40.0f},
	{1, 13, 40.0f, 60.0f},
	{2, 16, 60.0f, 80.0f},
	{3, 19, 80.0f, 100.0f},
	{4, 23, 100.0f, 120.0f},
	{5, 27, 120.0f, 140.0f},
	{6, 32, 140.0f, 160.0f},
};
unsigned char gm_WirtshausGuestScratch[540] = {0};

/* ADDRESS: GOLDTL 0x00492590 */
/* ADDRESS: GOLDDETL 0x00481440 */
/* ADDRESS: GOLD 0x00492fc0 */
/* ADDRESS: GOLDDE 0x00492fd0 */
int ain_WSSetupAIPlayer(int kind)
{
	float tab[15];
	float r;
	int row;
	int i;
	int col;
	float* threshold;
	int cs;
	int resultBits;
	int sel;
	volatile int v;
	int bl;
	unsigned char sex;

	tab[0] = 0.2f;
	tab[1] = 0.55f;
	tab[2] = 0.85f;
	tab[3] = 0.95f;
	tab[4] = 1.0f;
	tab[5] = 0.1f;
	tab[6] = 0.4f;
	tab[7] = 0.7f;
	tab[8] = 0.9f;
	tab[9] = 1.0f;
	tab[10] = 0.05f;
	tab[11] = 0.25f;
	tab[12] = 0.55f;
	tab[13] = 0.8f;
	tab[14] = 1.0f;

	r = gm_RandomFloat01();
	if (kind == 1) {
		row = 0;
	}
	else {
		row = (kind != 2) + 1;
	}
	i = 0;
	threshold = tab + row * 5;
	do {
		i++;
		if (r <= *threshold) {
			v = i;
			break;
		}
		threshold++;
	} while (i < 5);
	if (row == 1) {
		cs = gm_RandomMod(3);
	}
	else if (row == 0) {
		cs = gm_RandomMod(2);
	}
	else {
		cs = row - gm_RandomMod(2);
	}
	r = gm_RandomFloat01();
	col = 0;
	do {
		if (r <= tab[cs * 5 + col]) {
			resultBits = (col + 1) * 0x100;
			break;
		}
		col++;
	} while (col < 5 || (resultBits = v, 0));
	memset(gm_WirtshausGuestScratch, 0, 0x21c);
	sex = gm_RandomMod(2);
	gm_WirtshausGuestScratch[9] = sex;
	if (sex == 0) {
		strncpy(
			(char*) (gm_WirtshausGuestScratch + 0x30),
			txt_TextTable.txt_TextEntries[679 + (gm_RandomMod(0xbf) & 0xffff)],
			0xf
		);
	}
	else {
		strncpy(
			(char*) (gm_WirtshausGuestScratch + 0x30),
			txt_TextTable.txt_TextEntries[TXT_FEMALE_NAMES + (gm_RandomMod(0x70) & 0xffff)],
			0xf
		);
	}
	switch (v) {
	case 1:
		bl = 0x15;
		sel = 0x2a;
		break;
	case 2:
		bl = 0x15;
		sel = 0x3f;
		break;
	case 3:
		bl = 0x3f;
		sel = 0x3f;
		break;
	case 4:
		bl = 0x69;
		sel = 0x3f;
		break;
	case 5:
		bl = 0xa8;
		sel = 0x54;
		break;
	}
	for (i = 0; i < 5; i++) {
		gm_WirtshausGuestScratch[0x80 + i] = (gm_RandomMod(sel) + bl + 1);
	}
	col = v;
	gm_WirtshausGuestScratch[2] = 10;
	return resultBits | col;
}

/* ADDRESS: GOLD 0x004931f0 */
/* ADDRESS: GOLDTL 0x004927c0 */
/* ADDRESS: GOLDDETL 0x00481670 */
/* ADDRESS: GOLDDE 0x00493200 */
int ain_InitWuerfelspiel(unsigned char* e, Deal* o, int kind)
{
	ENTITY_TABLE_ENTRY* d;
	int k;
	int pr;
	double x;

	d = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (e));
	if (e == 0 || e[2] != 6 || o == 0) {
		return 0;
	}
	if (kind != 1 && kind != 2 && kind != 4) {
		return 0;
	}
	o->price = 0;
	k = ain_WSSetupAIPlayer(kind);
	o->x54 = 0;
	pr = gm_AmountToUnits(gm_CalcPersonWealth(((ENTITY_SLOT*) e)->entity_index.u16), gm_ActiveTownIndex);
	x = pr;
	if (10000.0 > x) {
		x = 10000.0;
	}
	x = x / (log10(x) + 1.0) * 0.1f;
	o->price = gm_ConvertUnitsToAmount((x * (kind * 0.25f)), gm_ActiveTownIndex);
	o->tax = (o->price * 0.1f);
	o->x28 = 0;
	o->x2c = 0;
	o->x4c = 0;
	o->x50 = 0;
	if ((float) gm_RandomFloat01() > d->tavern_deal_bias) {
		o->seller = e;
		o->seller_id = 0xffff;
		o->buyer = gm_WirtshausGuestScratch;
		o->buyer_id = k;
		d->tavern_deal_bias = (float) gm_RandomFloat01() * 0.11f + d->tavern_deal_bias + 0.2f;
	}
	else {
		o->buyer = e;
		o->buyer_id = 0xffff;
		o->seller = gm_WirtshausGuestScratch;
		o->seller_id = k;
		d->tavern_deal_bias = d->tavern_deal_bias - 0.2f - (float) gm_RandomFloat01() * 0.11f;
	}
	o->active = 1;
	return 1;
}

/* ADDRESS: GOLD 0x00493380 */
/* ADDRESS: GOLDTL 0x00492950 */
/* ADDRESS: GOLDDETL 0x00481800 */
/* ADDRESS: GOLDDE 0x00493390 */
int ain_WSCommandPossible(char* p, int entity, int stage)
{
	int value;
	int e;

	if (entity == *(int*) (p + 0xc)) {
		value = *(int*) (p + 0x28);
	}
	else if (entity == *(int*) (p + 0x30)) {
		value = *(int*) (p + 0x4c);
	}
	else {
		return 0;
	}
	for (e = (int) (&gm_ValidDiceStageTable[0][1]); e < (int) (&gm_ValidDiceStageTable[0][1]) + 0x48; e += 8) {
		if (*(int*) (e - 4) == value && *(int*) e == stage) {
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00481840 */
/* ADDRESS: GOLDDE 0x004933d0 */
int ain_WSUpdateCommandStatus(char* p, int entity, int stage)
{
	int* slot;
	int i;

	if (entity == *(int*) (p + 0xc)) {
		slot = (int*) (p + 0x28);
	}
	else if (entity == *(int*) (p + 0x30)) {
		slot = (int*) (p + 0x4c);
	}
	else {
		return 0;
	}
	for (i = 0; i < 9; i++) {
		if (gm_ValidDiceStageTable[i][0] == *slot && gm_ValidDiceStageTable[i][1] == stage) {
			*slot = gm_ValidDiceStageTable[i][1];
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004929e0 */
/* ADDRESS: GOLDDETL 0x00481890 */
/* ADDRESS: GOLDDE 0x00493420 */
void ain_WSEvalWurf(char* gameContext, char* playerEntity, int initialRoll)
{
	unsigned char* dice;
	unsigned char* diceCount;
	char* entity;
	const float* tab;
	const float* p;
	unsigned char skillTier;
	int mode;
	int i;
	int n0;
	int n1;
	int n2;
	int tier;
	int sum;
	int off;
	int val;
	float skill;

	if (playerEntity == *(char**) (gameContext + 0xc)) {
		dice = (unsigned char*) (gameContext + 0x18);
		diceCount = (unsigned char*) (gameContext + 0x10);
	}
	else if (playerEntity == *(char**) (gameContext + 0x30)) {
		dice = (unsigned char*) (gameContext + 0x3c);
		diceCount = (unsigned char*) (gameContext + 0x34);
	}
	else {
		{
			char* playerEntity;
			dice = (unsigned char*) *(volatile char**) &playerEntity;
		}
		{
			char* playerEntity;
			diceCount = (unsigned char*) *(volatile char**) &playerEntity;
		}
	}
	entity = playerEntity;
	skill = gm_GetEntitySkill(entity, 2);
	skillTier = ((int) (skill * 100.0f) / 20);
	if (skillTier >= 4) {
		skillTier = 4;
	}
	if (initialRoll != 0) {
		float r1;
		mode = gm_RandomMod(3);
		*diceCount = 3;
		if (skill > 0.8888f) {
			tier = (gm_RandomMod(0x10) == 0) ? 3 : 2;
		}
		else if (skill > 0.5555f) {
			tier = (gm_RandomMod(0x10) == 0) ? 2 : 1;
		}
		else if (skill > 0.3333f) {
			tier = (gm_RandomMod(4) == 0) ? 1 : 0;
		}
		else {
			tier = (gm_RandomMod(8) == 0) ? 1 : 0;
		}
		r1 = gm_RandomFloat01();
		for (i = 0; i < 6; i++) {
			if (r1 <= ai_DiceFaceProbabilities[skillTier][i]) {
				n0 = i + 1;
				break;
			}
		}
		r1 = gm_RandomFloat01();
		for (i = 0; i < 6; i++) {
			if (r1 <= ai_DiceFaceProbabilities[skillTier][i]) {
				n1 = i + 1;
				break;
			}
		}
		r1 = gm_RandomFloat01();
		for (i = 0; i < 6; i++) {
			if (r1 <= ai_DiceFaceProbabilities[skillTier][i]) {
				n2 = i + 1;
				break;
			}
		}
		dice[0] = n0;
		dice[1] = n1;
		dice[2] = n2;
		if (n0 == n1 && n0 == n2) {
			return;
		}
		if (tier == 0) {
			return;
		}
		if (mode == 0) {
			i = 0;
			while (i < 3 && tier != 0) {
				dice[i] = dice[i] + 1 > 6 ? 6 : dice[i] + 1;
				i++;
				tier--;
			}
		}
		else if (mode == 1) {
			int minIdx;
			val = 6;
			minIdx = -1;
			for (i = 0; i < 3; i++) {
				if (val > dice[i]) {
					minIdx = i;
					val = dice[i];
				}
			}
			if (minIdx <= -1) {
				return;
			}
			dice[minIdx] = dice[minIdx] + tier > 6 ? 6 : dice[minIdx] + tier;
		}
		else {
			int idx = gm_RandomMod(3);
			dice[idx] = dice[idx] + tier > 6 ? 6 : dice[idx] + tier;
		}
	}
	else {
		float r2;
		int die;
		skill = gm_GetEntitySkill(entity, 0);
		r2 = gm_RandomFloat01();
		i = 0;
		sum = 0;
		val = *diceCount;
		while (i < val) {
			sum += dice[i];
			i++;
		}
		if (skill > 0.66) {
			if (sum > 12) {
				off = -1;
			}
			else if (sum < 6) {
				off = 1;
			}
			else {
				off = gm_RandomMod(3) - 1;
			}
		}
		else if (skill > 0.44) {
			if (sum > 13) {
				off = -1;
			}
			else if (sum < 5) {
				off = 1;
			}
			else {
				off = gm_RandomMod(3) - 1;
			}
		}
		else {
			if (sum > 14) {
				off = -1;
			}
			else if (sum < 4) {
				off = 1;
			}
			else {
				off = gm_RandomMod(3) - 1;
			}
		}
		tab = ai_DiceFaceProbabilities[skillTier];
		for (i = 0, p = tab; i < 6; i++, p++) {
			if (r2 <= *p) {
				val = off + i + 1;
				if (6 <= val) {
					goto clamp_hi;
				}
				if (val > 1) {
					if (val < 6) {
						goto clamp_store;
					}
				clamp_hi:
					val = 6;
				}
				else {
					val = 1;
				}
			clamp_store:
				die = val;
				break;
			}
		}
		dice[*diceCount] = die;
		*diceCount = *diceCount + 1;
	}
}

/* ADDRESS: GOLDTL 0x00492d60 */
/* ADDRESS: GOLDDETL 0x00481c10 */
/* ADDRESS: GOLDDE 0x004937a0 */
int ain_WSExecCommand(int* p, char* q, int kind)
{
	if (!ain_WSCommandPossible((char*) p, (int) q, kind)) {
		return 0;
	}
	switch (kind) {
	case 1:
		if (q[2] == 6) {
			cm_RequestTransferCurrencyNoKill(-1, *(int*) (q + 4), 0, *p);
		}
		p[0x15] += *p;
		ain_WSEvalWurf((char*) p, q, 1);
		ain_WSUpdateCommandStatus((char*) p, (int) q, kind);
		return 1;
	case 2:
		if (q[2] == 6) {
			cm_RequestTransferCurrencyNoKill(-1, *(int*) (q + 4), 0, p[1]);
		}
		p[0x15] += p[1];
		ain_WSEvalWurf((char*) p, q, 0);
		ain_WSUpdateCommandStatus((char*) p, (int) q, kind);
		return 1;
	case 3:
		if (q[2] == 6) {
			cm_RequestTransferCurrencyNoKill(-1, *(int*) (q + 4), 0, p[1]);
		}
		p[0x15] += p[1];
		ain_WSUpdateCommandStatus((char*) p, (int) q, kind);
		return 1;
	case 4:
		ain_WSUpdateCommandStatus((char*) p, (int) q, kind);
		return 1;
	default:
		return 0;
	}
}

/* SIZE 0x50 */
/* ADDRESS: GOLDTL 0x00492e50 */
/* ADDRESS: GOLDDETL 0x00481d00 */
/* ADDRESS: GOLDDE 0x00493890 */
int ain_WS_AIEvalCommand(BLACKJACK_STATE* blackjack_state, char* player)
{
	int hand_total;
	int count;
	unsigned char* self_card_values;
	int strategy_mode;
	unsigned char self_card_count;
	unsigned char other_card_count;
	int extra;
	int card_index;
	int points_to_seventeen;
	int count_below_six;
	float scaled_hand_total;
	float draw_threshold;

	if (*(unsigned char*) (player + 2) != '\n') {
		return 0;
	}
	if ((void*) player == blackjack_state->first_player) {
		strategy_mode = blackjack_state->first_strategy_mode;
		count = blackjack_state->f14 & 0xff;
		self_card_count = blackjack_state->first_card_count;
		self_card_values = blackjack_state->first_card_values;
		other_card_count = blackjack_state->second_card_count;
		extra = 0;
	}
	else if ((void*) player == blackjack_state->second_player) {
		strategy_mode = blackjack_state->second_strategy_mode;
		count = blackjack_state->f38 & 0xff;
		self_card_count = blackjack_state->second_card_count;
		self_card_values = blackjack_state->second_card_values;
		other_card_count = blackjack_state->first_card_count;
		extra = 1;
	}
	else {
		return 0;
	}
	for (card_index = 0, hand_total = 0; (int) self_card_count > card_index; card_index++) {
		hand_total += self_card_values[card_index];
	}
	switch (strategy_mode) {
	case 0:
		return 1;
	case 1:
	case 2:
		points_to_seventeen = 17 - hand_total;
		if (points_to_seventeen >= 6) {
			return 2;
		}
		if (points_to_seventeen == 0) {
			return 3;
		}
		draw_threshold = ((1.0f - (float) count * 0.2f) * 0.25f + 1.0f) * ((float) points_to_seventeen * 0.16666667f);
		if (draw_threshold > (float) gm_RandomFloat01()) {
			return 2;
		}
		return 3;
	case 3:
		scaled_hand_total = (float) (hand_total + extra) * 0.05882353f;
		if (scaled_hand_total >= 1.0f) {
			return 3;
		}
		count_below_six = 6 - count;
		if ((float) count_below_six >= scaled_hand_total - (float) other_card_count * 3.5f) {
			return 3;
		}
		return 4;
	}
	return 0;
}

/* ADDRESS: GOLD 0x00493a30 */
/* ADDRESS: GOLDDE 0x00493a40 */
void ain_WS_UpdateStatus(unsigned char* game)
{
	int state;
	int left;
	int right;
	int i;
	int triples_left;
	int triples_right;

	left = 0;
	state = *(int*) (game + 8);
	triples_left = 0;
	triples_right = 0;
	right = 0;
	if (state == 1) {
		*(int*) (game + 8) = 2;
		return;
	}
	if (state == 2) {
		if (game[0x18] == game[0x19] && game[0x18] == game[0x1a]) {
			triples_left = game[0x18] + game[0x19] + game[0x1a];
		}
		if (game[0x3c] == game[0x3d] && game[0x3c] == game[0x3e]) {
			triples_right = game[0x3c] + game[0x3d] + game[0x3e];
		}
		if (triples_left > triples_right) {
			*(int*) (game + 8) = 5;
			return;
		}
		if (triples_right > 0) {
			*(int*) (game + 8) = 6;
			return;
		}
		if (*(int*) (game + 0x28) == 4) {
			*(int*) (game + 8) = 6;
			return;
		}
		*(int*) (game + 8) = (*(int*) (game + 0x4c) == 4) ? 5 : 3;
		return;
	}
	for (i = 0; i < game[0x10]; i++) {
		left += game[0x18 + i];
	}
	for (i = 0; i < game[0x34]; i++) {
		right += game[0x3c + i];
	}
	if (state == 3) {
		if (left > 17 || *(int*) (game + 0x28) == 4) {
			*(int*) (game + 8) = 6;
		}
		else if (*(int*) (game + 0x28) == 3 && *(int*) (game + 0x4c) == 3) {
			*(int*) (game + 8) = 5 + (left <= right);
		}
		else {
			*(int*) (game + 8) = 4;
		}
	}
	else if (state == 4) {
		if (right > 17 || *(int*) (game + 0x4c) == 4) {
			*(int*) (game + 8) = 5;
		}
		else if (*(int*) (game + 0x28) == 3 && *(int*) (game + 0x4c) == 3) {
			*(int*) (game + 8) = 5 + (left <= right);
		}
		else {
			*(int*) (game + 8) = 3;
		}
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004931a0 */
int gm_RollSkill3Contest(char* a, char* b)
{
	double da;
	float p;

	da = gm_GetEntitySkill(a, 3);
	p = (da - gm_GetEntitySkill(b, 3) * 0.5 + 0.1f);
	if ((float) gm_RandomFloat01() > p) {
		return 0;
	}
	return 1;
}

#endif
/* ADDRESS: GOLDTL 0x00493200 */
/* ADDRESS: GOLDDETL 0x00482050 */
/* ADDRESS: GOLD 0x00493bd0 */
/* ADDRESS: GOLDDE 0x00493be0 */
int ai_SelectThemaPredigt(char* actorEntity, char* sermonObj)
{
	char* pick;
	int roll;
	unsigned char drive_id;
	char b;

	pick = 0;
	roll = gm_RandomMod(3);
	if (actorEntity == 0 || sermonObj == 0) {
		return 0;
	}
	drive_id = ((const ENTITY_RECORD_VIEW*) actorEntity)->current_drive_id;
	if (drive_id == 0 || *(int*) (actorEntity + 0x194) < 2) {
		return 0;
	}
	if (drive_id == 7) {
		char slots[0x90];
		int rec[6];
		int count;
		int left;
		int index;
		int r;
		float f;

		if (*(unsigned char*) (actorEntity + 0x166) == 0) {
			goto other;
		}
		if (amt_GetAmtProtByAmtType(*(unsigned char*) (actorEntity + 0x166), rec) == 0) {
			return 0;
		}
		count = amt_GetAmtGroupByClass(rec[1], 6, slots);
		if (count == 0) {
			return 0;
		}
		index = gm_RandomMod(count);
		left = count;
		do {
			r = *(int*) (slots + index * 24 + 4);
			if (*(int*) (actorEntity + 4) != r) {
				pick = gm_LookupEntityRecordById(r);
				if (pick != 0) {
					f = gm_CalcEntityFavor(*(unsigned short*) actorEntity, ((ENTITY_SLOT*) pick)->entity_index.u16, 1);
					r = gm_RandomMod(0x1e);
					if ((float) r + 40.0f > f) {
						break;
					}
					pick = 0;
				}
			}
			left--;
			index = (index + 1) % count;
		} while (left != 0);
	}
	else if (drive_id == 0xa) {
		unsigned int code;
		unsigned int pos;

		code = 0xc00;
		if (amt_SelectPlayer(
				(unsigned short*) actorEntity,
				1,
				&code,
				0.0f,
				(float) gm_RandomMod(0x1e) + 40.0f,
				(unsigned short*) &pos
			) == 0) {
			goto other;
		}
		pick = ((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(pos & 0xffff)]);
	}
	if (pick != 0) {
		b = 1;
		cm_BeginPacketFieldDelta(sermonObj, ((OBJECT_INSTANCE*) sermonObj)->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x1e, pick + 4);
		cm_AppendPacketFieldDelta(1, 1, 0x22, &b);
		b = gm_RandomMod(8);
		cm_AppendPacketFieldDelta(1, 1, 0x1c, &b);
		b = gm_RandomMod(8);
		cm_AppendPacketFieldDelta(1, 1, 0x1d, &b);
		cm_RequestChangeAttribute();
		return 1;
	}

other:
	{
		int m;

		drive_id = ((const ENTITY_RECORD_VIEW*) actorEntity)->current_drive_id;
		if (drive_id != 3 && drive_id != 4 && roll == 0) {
			return 0;
		}
		b = 1;
		m = -1;
		cm_BeginPacketFieldDelta(sermonObj, ((OBJECT_INSTANCE*) sermonObj)->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x1e, &m);
		cm_AppendPacketFieldDelta(1, 1, 0x22, &b);
		b = -1;
		cm_AppendPacketFieldDelta(1, 1, 0x1c, &b);
		cm_AppendPacketFieldDelta(1, 1, 0x1d, &b);
		cm_RequestChangeAttribute();
		return 1;
	}
}

/* ADDRESS: GOLD 0x00493e90 */
/* ADDRESS: GOLDTL 0x004934c0 */
/* ADDRESS: GOLDDETL 0x00482310 */
/* ADDRESS: GOLDDE 0x00493ea0 */
char* gm_SelectEntityHeir(char* entity)
{
	char* pick;
	char* eligible_heirs[5];
	ENTITY_SLOT* t;
	int known_child_count;
	int eligible_heir_count;
	int i;
	int parent_field_index;

	pick = 0;
	eligible_heir_count = 0;
	known_child_count = 0;
	for (i = 0; i < 5; i++) {
		t = gm_LookupEntityRecordById(((int*) ((ENTITY_SLOT*) entity)->pad_68)[i]);
		if (t != 0) {
			known_child_count++;
			if (t->health.u8 > 0 && t->profession_type > 0xb) {
				eligible_heirs[eligible_heir_count] = (char*) t;
				eligible_heir_count++;
			}
		}
	}
	if (eligible_heir_count != 0) {
		pick = eligible_heirs[gm_RandomMod(eligible_heir_count)];
	}
	if (((ENTITY_SLOT*) entity)->entity_state.c == 5) {
		if (pick != 0) {
			return pick;
		}
		if (known_child_count != 0) {
			int cleared_id;

			t = gm_LookupEntityRecordById(((ENTITY_SLOT*) entity)->spouse_entity_id);
			cleared_id = -1;
			if (t != 0) {
				cm_BeginPacketFieldDelta((char*) t, t->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, 0x5c, &cleared_id);
				cm_RequestChangeAttribute();
			}
			for (i = 0; i < 5; i++) {
				t = gm_LookupEntityRecordById(((int*) ((ENTITY_SLOT*) entity)->pad_68)[i]);
				if (t != 0) {
					if (t->mother_entity_id == ((ENTITY_SLOT*) entity)->entity_id.s32) {
						parent_field_index = 1;
					}
					else if (t->father_entity_id == ((ENTITY_SLOT*) entity)->entity_id.s32) {
						parent_field_index = 2;
					}
					else {
						continue;
					}
					cm_BeginPacketFieldDelta((char*) t, t->entity_id.s32);
					cm_AppendPacketFieldDelta(4, 1, parent_field_index * 4 + 0x5c, &cleared_id);
					cm_RequestChangeAttribute();
				}
			}
		}
		return 0;
	}
	t = gm_LookupEntityRecordById(((ENTITY_SLOT*) entity)->spouse_entity_id);
	if (t != 0 && t->health.u8 > 0 && t->entity_state.u8 > 1 && t->entity_state.u8 < 10 &&
		(t->f_1c8.s32 & 0x40000) == 0) {
		return (char*) t;
	}
	if (pick != 0 && ((ENTITY_SLOT*) pick)->entity_state.u8 > 1 && ((ENTITY_SLOT*) pick)->entity_state.u8 < 10) {
		return pick;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00493640 */
/* ADDRESS: GOLDDETL 0x00482490 */
/* ADDRESS: GOLDDE 0x00494020 */
int ai_ShouldConfessTrialTorture(int* trial)
{
	TRIAL_EVENT_VIEW* event;
	unsigned int rounds;
	Unit* accused;
	Unit* judge;
	Unit* accuser;
	float stamina;
	float r;
	float threshold;
	float d1;
	float d2;

	event = (TRIAL_EVENT_VIEW*) trial;
	if (event->severity <= 3.0f) {
		return 0;
	}
	if (event->severity >= 18.0f) {
		return 1;
	}
	rounds = gm_CalcTrialTortureRounds((char*) event);
	accused = gm_LookupEntityRecordById(event->accused_id);
	judge = gm_LookupEntityRecordById(event->judge_id);
	accuser = gm_LookupEntityRecordById(event->accuser_id);
	stamina = accused->base + accused->bonus;
	r = accused->mood - 2.0f;
	if (r > 0.66f) {
		threshold = (rounds * 190);
	}
	else if (r > 0.33f) {
		threshold = (rounds * 90);
	}
	else {
		threshold = (rounds * 70);
	}
	if (threshold > stamina) {
		return 1;
	}
	d1 = gm_CalcEntityFavor(accused->id, judge->id, 1) * 0.01f;
	d2 = gm_CalcEntityFavor(accuser->id, judge->id, 1) * 0.01f;
	if (d1 * 1.1f > d2 * 0.9f && d1 < d2) {
		return 0;
	}
	return gm_RandomMod(2);
}

/* Inferred name; the native caller passes an unused event pointer. */
/* ADDRESS: GOLDDETL 0x00482620 */
/* ADDRESS: GOLDDE 0x004941b0 */
int IsRandomSecondChoice(int* unused_event)
{
	return (short) gm_RandomMod(2) != 0;
}

/* ADDRESS: GOLDDETL 0x00482640 */
/* ADDRESS: GOLDDE 0x004941d0 */
int ai_SelectRandomTorture(void)
{
	return gm_RandomMod(7) & 0xffff;
}

/* ADDRESS: GOLDTL 0x00493800 */
/* ADDRESS: GOLDDETL 0x00482650 */
/* ADDRESS: GOLDDE 0x004941e0 */
int ai_ShouldSpareTrialTorture(TRIAL_EVENT_VIEW* trial)
{
	TRIAL_EVENT_VIEW* event;
	unsigned short* torturerRecord;
	unsigned short* accusedRecord;
	unsigned short* accuserRecord;
	float accusedFavor;
	float accuserFavor;

	event = (TRIAL_EVENT_VIEW*) trial;
	torturerRecord = gm_LookupEntityRecordById(event->torturer_id);
	if (!torturerRecord) {
		return 1;
	}
	accusedRecord = gm_LookupEntityRecordById(event->accused_id);
	accuserRecord = gm_LookupEntityRecordById(event->accuser_id);
	accusedFavor = gm_CalcEntityFavor(*accusedRecord, *torturerRecord, 1);
	accuserFavor = gm_CalcEntityFavor(*accuserRecord, *torturerRecord, 1);
	if (accusedFavor - accuserFavor > 20.0f) {
		return 1;
	}
	if (accuserFavor - accusedFavor > 20.0f) {
		return 0;
	}
	return gm_RandomMod(2);
}

/* ADDRESS: GOLDDETL 0x00482710 */
/* ADDRESS: GOLDDE 0x004942a0 */
int gm_CalcTrialTortureRounds(char* trial)
{
	return (int) MIN(MAX(*(float*) (trial + 4) * 0.25f, 2.0f), 6.0f);
}

/* ADDRESS: GOLDTL 0x00493920 */
/* ADDRESS: GOLDDETL 0x00482770 */
/* ADDRESS: GOLDDE 0x00494300 */
/* ADDRESS: GOLD 0x004942f0 */
int cut_EvaluateTortureStep(char* e)
{
	float delta;
	float t;
	float sum;
	float lim;
	float weight;
	float limit;
	int i;
	char* rec;

	*(int*) (e + 0x48) = 0;
	rec = (char*) gm_LookupTortureRecord(*(int*) (e + 0x38));
	limit = *(float*) (e + 0xc);
	lim = limit * 0.33f;
	i = 0;
	sum = 0.0f;
	if (*(int*) (e + 0x3c) <= 0) {
		goto done;
	}
	for (;;) {
		weight = 0.5f;
		if (*(int*) (e + 0x40) == 0) {
			weight = 1.0f;
		}
		delta = cut_rndfloat() * *(float*) (rec + 0xc) * weight + *(float*) (rec + 8);
		t = sum + delta;
		if (t >= limit) {
			sum = sum + delta;
			if (cut_rnd(4) != 0) {
				sum = sum * 0.75;
			}
			*(int*) (e + 0x48) = 1;
			goto done;
		}
		if (delta > lim) {
			sum = sum + lim;
			*(int*) (e + 0x48) = 1;
			goto done;
		}
		lim = lim * 0.8f;
		i++;
		sum = t;
		if (i >= *(int*) (e + 0x3c)) {
			break;
		}
	}
done:
	*(float*) (e + 0x4c) = -sum;
	return *(int*) (e + 0x48);
}

/* ADDRESS: GOLDTL 0x00493a30 */
/* ADDRESS: GOLDDETL 0x00482880 */
/* ADDRESS: GOLDDE 0x00494410 */
int ai_ShouldAcquitTrial(unsigned short* assessor_entity, char* trial_record)
{
	TRIAL_EVENT_VIEW* trial_event;
	char* accused_entity;
	char* accuser_entity;
	float accuser_favor;
	float accused_favor;
	float accused_duel_score;
	float accuser_duel_score;
	float trial_severity;
	float accuser_total_score;

	trial_event = (TRIAL_EVENT_VIEW*) trial_record;
	if (trial_event->unknown_48 == 1) {
		return 0;
	}
	if (trial_event->unknown_08 == 1) {
		return 0;
	}
	accused_entity = gm_LookupEntityRecordById(trial_event->accused_id);
	accuser_entity = gm_LookupEntityRecordById(trial_event->accuser_id);
	accused_favor = gm_CalcEntityFavor(((ENTITY_SLOT*) accused_entity)->entity_index.u16, *assessor_entity, 1) * 0.01f;
	accuser_favor = gm_CalcEntityFavor(((ENTITY_SLOT*) accuser_entity)->entity_index.u16, *assessor_entity, 1) * 0.01f;
	if (ob_PotionActive(accused_entity, 0x22e) != 0) {
		accused_favor = accused_favor + 0.1f;
		accuser_favor = accuser_favor - 0.1f;
	}
	accused_favor = MIN(MAX(0.0f, accused_favor), 1.0f);
	accuser_favor = MIN(MAX(0.0f, accuser_favor), 1.0f);

	accused_duel_score = gm_CalcSkillDuelScore(accused_entity, (char*) assessor_entity, 4);
	accuser_duel_score = gm_CalcSkillDuelScore(accuser_entity, (char*) assessor_entity, 4);
	trial_severity = trial_event->severity;
	accuser_total_score = accuser_duel_score + trial_severity * trial_severity * 0.0025f;
	if (trial_event->unknown_44 != 0) {
		accused_favor = accused_favor * 1.1f;
		accuser_favor = accuser_favor * 0.9f;
	}
	if (accused_favor + accused_duel_score > accuser_favor + accuser_total_score) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004945b0 */
/* ADDRESS: GOLDDETL 0x00482a30 */
/* ADDRESS: GOLDTL 0x00493be0 */
/* ADDRESS: GOLDDE 0x004945c0 */
int gm_CalcProzessBasePenalty(Action* action)
{
	float f;
	float frac;
	int n;
	int mask;
	char* v;
	int k;

	n = (int) (action->amount - 1.0f);
	f = action->amount;
	frac = f - floor(f);
	v = gm_LookupEntityRecordById(action->entity_id);
	if (frac >= 0.5f) {
		n++;
	}
	if (n < 0) {
		mask = 1;
	}
	else {
		mask = 0;
	}
	switch ((mask - 1) & n) {
	case 0:
	case 1:
	case 2:
	case 3:
		return 0;
	case 4:
	case 5:
		k = 1;
		break;
	case 6:
	case 7:
		k = 2;
		break;
	case 8:
	case 9:
		k = 3;
		break;
	case 10:
	case 11:
		k = 4;
		break;
	case 12:
	case 13:
		k = 5;
		break;
	case 14:
	case 15:
	case 16:
		k = 6;
		break;
	default:
		k = 7;
		break;
	}
	if (ob_PotionActive(v, 0x22e) != 0) {
		k--;
	}
	return k;
}

/* ADDRESS: GOLDTL 0x00493ce0 */
/* ADDRESS: GOLDDETL 0x00482b30 */
/* ADDRESS: GOLDDE 0x004946c0 */
int ai_ChooseProzessSentence(unsigned short* judge_entity, char* trial_record)
{
	GM_LAW_ENTRY law_entry;
	int sentence;
	float favor_threshold_scale;
	float accused_favor;
	char* accused_entity;

	sentence = gm_CalcProzessBasePenalty((Action*) trial_record);
	gm_GetLawEntry(0, &law_entry);
	favor_threshold_scale = (5.0f - law_entry.value) * 0.1f + 0.7f;
	accused_entity = gm_LookupEntityRecordById(*(int*) (trial_record + 0x18));
	accused_favor = gm_CalcEntityFavor(((ENTITY_SLOT*) accused_entity)->entity_index.u16, *judge_entity, 1);
	if (!(accused_favor > favor_threshold_scale * 66.666f)) {
		if (accused_favor > favor_threshold_scale * 33.333f) {
			sentence += 1;
		}
		else {
			sentence += 2;
		}
	}
	if (sentence == 5) {
		if (!accused_entity[0x166]) {
			sentence = 4;
		}
	}
	else if (sentence == 7) {
		if ((unsigned char) accused_entity[0xd] < 2) {
			sentence = 6;
		}
	}
	sentence = sentence > 0 ? sentence : 0;
	if (sentence >= 9) {
		sentence = 9;
	}
	return sentence;
}

/* ADDRESS: GOLDTL 0x00493dc0 */
/* ADDRESS: GOLDDETL 0x00482c10 */
/* ADDRESS: GOLDDE 0x004947a0 */
int gm_CalcTrialCourtFee(unsigned short* accuser, unsigned short* accused)
{
	int x;
	int y;
	double v;

	x = gm_CalcPersonWealth(*accuser);
	y = gm_CalcPersonWealth(*accused);
	v = gm_AmountToUnits(y, gm_ActiveTownIndex) + gm_AmountToUnits(x, gm_ActiveTownIndex);
	if (10000.0 > v) {
		v = 10000.0;
	}
	v = v / (log10(v) + 1.0) * 0.1f;
	return (v * 32);
}

/* ADDRESS: GOLD 0x494820 */
/* ADDRESS: GOLDTL 0x00493e50 */
/* ADDRESS: GOLDDETL 0x00482ca0 */
/* ADDRESS: GOLDDE 0x00494830 */
int gm_CalcTrialTortureFee(unsigned short* accuser, unsigned short* accused)
{
	int x;
	int y;
	double v;

	x = gm_CalcPersonWealth(*accuser);
	y = gm_CalcPersonWealth(*accused);
	v = gm_AmountToUnits(y, gm_ActiveTownIndex) + gm_AmountToUnits(x, gm_ActiveTownIndex);
	if (10000.0 > v) {
		v = 10000.0;
	}
	v = v / (log10(v) + 1.0) * 0.05f;
	return (v * 32);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00493ee0 */
int gm_CalcTortureCost(unsigned short* entityA, unsigned short* entityB, int key)
{
	int baseCost;
	int i;

	baseCost = ((gm_CalcPersonWealth(*entityA) + gm_CalcPersonWealth(*entityB)) * 0.0005f);
	for (i = 0; i < 7; i++) {
		if (gm_TortureMultipliers[i].key == key) {
			return gm_TortureMultipliers[i].mult * baseCost;
		}
	}
	return baseCost * 10;
}

#endif
/* ADDRESS: GOLDTL 0x00493f50 */
/* ADDRESS: GOLDDETL 0x00482d30 */
/* ADDRESS: GOLDDE 0x004948c0 */
GM_TORTURE_MULTIPLIER* gm_LookupTortureRecord(int key)
{
	int i;

	for (i = 0; i < 7; i++) {
		if (gm_TortureMultipliers[i].key == key) {
			return (GM_TORTURE_MULTIPLIER*) &gm_TortureMultipliers[i];
		}
	}
	return 0;
}

#if !defined(REBREW_GOLD)
/* SIZE 0xf8 */
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00493f80 */
void ai_ScheduleLevelTraining(void)
{
	int flags[0x300];
	ENTITY_SLOT* candidates[5];
	int slot;
	int i;
	int candidate_count;
	int training_blocked;
	ENTITY_SLOT* parent;
	ENTITY_SLOT* related_entity;
	ENTITY_SLOT* candidate;
	ENTITY_SLOT* best_candidate;
	ENTITY_SLOT* selected_entity;
	int parent_range_stat_id;
	int parent_wealth_score;
	int related_range_stat_id;
	int related_wealth_score;
	int selected_range_stat_id;
	int selected_wealth_score;
	int flag_bytes;
	char* flag_buffer;

	flag_bytes = sizeof flags;
	flag_buffer = (char*) flags;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (flag_buffer);
		int fill_len_ = (int) (flag_bytes);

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
		mov edi, flag_buffer ; edi = destination
		mov ebx, flag_bytes  ; ebx = byte count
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
	for (slot = 0; slot < 0x300; slot++) {
		if (flags[slot]) {
			continue;
		}
		if (((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].entity_index.u16 != 0xffff &&
			((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].health.u8 &&
			((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].entity_state.u8 < 10 &&
			((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].entity_state.u8 != 6 &&
			((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].entity_state.u8 != 7) {
			parent = &((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot];
			related_entity = gm_LookupEntityRecordById(
				((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].spouse_entity_id
			);
			training_blocked = 0;
			if (related_entity->entity_state.u8 == 6 || related_entity->entity_state.u8 == 7) {
				training_blocked = 1;
			}
			candidate_count = 0;
			for (i = 0; i < 5; i++) {
				candidate = gm_LookupEntityRecordById(
					((int*) ((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].pad_68)[i]
				);
				if (!candidate) {
					continue;
				}
				if (training_blocked) {
					flags[candidate->entity_index.u16] = 1;
				}
				else if (
					candidate->health.u8 > 0 && (float) (candidate->profession_type + 3) >= candidate->rotation.f32 &&
					!candidate->occupation_code.u8 && !he_ff_Handlung(2, 2, candidate->entity_index.u16, 0, 0x5e)
				) {
					candidates[candidate_count] = candidate;
					candidate_count++;
				}
				else {
					training_blocked = 1;
					flags[candidate->entity_index.u16] = 1;
				}
			}
			if (!training_blocked && candidate_count) {
				AI_LEVEL_TRAINING_MSG msg;

				parent_range_stat_id = gm_MapEntityStatRange(parent->occupation_code.u8);
				parent_wealth_score = gm_CalcPersonWealth(parent->entity_index.u16) * 0.015f;
				related_range_stat_id = gm_MapEntityStatRange(related_entity->occupation_code.u8);
				related_wealth_score = gm_CalcPersonWealth(related_entity->entity_index.u16) * 0.015f;
				/* NOLINTBEGIN(bugprone-branch-clone): the native code keeps one branch per condition. */
				if (parent_range_stat_id && !related_range_stat_id) {
					selected_range_stat_id = parent_range_stat_id;
					selected_wealth_score = parent_wealth_score;
					selected_entity = parent;
				}
				else if (!parent_range_stat_id && related_range_stat_id) {
					selected_range_stat_id = related_range_stat_id;
					selected_wealth_score = related_wealth_score;
					selected_entity = related_entity;
				}
				else if (parent->entity_state.u8 == 5) {
					selected_range_stat_id = parent_range_stat_id;
					selected_wealth_score = parent_wealth_score;
					selected_entity = parent;
				}
				else if (related_entity->entity_state.u8 == 5) {
					selected_range_stat_id = related_range_stat_id;
					selected_wealth_score = related_wealth_score;
					selected_entity = related_entity;
				}
				else if (!parent->gender.u8) {
					selected_range_stat_id = parent_range_stat_id;
					selected_wealth_score = parent_wealth_score;
					selected_entity = parent;
				}
				else {
					selected_range_stat_id = related_range_stat_id;
					selected_wealth_score = related_wealth_score;
					selected_entity = related_entity;
				}
				/* NOLINTEND(bugprone-branch-clone) */
				if (selected_wealth_score <= 800) {
					selected_wealth_score = 800;
				}
				best_candidate = candidates[0];
				flags[best_candidate->entity_index.u16] = 1;
				for (i = 1; i < candidate_count; i++) {
					candidate = candidates[i];
					flags[candidate->entity_index.u16] = 1;
					if (candidate->profession_type > best_candidate->profession_type) {
						best_candidate = candidate;
					}
				}
				msg.f36 = 0x11;
				msg.message_type = 0x5e;
				msg.candidate_entity_id = best_candidate->entity_id.s32;
				msg.fc = -1;
				msg.selected_entity_id = selected_entity->entity_id.s32;
				msg.range_stat_id = gm_GetRangeStatId(selected_range_stat_id, 1);
				msg.wealth_score = selected_wealth_score;
				cm_SendCopyEntityData(&msg);
			}
			flags[related_entity->entity_index.u16] = 1;
			flags[((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot].entity_index.u16] = 1;
		}
		else {
			flags[slot] = 1;
		}
	}
}
#pragma optimize("", on)

#endif
/* ADDRESS: GOLDTL 0x004942a0 */
/* ADDRESS: GOLDDETL 0x00482d60 */
/* ADDRESS: GOLDDE 0x004948f0 */
void gm_CalcStudiumOffers(unsigned short* entity_id, STUDIUM_OFFER* offers)
{
	int base_tuition_cost;
	float dist[3];
	int table[3][4];
	float max;
	float inv;
	int i;

	table[0][0] = 4;
	table[0][1] = 0;
	table[0][2] = 3;
	table[0][3] = 1;
	table[1][0] = 3;
	table[1][1] = 1;
	table[1][2] = 2;
	table[1][3] = 0;
	table[2][0] = 2;
	table[2][1] = 0;
	table[2][2] = 4;
	table[2][3] = 1;
	base_tuition_cost = (gm_CalcPersonWealth(*entity_id) * 0.025f);
	max = 0;
	for (i = 0; i < 3; i++) {
		dist[i] = gm_GetTileDistance(
			((Player*) gm_TownBaseBlock.gm_TownTable)[0].x,
			((Player*) gm_TownBaseBlock.gm_TownTable)[0].y,
			((Player*) gm_TownBaseBlock.gm_TownTable)[i + 1].x,
			((Player*) gm_TownBaseBlock.gm_TownTable)[i + 1].y
		);
		if (dist[i] > max) {
			max = dist[i];
		}
		offers[i].stat_id = table[i][0];
		offers[i].goal_stat_id = table[i][1 + gm_RandomMod(3)];
	}
	inv = 1.0f / max;
	for (i = 0; i < 3; i++) {
		dist[i] = inv * dist[i];
		offers[i].tuition_cost = (base_tuition_cost * dist[i]);
	}
}

/* ADDRESS: GOLDTL 0x004943e0 */
/* ADDRESS: GOLDDETL 0x00482ea0 */
/* ADDRESS: GOLDDE 0x00494a30 */
int ai_CheckFavorRankAcceptance(ENTITY_SLOT* host, ENTITY_SLOT* guest)
{
	int hostRank;
	float score;

	if (host->entity_id.s32 == guest->patrol_target) {
		return 0;
	}
	hostRank = amt_GetEffectiveRoleLevel(host->entity_index.u16, 0);
	score = (amt_GetEffectiveRoleLevel(guest->entity_index.u16, 0) - hostRank) * 2.5f;
	score = gm_CalcEntityFavor(host->entity_index.u16, guest->entity_index.u16, 1) + score;
	if (((float (*)(void)) gm_RandomFloat01)() * 75.0f > score) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00494470 */
/* ADDRESS: GOLDDETL 0x00482f30 */
/* ADDRESS: GOLDDE 0x00494ac0 */
int gm_ResolveDinnerParty(Party* p, int flag)
{
	int i;
	int n;
	int q;
	int sum;
	int x;
	int value;
	int ya;
	int yb;

	if (p == 0) {
		return -1;
	}
	if (p->ent == 0) {
		return -2;
	}
	if (p->a > 5) {
		return -3;
	}
	if (p->b > 5) {
		return -4;
	}
	if (p->count == 0 || p->count > 4) {
		return -5;
	}
	yb = 5 - p->b;
	ya = 5 - p->a;
	n = amt_GetEffectiveRoleLevel(p->ent->slot, 0);
	sum = n / -3 - n / 4 + n + ya + yb;
	for (i = 0; i < p->count; i++) {
		if (p->members[i].ent == 0) {
			return -6;
		}
		value = sum - amt_GetEffectiveRoleLevel(p->members[i].ent->slot, 0);
		if (2 <= value) {
			goto clamp_hi;
		}
		if (value > -2) {
			if (value < 2) {
				goto clamp_store;
			}
		clamp_hi:
			value = 2;
		}
		else {
			value = -2;
		}
	clamp_store:
		p->members[i].value = value;
	}
	for (i = 0; i < p->count; i++) {
		switch (p->members[i].value) {
		case -2:
			x = -0x10 - gm_RandomMod(0x10);
			break;
		case -1:
			x = -8 - gm_RandomMod(8);
			break;
		case 0:
			x = gm_RandomMod(8) + 8;
			break;
		case 1:
			x = gm_RandomMod(0x10) + 0x10;
			break;
		case 2:
			x = gm_RandomMod(0x10) + 0x18;
			break;
		}
		if (flag) {
			cm_RequestCopyEntityData(p->ent->id, p->members[i].ent->id, x, 1);
		}
	}
	q = gm_CalcPersonWealth(p->ent->slot);
	p->text = ((float) (10 - p->b - p->a) * q * p->count * 0.001f);
	if (flag) {
		cm_RequestMoveCredits(-1, p->ent->id, *(char*) &gm_ActiveTownIndex, p->text);
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004831b0 */
/* ADDRESS: GOLDDE 0x00494d40 */
int gm_CalcBecircenFavor(unsigned short* a, unsigned short* b, int k)
{
	int d;

	d = amt_GetEffectiveRoleLevel(*a, 0);
	d = (d - amt_GetEffectiveRoleLevel(*b, 0) + 10) * k * 3;
	return (d * 0.33333334f);
}

/* ADDRESS: GOLDTL 0x00494740 */
/* ADDRESS: GOLDDETL 0x00483200 */
/* ADDRESS: GOLDDE 0x00494d90 */
/* ADDRESS: GOLD 0x00494d80 */
int gm_EvalSkill3PrivilegeCheck(int actor, int entity, int* level_out, int unused)
{
	float v;
	float w;
	int level;

	v = gm_CalcSkillDuelScore((char*) actor, (char*) entity, 3);
	w = gm_RandomFloat01() + v;
	{
		float f = 0.0f;
		int buf[0x88];

		level = 0x3b;
		memset(buf, 0, sizeof(buf));
		buf[0] = 1;
		if ((prv_EvalPriv(0xd, (char*) entity, (int) buf) & 2) != 0) {
			f = -0.25f;
			level = 0xd;
		}
		else if ((prv_EvalPriv(0xa, (char*) entity, (int) buf) & 2) != 0) {
			f = 0.1f;
			level = 0xa;
		}
		if (level_out != 0) {
			*level_out = level;
		}
		return (w + f) > 1.0f;
	}
}
