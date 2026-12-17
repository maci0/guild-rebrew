typedef struct {
	char pad0[0x50];
	short w;
	short h;
} D2_TILE_SPRITE_DEF;
/* SIZE 0x54 */

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int f5c;
	char pad60[0x1d0 - 0x60];
	int f1d0;
	char pad1d4[0x2f0 - 0x1d4];
	char* owner;
} D2_TILE_CONTROL;

typedef struct {
	char* e;
	int tile;
	int bar;
	char padc[0xc];
	int icon;
	int f1c;
	int f20;
	int f24;
	int f28;
	char pad2c[4];
	int f30;
} D2_PERSON_TILE_SEL;

#ifndef REBREW_GOLD
#endif
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif

#include "Develop/DieGildeAddOn/game/game_player.h"

#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short x, short y, int a3, int win);
#else
int d2_AddElementToWindow(int x, int y, int a3, int win);
#endif
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_SetElementEnabled(int i, int flag);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLDTL 0x005caaa0 */
/* ADDRESS: GOLDDETL 0x005ac530 */
int d2_DrawPersonTile(int x, int y, int win, D2_PERSON_TILE_SEL* selection)
{
	int cx;
	int b;

	cx = x + ((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].w / 2;
	selection->tile = d2_AddElementToWindow(x, y, 0x5da, d2_CurrentWindowId);
	selection->bar = -1;
	if (selection->e != 0) {
		selection->icon = d2_AddElementToWindow(
			cx - ((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[*(int*) (selection->e + 0x18c)].w / 2 - 3,
			y + 1,
			*(int*) (selection->e + 0x18c),
			d2_CurrentWindowId
		);
		d2_AddElementToWindow(x + 3, y + 3, selection->f1c, d2_CurrentWindowId);
		if (selection->f20 != 0) {
			d2_AddElementToWindow(
				x + 3,
				((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].h + y - 0x13,
				selection->f20,
				d2_CurrentWindowId
			);
		}
		if (selection->f24 != 0) {
			d2_AddElementToWindow(
				((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].w + x - 0x10,
				y + 3,
				selection->f24,
				d2_CurrentWindowId
			);
		}
		d2_AddElementToWindow(
			((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].w + x - 0x10,
			((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].h + y - 0x13,
			selection->f28,
			d2_CurrentWindowId
		);
		if (selection->e[2] != 6) {
			b = d2_AddWindowValueGauge(
				cx - 0x23,
				((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].h + y + 2,
				0x40,
				0,
				0x64,
				0x75,
				0x442,
				d2_CurrentWindowId
			);
			selection->bar = b;
			if (selection->e[2] == 7) {
				d2_SetElementValue(b, 0, 0x64, 0, 1);
			}
			else {
				d2_SetElementValue(
					selection->bar,
					0,
					0x64,
					(int) gm_CalcEntityFavor(gm_LocalPlayerSlot, *(unsigned short*) selection->e, 1)
				);
			}
			d2_SetElementEnabled(selection->bar, 0);
		}
		if (*(int*) (selection->e + 0x210) == ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id) {
			d2_AddElementToWindow(((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].w + x, y, 0x6d3, d2_CurrentWindowId);
		}
		if (selection->f30 != 0) {
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_Controls)[selection->tile].value_04c = 1;
			((D2_CONTROL_GOLD*) d2_Controls)[selection->tile].flags_1c0 = 3;
			*(char**) ((D2_CONTROL_GOLD*) d2_Controls)[selection->tile].unknown_2e8 = selection->e;
#else
			((D2_CONTROL_TL*) d2_Controls)[selection->tile].value_05c = 1;
			((D2_CONTROL_TL*) d2_Controls)[selection->tile].flags_1d0 = 3;
			((D2_CONTROL_TL*) d2_Controls)[selection->tile].associated_object = selection->e;
#endif
		}
		if (selection->e[2] == 5 || selection->e[2] == 6 || selection->e[2] == 7) {
			d2_AddElementToWindow(x - 0x20, y, *(int*) (selection->e + 0x54), d2_CurrentWindowId);
		}
	}
	else {
		d2_AddElementToWindow(
			cx - ((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1275].w / 2 - 3,
			y + 1,
			0x4fb,
			d2_CurrentWindowId
		);
	}
	return 0;
}
