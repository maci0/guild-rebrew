/* clang-format off */
#define gm_ResetCardGameRound gm_ResetCardGameRound_in_header
#include <math.h>
#include "Units/units_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#undef gm_ResetCardGameRound
/* clang-format on */

/* Unreferenced poker hand names table present in all 4 client originals. */
char ai_PokerHandNames[9][256] = {
	"H\xf6"
	"chste Karte",
	"Paar",
	"2 Paar",
	"Dreier",
	"Strasse",
	"Fullhouse",
	"Flush",
	"Poker",
	"Royal Flush",
};

/* SIZE 0x21c */
typedef struct {
	char f0[2];
	char state;
	char f3[6];
	char kind;
	char fa[3];
	char level;
	char fe[0x22];
	char name[0x10];
	char first[0x1dc];
} Player;

/* SIZE 0x34 */
typedef struct {
	Player* player;
	int portrait;
	char pad[0x2c];
} Seat;

/* SIZE 0xc0 */
typedef struct {
	int f0;
	char* owner;
	char f8[0x30];
	Seat seats[2];
	int fa0;
	int limit;
	int pot;
	int stake;
	char fb0[8];
	short fb8;
	char fba[6];
} Game;

/* SIZE 0x34 */
typedef struct {
	int ids[5];
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	int pad[3];
} CARD_SEAT_STATE;

/* SIZE 0xc0 */
typedef struct {
	int f0;
	int f4;
	int f8;
	CARD_SEAT_STATE recs[3];
	char tail[0x18];
} State;

/* SIZE 0x10 */
typedef struct {
	int a;
	int b;
	int c;
	int d;
} Slot10;

typedef struct Seq {
	int state;
	char pad4[0xb0 - 4];
	int xb0;
} Seq;

#if !defined(REBREW_GOLD)
typedef struct Card {
	int v;
	int a;
	int b;
	int c;
} Card;

/* SIZE 0x10 */
typedef struct Hand {
	int c[5];
} Hand;

typedef CARD_DECK_ENTRY Card_gm_FindCardThreeOfAKind;

typedef CARD_DECK_ENTRY Card_gm_CheckCardFlush;

typedef CARD_DECK_ENTRY Card_gm_FindCardFourOfAKind;

#endif
typedef CARD_DECK_ENTRY Card_gm_FindCardRankGroup;

typedef CARD_DECK_ENTRY Card_gm_GetHighestCard;

typedef CARD_DECK_ENTRY Card_gm_DrawCard;

typedef CARD_PLAY_SLOT CARD_HAND_SLOT;

/* SIZE 0x10 */
typedef struct {
	char pad0[0x8];
	int slot[7];
	int last;
} CARD_SEAT;

typedef CARD_DECK_ENTRY Card_gm_CollectCardGameBets;

typedef CARD_DECK_ENTRY Card_gm_EvaluateCardGameBoard;

typedef struct {
	int round;
	char pad4[0x2c];
	int action;
} CardGameHand;

/* SIZE 0x34 */
typedef struct {
	CardGameHand hands[3];
	char pad9c[0x19];
	unsigned char level;
} CardGameState;

typedef CARD_DECK_ENTRY Card_gm_CountBoardCardRanksAndSuits;

typedef CARD_DECK_ENTRY Card_gm_DealInitialCards;

typedef struct {
	int state;
	int flag;
	int c;
	int d;
} FOURTH_CARD_SLOT;

/* SIZE 0x10 */
typedef struct {
	char pad0[0x18];
	int h;
	char pad[0x34 - 4 - 0x18];
} FOURTH_CARD_ENTRY;

typedef struct {
	FOURTH_CARD_ENTRY e[3];
	char pad9c[0x19];
	unsigned char count;
} FOURTH_CARD_GAME;

typedef struct {
	int state;
	int flag;
	int c;
	int d;
} FIFTH_CARD_SLOT;

/* SIZE 0x10 */
typedef struct {
	char pad0[0x1c];
	int h;
	char pad[0x34 - 4 - 0x1c];
} FIFTH_CARD_ENTRY;

typedef struct {
	FIFTH_CARD_ENTRY e[3];
	char pad9c[0x19];
	unsigned char count;
} FIFTH_CARD_GAME;

typedef struct {
	char pad0[0x4];
	int* f4;
	char pad8[0x98];
	int fa0;
	char pada4[0x8];
	int fac;
} CARD_GAME_ANTE_CTX;

typedef struct {
	int state;
	int flag;
	int c;
	int d;
} CARD_GAME_SLOT_STATE;

typedef struct {
	char pad0[0x4];
	int* f4;
	char pad8[0x98];
	int fa0;
	char pada4[0x14];
	short fb8;
} CARD_GAME_SETTLE_CTX;

typedef struct {
	char pad0[0x24];
	int canFullBet;
	char pad28[0xc];
} CardGameSlot;

/* SIZE 0x34 */
typedef struct {
	CardGameSlot slots[3];
	char pad9c[0x8];
	int minBet;
	int maxBet;
	int currentBet;
	int activeSlot;
} CardGameState_gm_PickCardGameBet;

unsigned short gm_RandomMod(int n);
int gm_FindHeadIconIndex(char* name);
int gm_SumQueryEntryValues(int a, unsigned char b);
int gm_AmountToUnits(int a, unsigned char b);
int gm_ConvertUnitsToAmount(int a, unsigned char b);
void cm_RequestTransferCurrencyNoKill(
	int destination_entity_id,
	int source_entity_id,
	unsigned char slot_kind,
	int amount
);
int gm_ResetCardGameRound(State* game_state);
void gm_ReplaceCardSlot(CARD_SEAT* seat, int slotIdx);

const int d2_CardSpriteBaseOffset = 24;
char* gm_CardGameState;
AI_KARTENSPIEL_STORAGE ai_kartenspiel_Storage;

