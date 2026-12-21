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

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
/* clang-format on */
extern slot_1007ce8 g_1007ce8[];

/* ADDRESS: GOLD 0x004a85e0 */
/* ADDRESS: GOLDTL 0x004a8700 */
/* ADDRESS: GOLDDETL 0x00496a50 */
/* ADDRESS: GOLDDE 0x004a85e0 */
void gm_DealFifthCard(void)
{
	int i;

	for (i = 0; i < 3; i++) {
		((FIFTH_CARD_GAME*) gm_CardGameState)->e[i].h = gm_DrawCard(i);
		((FIFTH_CARD_SLOT*) g_1007ce8)[((FIFTH_CARD_GAME*) gm_CardGameState)->e[i].h].flag = 1;
	}
	((FIFTH_CARD_GAME*) gm_CardGameState)->count++;
}
