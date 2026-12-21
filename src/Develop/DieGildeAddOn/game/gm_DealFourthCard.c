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

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
/* clang-format on */
extern slot_1007ce8 g_1007ce8[];

/* ADDRESS: GOLD 0x004a8590 */
/* ADDRESS: GOLDTL 0x004a86b0 */
/* ADDRESS: GOLDDETL 0x00496a00 */
/* ADDRESS: GOLDDE 0x004a8590 */
void gm_DealFourthCard(void)
{
	int i;

	for (i = 0; i < 3; i++) {
		((FOURTH_CARD_GAME*) gm_CardGameState)->e[i].h = gm_DrawCard(i);
		((FOURTH_CARD_SLOT*) g_1007ce8)[((FOURTH_CARD_GAME*) gm_CardGameState)->e[i].h].flag = 1;
	}
	((FOURTH_CARD_GAME*) gm_CardGameState)->count++;
}
