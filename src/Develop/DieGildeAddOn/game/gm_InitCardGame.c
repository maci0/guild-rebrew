/* clang-format off */
#include <math.h>
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
#define MAXV(a, b) ((a) > (b) ? (a) : (b))

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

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

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
extern Card_1007ce0 gm_CardGameSlots[24];
extern Player gm_CardGamePlayers[2];
#include "Develop/Units/vfs/txt_text_ids.h"

unsigned short gm_RandomMod(int n);
int gm_FindHeadIconIndex(char* name);
int gm_SumQueryEntryValues(int a, unsigned char b);
int gm_AmountToUnits(int a, unsigned char b);
int gm_ConvertUnitsToAmount(int a, unsigned char b);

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
	memset(gm_CardGamePlayers, 0, sizeof(gm_CardGamePlayers));
	gm_CardGameState = (char*) game;
	memset(game, 0, sizeof(Game));
	((Game*) gm_CardGameState)->owner = owner;
	money = gm_AmountToUnits(
		gm_SumQueryEntryValues(((ENTITY_SLOT*) owner)->linked_list_head, gm_ActiveTownIndex),
		gm_ActiveTownIndex
	);
	d = MAXV(10000.0, money);
	((Game*) gm_CardGameState)->pot = gm_ConvertUnitsToAmount((d / (log10(d) + 1.0) * 0.1f), gm_ActiveTownIndex);
	((Game*) gm_CardGameState)->limit = ((Game*) gm_CardGameState)->pot / (gm_RandomMod(3) + 7);
	((Game*) gm_CardGameState)->stake = ((Game*) gm_CardGameState)->limit;
	((Game*) gm_CardGameState)->fb8 = 4;
	for (i = 0; i < 6; i++) {
		for (j = 0; j < 4; j++) {
			gm_CardGameSlots[i * 4 + j].rank = i;
			gm_CardGameSlots[i * 4 + j].suit = j;
		}
	}
	for (i = 0; i < 2; i++) {
		p = &gm_CardGamePlayers[i];
		if (i != 0) {
			p->kind = gm_CardGamePlayers[0].kind == 0;
		}
		else {
			p->kind = gm_RandomMod(2);
		}
		p->level = (char) gm_RandomMod(4) + 1;
		strncpy(p->first, txt_TextEntries[1006 + gm_RandomMod(0x95)], 0xf);
		if (p->kind == 0) {
			strncpy(p->name, txt_TextEntries[679 + gm_RandomMod(0xbf)], 0xf);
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
			strncpy(p->name, txt_TextEntries[TXT_FEMALE_NAMES + gm_RandomMod(0x70)], 0xf);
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
	return gm_ResetCardGameRound(game);
}