/* ADDRESS: GOLDDETL 0x004955b0 */
/* ADDRESS: GOLDDE 0x004a7140 */
int gm_InitCardGame(char* owner, Game* game)
{
	int i;
	int j;
	int money;
	double d;
	Player* p;

	gm_CardGameState = 0;
	if (owner == 0 || owner[2] != 6 || game == 0) {
		return 0;
	}
	memset(((Player*) ai_kartenspiel_Storage.gm_CardGamePlayers), 0, sizeof(ai_kartenspiel_Storage.gm_CardGamePlayers));
	gm_CardGameState = (char*) game;
	memset(game, 0, sizeof(Game));
	((Game*) gm_CardGameState)->owner = owner;
	money = gm_AmountToUnits(
		gm_SumQueryEntryValues(((ENTITY_SLOT*) owner)->linked_list_head, gm_ActiveTownIndex),
		gm_ActiveTownIndex
	);
	d = 10000.0 > money ? 10000.0 : money;
	((Game*) gm_CardGameState)->pot = gm_ConvertUnitsToAmount((d / (log10(d) + 1.0) * 0.1f), gm_ActiveTownIndex);
	((Game*) gm_CardGameState)->limit = ((Game*) gm_CardGameState)->pot / (gm_RandomMod(3) + 7);
	((Game*) gm_CardGameState)->stake = ((Game*) gm_CardGameState)->limit;
	((Game*) gm_CardGameState)->fb8 = 4;
	for (i = 0; i < 6; i++) {
		for (j = 0; j < 4; j++) {
			((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i * 4 + j].rank = i;
			((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i * 4 + j].suit = j;
		}
	}
	for (i = 0; i < 2; i++) {
		p = &((Player*) ai_kartenspiel_Storage.gm_CardGamePlayers)[i];
		if (i != 0) {
			p->kind = ((Player*) ai_kartenspiel_Storage.gm_CardGamePlayers)[0].kind == 0;
		}
		else {
			p->kind = gm_RandomMod(2);
		}
		p->level = (char) gm_RandomMod(4) + 1;
		strncpy(p->first, txt_TextTable.txt_TextEntries[1006 + gm_RandomMod(0x95)], 0xf);
		if (p->kind == 0) {
			strncpy(p->name, txt_TextTable.txt_TextEntries[679 + gm_RandomMod(0xbf)], 0xf);
			switch (gm_RandomMod(4)) {
			case 0:
				((Game*) gm_CardGameState)->seats[i].portrait = gm_FindHeadIconIndex("buerger_MANN") + 0x639;
				break;
			case 1:
				((Game*) gm_CardGameState)->seats[i].portrait = gm_FindHeadIconIndex("Handwerker_MANN") + 0x639;
				break;
			case 2:
				((Game*) gm_CardGameState)->seats[i].portrait = gm_FindHeadIconIndex("buerger3_DICKER") + 0x639;
				break;
			case 3:
				((Game*) gm_CardGameState)->seats[i].portrait = gm_FindHeadIconIndex("schneider1_MANN") + 0x639;
				break;
			}
		}
		else {
			strncpy(p->name, txt_TextTable.txt_TextEntries[TXT_FEMALE_NAMES + gm_RandomMod(0x70)], 0xf);
			switch (gm_RandomMod(4)) {
			case 0:
				((Game*) gm_CardGameState)->seats[i].portrait = gm_FindHeadIconIndex("buergerin_frau") + 0x639;
				break;
			case 1:
				((Game*) gm_CardGameState)->seats[i].portrait = gm_FindHeadIconIndex("buergerin2_frau") + 0x639;
				break;
			case 2:
				((Game*) gm_CardGameState)->seats[i].portrait = gm_FindHeadIconIndex("minerin_frau") + 0x639;
				break;
			case 3:
				((Game*) gm_CardGameState)->seats[i].portrait = gm_FindHeadIconIndex("arbeiterin_frau") + 0x639;
				break;
			}
		}
		p->state = 10;
		((Game*) gm_CardGameState)->seats[i].player = p;
	}
	return gm_ResetCardGameRound((State*) game);
}

/* ADDRESS: GOLDDETL 0x004958a0 */
/* ADDRESS: GOLDDE 0x004a7430 */
int gm_ResetCardGameRound(State* game_state)
{
	int i;
	int j;

	if (game_state == 0) {
		return 0;
	}
	*((unsigned char*) game_state + 0xb4) = 0x18;
	*((unsigned char*) game_state + 0xb5) = 0;
	*(int*) ((char*) game_state + 0xa0) = 0;
	game_state->f0 = 0;
	*(int*) ((char*) game_state + 0xb0) = (unsigned short) gm_RandomMod(3);
	*(int*) ((char*) game_state + 0xbc) = 0;
	for (i = 0; i < 24; i++) {
		((Slot10*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[i].c = 3;
		((Slot10*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[i].d = 0;
	}
	for (i = 0; i < 3; i++) {
		for (j = 0; j < 5; j++) {
			game_state->recs[i].ids[j] = -1;
		}
		game_state->recs[i].f14 = 0;
		game_state->recs[i].f24 = 0;
		game_state->recs[i].f1c = -1;
		game_state->recs[i].f18 = (unsigned short) gm_RandomMod(5) == 1;
		game_state->recs[i].f24 = 0;
		game_state->recs[i].f20 = -1;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00495950 */
/* ADDRESS: GOLDDE 0x004a74e0 */
short gm_StepCardGameRound(void)
{
	switch (((Seq*) gm_CardGameState)->state) {
	case 0:
		((Seq*) gm_CardGameState)->state = 1;
		return ((Seq*) gm_CardGameState)->xb0 ? 0x10 : 0x21;
	case 1:
		gm_CollectCardGameAnte();
		((Seq*) gm_CardGameState)->state++;
		gm_DealInitialCards();
		gm_EvaluateCardGameBoard();
		gm_PickCardGameBet();
		return 0;
	case 2:
		((Seq*) gm_CardGameState)->state = 3;
		return (((Seq*) gm_CardGameState)->xb0 ? 0 : 0x20) | 9;
	case 3:
		gm_EvaluateCardGameBoard();
		ai_EvaluateCardGameFold();
		((Seq*) gm_CardGameState)->state++;
		gm_DealFourthCard();
		gm_CollectCardGameBets();
		return 0;
	case 4:
		((Seq*) gm_CardGameState)->state = 5;
		gm_EvaluateCardGameBoard();
		gm_PickCardGameBet();
		return (((Seq*) gm_CardGameState)->xb0 ? 0 : 0x20) | 9;
	case 5:
		ai_EvaluateCardGameFold();
		gm_CollectCardGameBets();
		((Seq*) gm_CardGameState)->state++;
		return 0x1c;
	case 6:
		ai_PlayCardGameTurn();
		((Seq*) gm_CardGameState)->state++;
		return 0x10;
	case 7:
		gm_DealFifthCard();
		((Seq*) gm_CardGameState)->state++;
		break;
	case 8:
		gm_EvaluateCardGameBoard();
		((Seq*) gm_CardGameState)->state++;
		return (((Seq*) gm_CardGameState)->xb0 ? 0 : 0x20) | 9;
	case 9:
		ai_EvaluateCardGameFold();
		gm_CollectCardGameBets();
		((Seq*) gm_CardGameState)->state++;
		return 0;
	case 10:
		((Seq*) gm_CardGameState)->state = 11;
		gm_SettleCardGameRound();
		return 0x10;
	}
	return 0;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004a70c0 */
int gm_GetCardInHand(int player_idx, int card_slot, CARD_DECK_ENTRY* out)
{
	int idx;

	if (player_idx <= 2 && card_slot <= 4) {
		idx = *(int*) (*(int*) &gm_CardGameState + (player_idx * 13 + card_slot) * 4 + 0xc);
		if (idx != -1) {
			*out = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[idx];
			return 1;
		}
	}
	return 0;
}

int gm_FindCardPair(int* h, int* out, int skipFirst)
{
	int i;
	int j;
	int v;

	i = skipFirst ? 2 : 0;
	if (h[i] < 0 || h[i + 1] < 0) {
		return 0;
	}
	for (; i < 4; i++) {
		v = ((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[h[i]].v;
		out[0] = h[i];
		for (j = i + 1; j < 5; j++) {
			if (h[j] < 0) {
				return 0;
			}
			if (((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[h[j]].v == v) {
				out[1] = h[j];
				return 1;
			}
		}
	}
	return 0;
}

/* Collects the distinct cards named by a[0..3] into b[2..3] when their ranks
 * match the card selected by b[0]; b[0..1] keep their caller values. */
/* ADDRESS: GOLDTL 0x004a71a0 */
int gm_FindCardTwoPair(int* a, int* b, int c)
{
	int card;
	int out;
	int i;
	int j;

	if (c != 0) {
		return 0;
	}
	if (a[0] < 0 || a[1] < 0 || a[2] < 0 || a[3] < 0) {
		return 0;
	}
	if (gm_FindCardPair(a, b, 0) == 0) {
		return 0;
	}
	card = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[b[0]].rank;
	if (gm_FindCardRankGroup(a, 0, card, &out) != 2) {
		return 0;
	}
	j = 2;
	for (i = 0; i < 5; i++) {
		if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[a[i]].rank == out) {
			b[j] = a[i];
			j++;
			if (j == 4) {
				return 1;
			}
		}
	}
	return 0;
}

int gm_FindCardLowStraight(Hand* in, Hand* out, int flag)
{
	int swapped;
	int k;
	int j;
	int t;

	swapped = 1;
	if (flag != 0 || in->c[0] < 0 || in->c[1] < 0 || in->c[2] < 0 || in->c[3] < 0 || in->c[4] < 0) {
		return 0;
	}
	*out = *in;
	for (k = 0; k < 4 && swapped; k++) {
		swapped = 0;
		for (j = k + 1; j < 5; j++) {
			if (((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[j]].v <
				((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[k]].v) {
				t = out->c[k];
				out->c[k] = out->c[j];
				swapped = 1;
				out->c[j] = t;
			}
		}
	}
	if (((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[0]].v != 0) {
		return 0;
	}
	for (k = 0; k < 4; k++) {
		if (((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[k + 1]].v <=
			((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[k]].v) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004a7340 */
int gm_FindCardThreeOfAKind(int* h, int* out, int startAtTwo)
{
	int s;
	int i;
	int k;
	int n;
	int rank;
	int* p;

	s = startAtTwo ? 2 : 0;
	if (h[s] >= 0 && h[s + 1] >= 0 && h[s + 2] >= 0 && s < 3) {
		p = &h[s];
		i = s + 1;
		do {
			rank = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*p].rank;
			out[0] = *p;
			n = 1;
			for (k = i; k < 5; k++) {
				if (h[k] < 0) {
					return 0;
				}
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[h[k]].rank == rank) {
					out[n++] = h[k];
					if (n == 3) {
						return 1;
					}
				}
			}
			p++;
			i++;
		} while (i < 4);
	}
	return 0;
}

int gm_FindCardHighStraight(Hand* in, Hand* out, int disabled)
{
	int swapped;
	int k;
	int j;
	int t;

	swapped = 1;
	if (disabled != 0 || in->c[0] < 0 || in->c[1] < 0 || in->c[2] < 0 || in->c[3] < 0 || in->c[4] < 0) {
		return 0;
	}
	*out = *in;
	for (k = 0; k < 4 && swapped; k++) {
		swapped = 0;
		for (j = k + 1; j < 5; j++) {
			if (((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[j]].v <
				((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[k]].v) {
				t = out->c[k];
				out->c[k] = out->c[j];
				swapped = 1;
				out->c[j] = t;
			}
		}
	}
	if (((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[0]].v != 1) {
		return 0;
	}
	for (k = 0; k < 4; k++) {
		if (((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[k + 1]].v <=
			((Card*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out->c[k]].v) {
			return 0;
		}
	}
	return 1;
}

int gm_CheckCardFullHouse(int* ids, int* out, int kind)
{
	int i;
	int n;
	int v;

	if (kind != 0) {
		return 0;
	}
	if (ids[0] < 0 || ids[1] < 0 || ids[2] < 0 || ids[3] < 0 || ids[4] < 0) {
		return 0;
	}
	if (gm_FindCardThreeOfAKind(ids, out, 0) == 0) {
		return 0;
	}
	v = ((Slot10*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[out[0]].a;
	if (gm_FindCardRankGroup(ids, 0, v, &kind) != 2) {
		return 0;
	}
	n = 3;
	for (i = 0; i < 5; i++) {
		v = ids[i];
		if (((Slot10*) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots))[v].a == kind) {
			out[n] = v;
			n++;
			if (n == 5) {
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a75a0 */
int gm_CheckCardFlush(int* hand, int* out, int disabled)
{
	int i;
	int suit;

	if (!disabled && hand[0] >= 0 && hand[1] >= 0 && hand[2] >= 0 && hand[3] >= 0 && hand[4] >= 0) {
		suit = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[hand[0]].suit;
		out[0] = hand[0];
		for (i = 1; i < 5; i++) {
			if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[hand[i]].suit != suit) {
				return 0;
			}
			out[i] = hand[i];
		}
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a7620 */
int gm_FindCardFourOfAKind(int* hand, int* out, int flag)
{
	int i;
	int k;
	int n;
	int rank;
	int* p;

	if (!flag && hand[0] >= 0 && hand[1] >= 0 && hand[2] >= 0 && hand[3] >= 0) {
		for (i = 1, p = hand; i < 3; p++, i++) {
			rank = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*p].rank;
			out[0] = *p;
			n = 1;
			for (k = i; k < 5; k++) {
				if (hand[k] < 0) {
					return 0;
				}
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[hand[k]].rank == rank) {
					out[n++] = hand[k];
					if (n == 4) {
						return 1;
					}
				}
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a76d0 */
int gm_CheckCardRoyalFlush(int* h, int* out, int disabled)
{
	if (!disabled && gm_CheckCardFlush(h, out, 0) && gm_FindCardHighStraight((Hand*) h, (Hand*) out, 0)) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a7710 */
int gm_CountMatchingCardSuits(int* card_indices, int skip_first_two)
{
	int card_index;
	int reference_suit;
	int matching_count;

	matching_count = 1;
	card_index = skip_first_two ? 2 : 0;
	if (card_indices[card_index] < 0) {
		return 0;
	}
	if (card_indices[card_index + 1] < 0) {
		return 0;
	}
	reference_suit = *(int*) (((int) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots) + 0x4) +
							  card_indices[card_index] * 16);
	card_index++;
	while (card_index < 5) {
		if (card_indices[card_index] < 0) {
			break;
		}
		if (reference_suit == *(int*) (((int) ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots) + 0x4) +
									   card_indices[card_index] * 16)) {
			matching_count++;
		}
		card_index++;
	}
	return matching_count;
}

#endif
/* ADDRESS: GOLD 0x004a7650 */
/* ADDRESS: GOLDTL 0x004a7770 */
/* ADDRESS: GOLDDETL 0x00495ac0 */
/* ADDRESS: GOLDDE 0x004a7650 */
int gm_FindCardRankGroup(int* h, int requireOwner, int skip, int* out)
{
	int counts[6];
	int k;
	int g;
	int j;
	int c;
	int max;

	for (k = 1; k < 3; k++) {
		max = 0;
		for (g = 0; g < 6; g++) {
			c = 0;
			for (j = 0; j < 4; j++) {
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[g * 4 + j].count == k &&
					(!requireOwner ||
					 ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[g * 4 + j].owner != 0)) {
					c++;
				}
			}
			if (c > max) {
				max = c;
			}
			counts[g] = c;
		}
	}
	for (g = 0; g < 6; g++) {
		if (g != skip && counts[g] > 1) {
			*out = g;
			return counts[g];
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004a76d0 */
/* ADDRESS: GOLDTL 0x004a77f0 */
/* ADDRESS: GOLDDETL 0x00495b40 */
/* ADDRESS: GOLDDE 0x004a76d0 */
int gm_GetHighestCard(int* hand, int skipFirstTwo)
{
	int start;
	int best;
	int i;
	int rank;
	int suit;

	start = skipFirstTwo ? 2 : 0;
	best = hand[start];
	if (best < 0) {
		return -1;
	}
	i = start + 1;
	if (hand[i] < 0) {
		return best;
	}
	rank = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[best].rank;
	suit = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[best].suit;
	for (; i < 5; i++) {
		if (hand[i] < 0) {
			break;
		}
		if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[hand[i]].rank > rank) {
			best = hand[i];
			rank = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[best].rank;
			suit = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[best].suit;
		}
		else if (
			((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[hand[i]].rank == rank &&
			((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[hand[i]].suit > suit
		) {
			best = hand[i];
			suit = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[best].suit;
		}
	}
	return best;
}

/* ADDRESS: GOLD 0x004a7760 */
/* ADDRESS: GOLDTL 0x004a7880 */
/* ADDRESS: GOLDDETL 0x00495bd0 */
/* ADDRESS: GOLDDE 0x004a7760 */
int gm_DrawCard(int owner)
{
	int i;

	if (!gm_CardGameState[0xb4]) {
		return -1;
	}
	if ((unsigned char) gm_CardGameState[0xb4] > 10) {
		do {
			i = gm_RandomMod(0x18);
		} while (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i].count != 3);
	}
	else {
		for (i = 0; i < 24; i++) {
			if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i].count == 3) {
				break;
			}
		}
	}
	((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i].count = owner;
	gm_CardGameState[0xb4]--;
	return i;
}

/* ADDRESS: GOLDTL 0x004a7900 */
/* ADDRESS: GOLDDETL 0x00495c50 */
/* ADDRESS: GOLDDE 0x004a77e0 */
void ai_PlayCardGameTurn(void)
{
	char* seat;
	int best_row;
	int best_row2;
	int best_col;
	int move;
	int cnt[6];
	int count;
	int max_row;
	int max_col;
	int pairs;
	int i;
	int j;
	int k;

	best_row = 0;
	best_row2 = 0;
	best_col = 0;
	move = -1;
	for (k = 1; k < 3; k++) {
		i = 0;
		max_row = 0;
		pairs = 0;
		max_col = 0;
		for (i = 0; i < 6; i++) {
			count = 0;
			for (j = 0; j < 4; j++) {
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i * 4 + j].count == k) {
					count++;
				}
			}
			if (count > 1) {
				pairs++;
			}
			if (count > max_row) {
				best_row2 = best_row;
				max_row = count;
				best_row = i;
			}
			cnt[i] = count;
		}
		for (j = 0; j < 4; j++) {
			count = 0;
			for (i = 0; i < 6; i++) {
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i * 4 + j].count == k) {
					count++;
				}
			}
			if (count > max_col) {
				max_col = count;
				best_col = j;
			}
			cnt[j] = count;
		}
		seat = gm_CardGameState + 4 + k * 0x34;
		switch (*(int*) (seat + 0x2c)) {
		case 0:
			move = gm_RandomMod(3) & 0xffff;
			break;
		case 1:
			if (pairs == 1) {
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 8)].rank != best_row) {
					move = 0;
				}
				else if (
					((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 0xc)].rank == best_row
				) {
					break;
				}
				else {
					move = 1;
				}
			}
			else if (pairs == 2) {
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 8)].rank == best_row ||
					((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 8)].rank ==
						best_row2) {
					if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 0xc)].rank ==
							best_row ||
						((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 0xc)].rank ==
							best_row2) {
						break;
					}
					move = 1;
				}
				else {
					move = 0;
				}
			}
			break;
		case 2:
			if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 8)].suit != best_col) {
				move = 0;
			}
			else if (
				((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 0xc)].suit == best_col
			) {
				break;
			}
			else {
				move = 1;
			}
			break;
		case 3:
			if (pairs == 1) {
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 8)].rank == best_row) {
					move = 0;
				}
				else if (
					((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[*(int*) (seat + 0xc)].rank != best_row
				) {
					move = 1;
				}
			}
			break;
		}
		if (move >= 0) {
			gm_ReplaceCardSlot((CARD_SEAT*) seat, move);
		}
	}
}

/* ADDRESS: GOLD 0x004a79d0 */
/* ADDRESS: GOLDTL 0x004a7af0 */
/* ADDRESS: GOLDDETL 0x00495e40 */
/* ADDRESS: GOLDDE 0x004a79d0 */
void gm_ReplaceCardSlot(CARD_SEAT* seat, int slotIdx)
{
	int oldState;

	if (slotIdx < 2) {
		oldState = ((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[seat->slot[slotIdx]].count;
		((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[seat->slot[slotIdx]].count = 4;
		seat->last = seat->slot[slotIdx];
		seat->slot[slotIdx] = gm_DrawCard(oldState);
		((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[seat->slot[slotIdx]].owner = 0;
	}
}

/* ADDRESS: GOLD 0x004a7a20 */
/* ADDRESS: GOLDTL 0x004a7b40 */
/* ADDRESS: GOLDDETL 0x00495e90 */
/* ADDRESS: GOLDDE 0x004a7a20 */
void gm_CollectCardGameBets(void)
{
	int i;

	for (i = 0; i < 3; i++) {
		if (*(int*) (gm_CardGameState + 0x2c + i * 0x34) < 0) {
			*(int*) (gm_CardGameState + 0xa0) += *(int*) (gm_CardGameState + 0xac);
			if (i == 0) {
				gm_ConvertUnitsToAmount(*(int*) (gm_CardGameState + 0xac), gm_ActiveTownIndex);
				cm_RequestTransferCurrencyNoKill(
					-1,
					*(int*) (*(char**) (gm_CardGameState + 4) + 4),
					gm_ActiveTownIndex,
					*(int*) (gm_CardGameState + 0xac)
				);
			}
			*(int*) (gm_CardGameState + 0x20 + i * 0x34) += *(int*) (gm_CardGameState + 0xac);
		}
	}
}

/* ADDRESS: GOLDTL 0x004a7be0 */
/* ADDRESS: GOLDDETL 0x00495f30 */
/* ADDRESS: GOLDDE 0x004a7ac0 */
void gm_EvaluateCardGameBoard(void)
{
	int counts[6];
	int bestColumn;
	int maxRowCount;
	int duplicateRows;
	int best;
	int i;
	int g;
	int j;
	int c;
	CardGameHand* hand;

	bestColumn = 0;
	for (i = 1; i < 3; i++) {
		hand = &((CardGameState*) gm_CardGameState)->hands[i];
		duplicateRows = 0;
		maxRowCount = 0;
		best = 0;
		for (g = 0; g < 6; g++) {
			c = 0;
			for (j = 0; j < 4; j++) {
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[g * 4 + j].count == i) {
					c++;
				}
			}
			if (c > 1) {
				duplicateRows++;
			}
			if (c > maxRowCount) {
				maxRowCount = c;
			}
			counts[g] = c;
		}
		for (g = 0; g < 4; g++) {
			c = 0;
			for (j = 0; j < 6; j++) {
				if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[g + j * 4].count == i) {
					c++;
				}
			}
			if (c > best) {
				best = c;
				bestColumn = g;
			}
			counts[g] = c;
		}
		if (((CardGameState*) gm_CardGameState)->level < 5 && duplicateRows <= 1 && maxRowCount < 2) {
			hand->action = 3;
		}
		else if (((CardGameState*) gm_CardGameState)->level == best) {
			hand->action = 2;
		}
		else {
			if (((CardGameState*) gm_CardGameState)->hands[0].round < 6 &&
				((CardGameState*) gm_CardGameState)->level - best <= 1) {
				for (c = 0; c < 6; c++) {
					if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[bestColumn + c * 4].count != i &&
						((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[bestColumn + c * 4].owner == 0) {
						break;
					}
				}
				if (c == 6) {
					hand->action = 2;
					continue;
				}
			}
			if (((CardGameState*) gm_CardGameState)->level == 5 && maxRowCount < 2) {
				hand->action = 0;
			}
			else {
				hand->action = 1;
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x004a7d40 */
/* ADDRESS: GOLDDETL 0x00496090 */
/* ADDRESS: GOLDDE 0x004a7c20 */
void ai_EvaluateCardGameFold(void)
{
	char* p;
	char* q;
	int rank_n;
	int row;
	int suit_rank;
	int rank;
	char suit[4];
	char suit_n[4];
	int i;
	int j;
	int n;
	for (row = 1; row < 3; row++) {
		p = gm_CardGameState + 4 + row * 0x34;
		if (*(int*) (p + 0x2c) == 0 && *(int*) (p + 0x20) == 0 && *(unsigned char*) (gm_CardGameState + 0xb5) >= 4) {
			*(int*) (p + 0x28) = *(int*) gm_CardGameState;
		}
		for (i = 0; i < 2; i++) {
			if (i == row) {
				continue;
			}
			q = gm_CardGameState + 4 + i * 0x34;
			if (*(int*) (q + 0x28) < 0) {
				gm_CountBoardCardRanksAndSuits((int*) q, &rank_n, &rank, (int*) suit_n, (int*) suit);
				switch (*(int*) (p + 0x2c)) {
				case 0:
					if (*(int*) (p + 0x20) != 0) {
						if (rank_n > 2) {
							*(int*) (p + 0x28) = *(int*) gm_CardGameState;
						}
					}
					else if (rank_n > 1 || (unsigned short) gm_RandomMod(4) == 1) {
						*(int*) (p + 0x28) = *(int*) gm_CardGameState;
					}
					break;
				case 1:
					if (*(int*) (p + 0x20) != 0) {
						int suit_rank2;
						if (gm_FindCardRankGroup((int*) (p + 8), 0, 7, &suit_rank2) < rank_n &&
							*(int*) gm_CardGameState >= 6 && *(unsigned char*) (gm_CardGameState + 0xb5) >= 5) {
							*(int*) (p + 0x28) = *(int*) gm_CardGameState;
						}
					}
					else {
						n = gm_FindCardRankGroup((int*) (p + 8), 0, 7, &suit_rank);
						if (*(int*) gm_CardGameState >= 6 && n <= rank_n && (n < rank_n || suit_rank < rank)) {
							*(int*) (p + 0x28) = *(int*) gm_CardGameState;
						}
					}
					break;
				case 2: {
					int suit_rank2;
					if (*(int*) (p + 0x20) == 0 &&
						(n = gm_FindCardRankGroup((int*) (p + 8), 0, 7, &suit_rank2),
						 *(unsigned char*) (gm_CardGameState + 0xb5) < 5) &&
						n == 3 && (unsigned short) gm_RandomMod(4) == 1) {
						*(int*) (p + 0x28) = *(int*) gm_CardGameState;
					}
					break;
				}
				case 3: {
					int suit_rank2;
					if (*(int*) (p + 0x20) == 0 &&
						(n = gm_FindCardRankGroup((int*) (p + 8), 0, 7, &suit_rank2),
						 *(unsigned char*) (gm_CardGameState + 0xb5) < 5) &&
						n == 3 && (unsigned short) gm_RandomMod(5) == 1) {
						*(int*) (p + 0x28) = *(int*) gm_CardGameState;
					}
					break;
				}
				}
				goto next_opponent;
			next_opponent:;
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x004a7f90 */
/* ADDRESS: GOLDDETL 0x004962e0 */
/* ADDRESS: GOLDDE 0x004a7e70 */
void gm_CountBoardCardRanksAndSuits(int* h, int* rank_n, int* rank, int* suit_n, int* suit)
{
	int suits[4] = {0};
	int ranks[6] = {0};
	int n;
	int i;

	n = ((unsigned char*) gm_CardGameState)[0xb5];
	for (i = 2; i < n; i++) {
		suits[((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[h[i + 2]].suit]++;
		ranks[((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[h[i + 2]].rank]++;
	}
	*rank_n = ranks[0];
	*rank = 0;
	for (i = 1; i < 6; i++) {
		if (ranks[i] > *rank_n) {
			*rank_n = ranks[i];
			*rank = i;
		}
	}
	*suit_n = suits[0];
	*suit = 0;
	for (i = 1; i < 4; i++) {
		if (suits[i] > *suit_n) {
			*suit_n = suits[i];
			*suit = i;
		}
	}
}

/* Pattern match of the 32-bit value against the static group tables. */
/* ADDRESS: GOLDTL 0x004a8070 */
/* ADDRESS: GOLDDETL 0x004963c0 */
/* ADDRESS: GOLDDE 0x004a7f50 */
int gm_EvaluateCardHand(int value, int* out1, int* out2, int* out3, int* out4)
{
	int groups2 = 0;
	int groups1 = 0;
	int max1 = 0;
	int max2 = 0;
	int best2 = 0;
	int best = -1;
	int second = -1;
	int mode = 0;
	int next = 0;
	int counts2[4];
	int counts1[6];
	int first;
	int i;
	int n;

	for (first = 0; first < 6; first++) {
		n = 0;
		for (i = 0; i < 4; i++) {
			if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[first * 4 + i].count == value) {
				n++;
			}
		}
		counts1[first] = n;
		if (n > 1) {
			groups2++;
			if (n > max1) {
				best = next;
				max1 = n;
				next = first;
			}
			else if (best < 0) {
				best = first;
			}
		}
	}
	second = best;
	for (first = 0; first < 4; first++) {
		n = 0;
		for (i = 0; i < 6; i++) {
			if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i * 4 + first].count == value) {
				n++;
			}
		}
		counts2[first] = n;
		if (n > 1) {
			groups1++;
		}
		if (n > max2) {
			max2 = n;
			best2 = first;
		}
	}
	if (groups1 == 1 && max2 == 5) {
		mode = 6;
		*out3 = best2;
	}
	if (groups2 == 0) {
		if (counts1[0] != 0 && counts1[5] != 0) {
			if (mode == 6) {
				return mode;
			}
		}
		else {
			return (mode == 6) ? 8 : 4;
		}
	}
	else if (groups2 == 1 && max1 == 4) {
		*out1 = next;
		return 7;
	}
	else if (groups2 == 2 && max1 == 3) {
		*out1 = next;
		*out2 = second;
		return 5;
	}
	else if (groups2 == 1 && max1 == 3) {
		*out1 = next;
		return 3;
	}
	else if (groups2 == 2 && max1 == 2) {
		*out1 = next;
		*out2 = second;
		for (i = 3; i >= 0; i--) {
			if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[next * 4 + i].count == value) {
				*out3 = i;
			}
			if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[second * 4 + i].count == value) {
				*out4 = i;
			}
		}
		return 2;
	}
	else if (groups2 == 1 && max1 == 2) {
		*out1 = next;
		for (i = 3; i >= 0; i--) {
			if (((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[next * 4 + i].count == value) {
				*out3 = i;
				return 1;
			}
		}
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004a82b0 */
/* ADDRESS: GOLDDETL 0x00496600 */
/* ADDRESS: GOLDDE 0x004a8190 */
/* ADDRESS: GOLD 0x004a8190 */
short gm_ResolveCardGameWinner(void)
{
	short result;
	int a[3];
	int b[3];
	int r0;
	int res[3] = {0};
	int flag[3] = {0};
	int c[3];
	int d[3];
	char* tbl;
	int i;
	int x;
	int y;

	r0 = res[0];
	for (i = 0; i < 3; i++) {
		if (*(int*) (gm_CardGameState + i * 0x34 + 0x2c) < 0) {
			tbl = gm_CardGameState;
			*(int*) (tbl + i * 0x34 + 0x34) = res[i] = gm_EvaluateCardHand(i, &a[i], &c[i], &b[i], &d[i]);
			r0 = res[0];
		}
		else {
			flag[i] = 1;
		}
	}
	tbl = gm_CardGameState;
	/* NOLINTBEGIN(bugprone-branch-clone): the native comparison chain has these branches. */
	if (flag[0] != 0) {
		i = 1;
	}
	else if (flag[1] != 0) {
		i = 0;
	}
	else if (r0 == 0 && res[1] == 0) {
		if (gm_GetHighestCard((int*) (tbl + 0xc), 0) > gm_GetHighestCard((int*) (tbl + 0x40), 0)) {
			i = 0;
		}
		else {
			i = 1;
		}
	}
	else if (r0 == 0) {
		i = 1;
	}
	else if (res[1] == 0) {
		i = 0;
	}
	else if (r0 > res[1]) {
		i = 0;
	}
	else if (res[1] > r0) {
		i = 1;
	}
	else {
		switch (r0) {
		case 1:
			if (a[0] > a[1]) {
				i = 0;
			}
			else if (a[1] > a[0]) {
				i = 1;
			}
			else if (b[0] > b[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 2:
			if (a[0] > a[1]) {
				i = 0;
			}
			else if (a[1] > a[0]) {
				i = 1;
			}
			else if (c[0] > c[1]) {
				i = 0;
			}
			else if (c[1] > c[0]) {
				i = 1;
			}
			else if (b[0] > b[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 3:
			if (a[0] > a[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 4:
			if (gm_GetHighestCard((int*) (tbl + 0xc), 0) > gm_GetHighestCard((int*) (tbl + 0x40), 0)) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 5:
			if (a[0] > a[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 6:
			if (b[0] > b[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 7:
			if (a[0] > a[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		case 8:
			if (b[0] > b[1]) {
				i = 0;
			}
			else {
				i = 1;
			}
			break;
		}
	}
	/* NOLINTEND(bugprone-branch-clone) */
	if (flag[2] != 0) {
		*(int*) (tbl + 0xbc) = res[i];
		result = i;
		goto done;
	}
	if (res[i] == 0 && res[2] == 0) {
		x = gm_GetHighestCard((int*) (tbl + i * 0x34 + 0xc), 0);
		y = gm_GetHighestCard((int*) (tbl + 0x40), 0);
		if (x <= y) {
			i = 1;
		}
		result = i;
		goto done;
	}
	if (res[i] == 0) {
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	}
	if (res[2] == 0) {
		*(int*) (tbl + 0xbc) = res[i];
		result = i;
		goto done;
	}
	if (res[i] > res[2]) {
		*(int*) (tbl + 0xbc) = res[i];
		result = i;
		goto done;
	}
	if (res[2] > res[i]) {
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	}
	switch (res[i]) {
	case 1:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		if (a[2] > a[i]) {
			*(int*) (tbl + 0xbc) = res[2];
			result = 2;
			goto done;
		}
		if (b[i] > b[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 2:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		if (a[2] > a[i]) {
			*(int*) (tbl + 0xbc) = res[2];
			result = 2;
			goto done;
		}
		if (c[i] > c[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		if (c[2] > c[i]) {
			*(int*) (tbl + 0xbc) = res[2];
			result = 2;
			goto done;
		}
		if (b[i] > b[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 3:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 4:
		x = gm_GetHighestCard((int*) (tbl + i * 0x34 + 0xc), 0);
		y = gm_GetHighestCard((int*) (tbl + 0x74), 0);
		if (x <= y) {
			i = 2;
		}
		*(int*) (tbl + 0xbc) = res[i];
		result = i;
		goto done;
	case 5:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 6:
		if (b[i] > b[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 7:
		if (a[i] > a[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	case 8:
		if (b[i] > b[2]) {
			*(int*) (tbl + 0xbc) = res[i];
			result = i;
			goto done;
		}
		*(int*) (tbl + 0xbc) = res[2];
		result = 2;
		goto done;
	}
	result = i;
done:
	return result;
}

/* ADDRESS: GOLD 0x004a8520 */
/* ADDRESS: GOLDTL 0x004a8640 */
/* ADDRESS: GOLDDETL 0x00496990 */
/* ADDRESS: GOLDDE 0x004a8520 */
void gm_DealInitialCards(void)
{
	int j;
	int p;

	for (j = 0; j < 3; j++) {
		for (p = 0; p < 3; p++) {
			*(int*) (gm_CardGameState + 0xc + j * 4 + p * 0x34) = gm_DrawCard(p);
			if (j > 1) {
				((CARD_DECK_ENTRY*) (&ai_kartenspiel_Storage
										  .gm_CardGameSlots))[*(int*) (gm_CardGameState + 0xc + j * 4 + p * 0x34)]
					.owner = 1;
			}
			else {
				((CARD_DECK_ENTRY*) (&ai_kartenspiel_Storage
										  .gm_CardGameSlots))[*(int*) (gm_CardGameState + 0xc + j * 4 + p * 0x34)]
					.owner = 0;
			}
		}
	}
	gm_CardGameState[0xb5] += 3;
}

/* ADDRESS: GOLD 0x004a8590 */
/* ADDRESS: GOLDTL 0x004a86b0 */
/* ADDRESS: GOLDDETL 0x00496a00 */
/* ADDRESS: GOLDDE 0x004a8590 */
void gm_DealFourthCard(void)
{
	int i;

	for (i = 0; i < 3; i++) {
		((FOURTH_CARD_GAME*) gm_CardGameState)->e[i].h = gm_DrawCard(i);
		((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[((FOURTH_CARD_GAME*) gm_CardGameState)->e[i].h]
			.owner = 1;
	}
	((FOURTH_CARD_GAME*) gm_CardGameState)->count++;
}

/* ADDRESS: GOLD 0x004a85e0 */
/* ADDRESS: GOLDTL 0x004a8700 */
/* ADDRESS: GOLDDETL 0x00496a50 */
/* ADDRESS: GOLDDE 0x004a85e0 */
void gm_DealFifthCard(void)
{
	int i;

	for (i = 0; i < 3; i++) {
		((FIFTH_CARD_GAME*) gm_CardGameState)->e[i].h = gm_DrawCard(i);
		((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[((FIFTH_CARD_GAME*) gm_CardGameState)->e[i].h]
			.owner = 1;
	}
	((FIFTH_CARD_GAME*) gm_CardGameState)->count++;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x004a8630 */
void gm_ReplacePlayerCardSlot(int slotIdx)
{
	gm_ReplaceCardSlot((void*) (*(int*) &gm_CardGameState + 4), slotIdx);
}

#else
/* ADDRESS: GOLDDETL 0x00496aa0 */
int gm_ReplaceActivePlayerCardSlot(int slot_index)
{
	return ((int (*)(void*, int)) gm_ReplaceCardSlot)((gm_CardGameState + 4), slot_index);
}

#endif
/* ADDRESS: GOLDTL 0x004a8770 */
/* ADDRESS: GOLDDETL 0x00496ac0 */
/* ADDRESS: GOLDDE 0x004a8650 */
void gm_CollectCardGameAnte(void)
{
	((CARD_GAME_ANTE_CTX*) gm_CardGameState)->fa0 = ((CARD_GAME_ANTE_CTX*) gm_CardGameState)->fac * 3;
	cm_RequestTransferCurrencyNoKill(
		-1,
		((CARD_GAME_ANTE_CTX*) gm_CardGameState)->f4[1],
		((char) gm_ActiveTownIndex),
		((CARD_GAME_ANTE_CTX*) gm_CardGameState)->fac
	);
}

/* ADDRESS: GOLDTL 0x004a87b0 */
/* ADDRESS: GOLDDETL 0x00496b00 */
/* ADDRESS: GOLDDE 0x004a8690 */
void gm_SettleCardGameRound(void)
{
	int i;

	((CARD_GAME_SETTLE_CTX*) gm_CardGameState)->fb8 = gm_ResolveCardGameWinner();
	if (((CARD_GAME_SETTLE_CTX*) gm_CardGameState)->fb8 == 0) {
		cm_RequestTransferCurrencyNoKill(
			((CARD_GAME_SETTLE_CTX*) gm_CardGameState)->f4[1],
			-1,
			((char) gm_ActiveTownIndex),
			((CARD_GAME_SETTLE_CTX*) gm_CardGameState)->fa0
		);
	}
	for (i = 0; i < 24; i++) {
		((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i].count = 3;
		((CARD_DECK_ENTRY*) ai_kartenspiel_Storage.gm_CardGameSlots)[i].owner = 0;
	}
}

/* ADDRESS: GOLD 0x004a86f0 */
/* ADDRESS: GOLDTL 0x004a8810 */
/* ADDRESS: GOLDDETL 0x00496b60 */
/* ADDRESS: GOLDDE 0x004a86f0 */
void gm_PickCardGameBet(void)
{
	if (((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->activeSlot != 0) {
		if (((CardGameState_gm_PickCardGameBet*) gm_CardGameState)
				->slots[((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->activeSlot]
				.canFullBet != 0) {
			((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->currentBet =
				((unsigned short (*)(short)) gm_RandomMod)(
					(short) ((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->maxBet -
					(short) ((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->minBet
				) +
				((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->minBet;
		}
		else {
			((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->currentBet =
				gm_RandomMod(
					((((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->maxBet -
					  ((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->minBet) >>
					 1)
				) +
				((CardGameState_gm_PickCardGameBet*) gm_CardGameState)->minBet;
		}
	}
}
