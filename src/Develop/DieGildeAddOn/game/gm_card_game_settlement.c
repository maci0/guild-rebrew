typedef struct {
	char pad0[0x4];
	int* f4;
	char pad8[0x98];
	int fa0;
	char pada4[0x8];
	int fac;
} CARD_GAME_ANTE_CTX;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void cm_RequestTransferCurrencyNoKill(int, int, char, int);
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

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern slot_1007ce8 g_1007ce8[];

/* ADDRESS: GOLDTL 0x004a8770 */
/* ADDRESS: GOLDDETL 0x00496ac0 */
/* ADDRESS: GOLDDE 0x004a8650 */
void gm_CollectCardGameAnte(void)
{
	((CARD_GAME_ANTE_CTX*) gm_CardGameState)->fa0 = ((CARD_GAME_ANTE_CTX*) gm_CardGameState)->fac * 3;
	cm_RequestTransferCurrencyNoKill(
		-1,
		((CARD_GAME_ANTE_CTX*) gm_CardGameState)->f4[1],
		(*(char*) &gm_ActiveTownIndex),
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
			(*(char*) &gm_ActiveTownIndex),
			((CARD_GAME_SETTLE_CTX*) gm_CardGameState)->fa0
		);
	}
	for (i = 0; i < 24; i++) {
		((CARD_GAME_SLOT_STATE*) g_1007ce8)[i].state = 3;
		((CARD_GAME_SLOT_STATE*) g_1007ce8)[i].flag = 0;
	}
}
