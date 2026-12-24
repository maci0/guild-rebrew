typedef struct GUI_ENTRY {
	int icon;
	int frame;
	int win;
	int unused0c;
	int text;
	int name;
	int label;
	char* unit;
} GUI_ENTRY;
/* SIZE 0x20 */

typedef struct Slot {
	char pad0[0x18];
	int h;
	char pad1c[0x58 - 0x1c];
	int shadow;
	char pad5c[0x6c - 0x5c];
	int centered;
	char pad70[0x84 - 0x70];
	int color;
	char pad88[0x2f4 - 0x88];
} Slot;
/* SIZE 0x2f4 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_win.h"
#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x14];
	short val14;
	char pad16[0x27c - 0x16];
	short val27c;
	char pad27e[0x3c4 - 0x27e];
} D2_WIN;
#define D2_WIN_F1(w) ((D2_WIN*) d2_Windows)[w].val14
#define D2_WIN_F2(w) ((D2_WIN*) d2_Windows)[w].val27c
#else
#define D2_WIN_F1(w) (*(int*) &((D2_WIN*) d2_Windows)[w].pad14[0xc])
#define D2_WIN_F2(w) (*(int*) &((D2_WIN*) d2_Windows)[w].pad280[12])
#endif

/* SIZE 0x3cc */

typedef struct Game {
	unsigned short id;
} Game;

extern GUI_ENTRY d2_CombatUnitCards[6];
extern char str_empty[];
#include "Develop/client_types.h"
#ifdef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#else
extern Win_1015f40 d2_Windows[0x60];
#endif

int gm_GetEntityControlMask(int entityIndex, char* entityRecord);
int d2_CreateElement(int x, int y, int resourceId);
int d2_CreateWindow(int x, int y, int w, int h, int flags);
char** gm_GetEquippedCombatGear(char* x);
int d2_AddElementToWindow(int x, int y, int image, int win);
void d2_SetElementScale(int id, int scale);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x48 - 0x16];
	int value_058;
	char pad4c[0x5c - 0x4c];
	int value_06c;
	char pad60[0x74 - 0x60];
	short font;
	char pad76[0x2ec - 0x76];
} D2_CONTROL_TL;
#endif
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDETL 0x004bdf60 */
/* ADDRESS: GOLDDE 0x004cfc10 */
void d2_InitCombatUnitCards(void)
{
	char* unit;
	char** name;
	float length;
	int i;
	int k;

	for (i = 0; i < 6; i++) {
		d2_CombatUnitCards[i].win = -1;
		d2_CombatUnitCards[i].icon = -1;
		d2_CombatUnitCards[i].unused0c = -1;
		d2_CombatUnitCards[i].text = -1;
		d2_CombatUnitCards[i].label = -1;
		d2_CombatUnitCards[i].name = -1;
	}
	k = 0;
	for (i = 0; i < 0x1f; i++) {
		if (k >= 6) {
			break;
		}
		unit = ch_ContextCharacters[i];
		if (unit != 0 && (gm_GetEntityControlMask(((Game*) cut_ActivePlayerEntity)->id, unit) & 0x800) != 0) {
			d2_CombatUnitCards[k].frame = d2_CreateElement(k * 0x80 + 0x18, 0xf, 0x5da);
			d2_CombatUnitCards[k].win = d2_CreateWindow(k * 0x80, 0, 0x80, 0x4b, 0x110);
			name = gm_GetEquippedCombatGear(unit);
			if (name != 0 && *name != 0) {
				d2_CombatUnitCards[k].name = d2_AddElementToWindow(0x54, 0xf, (int) (*name + 0xdf), d2_CurrentWindowId);
				d2_SetElementScale(d2_CombatUnitCards[k].name, -2);
				d2_CombatUnitCards[k].label = d2_ShowTxt(0x54, 0x26, &(*str_empty), d2_CurrentWindowId);
				((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].label].font = 0x54;
				((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].label].width = 0x18;
				((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].label].value_06c = 1;
			}
			d2_CombatUnitCards[k].unit = unit;
			D2_WIN_F1(d2_CombatUnitCards[k].win) = 0;
			D2_WIN_F2(d2_CombatUnitCards[k].win) = 0x54;
			d2_CombatUnitCards[k].icon = d2_AddElementToWindow(0x28, 0x11, *(int*) (unit + 0x18c), d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].icon].value_058 = 1;
			d2_CombatUnitCards[k].text = d2_ShowTxt(0, 0, &(*str_empty), d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].text].font = 0x54;
			((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].text].width = 0x80;
			((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].text].value_06c = 1;
			length = (gm_GetScaledEntitySkill(unit, 3));
			d2_DrawSegmentedBar(0x24, 0x41, length, 0x4df);
			k++;
		}
	}
	d2_UpdateCombatUnitHud();
}
