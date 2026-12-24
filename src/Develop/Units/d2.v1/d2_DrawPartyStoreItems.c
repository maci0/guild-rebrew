#include <stdio.h>
#include <string.h>

#pragma pack(push, 1)
typedef struct Item {
	unsigned short id;
	char pad2[0xa - 2];
	int owner;
	int count;
} Item;
#pragma pack(pop)

typedef struct Group {
	char pad0[0x14];
	int first;
} Group;

typedef struct Party {
	char pad0[0x100];
	int stores[3];
} Party;

typedef struct Slot {
	char pad0[0x18];
	int h;
	char pad1c[0x6c - 0x1c];
	int centered;
	char pad70[0x84 - 0x70];
	int color;
	char pad88[0x2f4 - 0x88];
} Slot;
/* SIZE 0x2f4 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_empty[];
#include "Develop/Units/vfs/txt_text_ids.h"

Group* gm_QueryEntities(int container_id, int arg_count, int filter_kind, ...);
int d2_AddElementToWindow(int x, int y, int id, int win);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x46];
	int value_06c;
	char pad60[0x14];
	short font;
	char pad76[0x2ec - 0x76];
} D2_CONTROL_TL;
#endif
void d2_SetLabelText(int, char*);
float gm_GetSeasonPrice(int, unsigned char);
void io_FormatTextBuffer(char*, char*, ...);
Item* gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDDETL 0x004c23e0 */
/* ADDRESS: GOLDDE 0x004d4090 */
int d2_DrawPartyStoreItems(int x, int y, int mode)
{
	int n;
	int total;
	int k;
	int tx;
	int lbl;
	char text[0x100];
	Item* e;
	int px;
	int py;

	n = 0;
	total = 0;
	for (k = 0; k < 3; k++) {
		if (((Party*) cut_ActiveBattleContext)->stores[k] == -1) {
			continue;
		}
		e = (Item*) gm_QueryEntities(0, 2, 7, 1, ((Party*) cut_ActiveBattleContext)->stores[k]);
		e = (Item*) gm_QueryEntities(((Group*) e)->first, 1, 0, 0x1dd);
		e = (Item*) gm_QueryEntities(((Group*) e)->first, 1, 5);
		for (; e != 0; e = gm_NextEntityQueryMatch()) {
			if (mode != 0 && (mode != 1 || e->owner != gm_LocalPlayerSlot) &&
				(mode != 2 || e->owner == gm_LocalPlayerSlot)) {
				continue;
			}
			px = x + n % 5 * 0x78;
			py = y + n / 5 * 0x60;
			d2_AddElementToWindow(px, py, 0x525, d2_CurrentWindowId);
			d2_AddElementToWindow(px, py, e->id + 0xdf, d2_CurrentWindowId);
			tx = px - 0x10;
			lbl = d2_ShowTxt(tx, py - 0xf, &(*str_empty), d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[lbl].font = 0x56;
			((D2_CONTROL_TL*) d2_Controls)[lbl].width = 0x50;
			((D2_CONTROL_TL*) d2_Controls)[lbl].value_06c = 1;
			sprintf(text, "%i ", e->count);
			strcat(text, txt_TextEntries[16360]);
			d2_SetLabelText(lbl, text);
			lbl = d2_ShowTxt(tx, py + 0x34, &(*str_empty), d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[lbl].font = 0x56;
			((D2_CONTROL_TL*) d2_Controls)[lbl].width = 0x50;
			((D2_CONTROL_TL*) d2_Controls)[lbl].value_06c = 1;
			io_FormatTextBuffer(text, "%T", (int) gm_GetSeasonPrice(e->id, gm_ActiveTownIndex) * e->count);
			d2_SetLabelText(lbl, text);
			total = (gm_GetSeasonPrice(e->id, gm_ActiveTownIndex) * e->count + total);
			n++;
		}
	}
	return total;
}
