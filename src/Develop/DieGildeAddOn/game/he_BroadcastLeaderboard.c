/* Build the trade/shop inventory page: a header record with the five column
 * captions, the player's name and the two total labels, then one detail record
 * per listed entity, each handed to the page builder nt_SendBroadcast. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/Units/net/net.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char gm_CityDisplayNames[];
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(char*, int, int, int);
void gm_RankPlayers(int*, char*);
int io_FormatTextBuffer(char*, char*, ...);
int gm_AmountToUnits(int, unsigned char);

#pragma pack(push, 1)
typedef struct {
	int a;
	char b;
} s5_559200;
#pragma pack(pop)

/* ADDRESS: GOLDTL 0x00559200 */
/* ADDRESS: GOLDDETL 0x0053f560 */
/* ADDRESS: GOLDDE 0x00550ee0 */
/* ADDRESS: GOLD 0x00551130 */
void he_BroadcastLeaderboard(char* o)
{
	int n;
	char g[0xbc];
	char h[0xd0];
	char text[0x100];
	char rows[8][0x24];
	int i;
	char* e;

	n = 8;
	switch (*(int*) (o + 0x70)) {
	case 1:
		gm_AddTime(o + 0x52, 0x18, 0, 0);
		*(unsigned short*) (o + 0x56) = 7;
		*(int*) (o + 0x58) = 0;
		*(int*) (o + 0x70) = 0;
		return;
	case 0:
		gm_RankPlayers(&n, rows[0]);
		*(unsigned short*) (h + 0) = 1;
		*(unsigned short*) (h + 2) = 3;
		*(unsigned short*) (h + 4) = 0xcf;
		for (i = 0; i < 5; i++) {
			io_FormatTextBuffer(text, "%s", i + 0x16b7);
			strncpy(h + 6 + i * 0x18, text, 0x18);
			h[6 + i * 0x18 + 0x17] = 0;
		}
		strcpy(h + 0x7e, gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4);
		strcpy(h + 0x9e, "Verm\xf6gen");
		strcpy(h + 0xb6, "Gewinnpunkte");
		h[0xce] = n;
		nt_SendBroadcast(h, *(unsigned short*) (h + 4));
		for (i = 0; i < n; i++) {
			*(unsigned short*) (g + 0) = 1;
			*(unsigned short*) (g + 2) = 2;
			*(unsigned short*) (g + 4) = 0xb9;
			e = ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) rows[i]]);
			*(int*) (g + 6) = ((ENTITY_SLOT*) e)->entity_id.s32;
			*(int*) (g + 0xa) = gm_AmountToUnits(*(int*) (rows[i] + 4), gm_ActiveTownIndex);
			*(int*) (g + 0xe) = *(int*) (rows[i] + 0x20);
			g[0x12] = n;
			if (e[2] == 6 || e[2] == 7) {
				g[0x13] = 1;
			}
			else {
				g[0x13] = 2;
			}
			*(s5_559200*) (g + 0x14) = *(s5_559200*) (e + 0x80);
			strncpy(g + 0x19, e + 0x30, 0x18);
			g[0x30] = 0;
			io_FormatTextBuffer(text, "%s", (e[9] ? 0x18f : 0x130) + (unsigned char) e[0x164]);
			strncpy(g + 0x31, text, 0x20);
			g[0x50] = 0;
			io_FormatTextBuffer(text, "%s", (e[9] ? 0x11e : 0x114) + (unsigned char) e[0xd]);
			strncpy(g + 0x51, text, 0x20);
			g[0x50] = 0;
			io_FormatTextBuffer(text, "%s", (e[9] ? 0x27b : 0x253) + (unsigned char) e[0x166]);
			strncpy(g + 0x71, text, 0x24);
			g[0x94] = 0;
			io_FormatTextBuffer(text, "%s", (e[9] ? 0x27b : 0x253) + (unsigned char) e[0x169]);
			strncpy(g + 0x95, text, 0x24);
			g[0xb8] = 0;
			nt_SendBroadcast(g, *(unsigned short*) (g + 4));
		}
		*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
		gm_AddTime(o + 0x52, 1, 0, 0);
		if (*(unsigned short*) (o + 0x56) >= 0x15) {
			*(int*) (o + 0x70) += 1;
		}
		break;
	}
}
