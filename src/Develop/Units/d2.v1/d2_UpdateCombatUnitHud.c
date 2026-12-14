#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdio.h>
extern char str_1N1_i[9];

typedef struct {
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

extern GUI_ENTRY d2_CombatUnitCards[6];
extern char d2_WindowElementIdView[];
#include "Develop/Units/d2.v1/d2_gui.h"

extern char str_empty[];

void d2_AddDisplayCounter(int key, int amt);
void io_FormatTextBuffer(char*, char*, ...);
void d2_SetLabelText(int, char*);
int d2_AddElementToWindow(int, int, int, int);
char* gm_FindEntityActiveItem(char*);
void d2_SetSlotVisibility(int, int);

#if defined(REBREW_GOLD)
extern int cut_CombatSelectedUnitCount;
#define HUD_CARD_END 0x9304c0
#define HUD_COUNTER cut_CombatSelectedUnitCount
#define HUD_WINDOW_STRIDE 0x3c4
#elif defined(REBREW_GOLDDE)
#define HUD_CARD_END 0x95c680
#define HUD_COUNTER (*(int*)0x71c1d8)
#define HUD_WINDOW_STRIDE 0x3cc
#else
#define HUD_CARD_END 0x9b4900
#define HUD_COUNTER (*(int*)0x772eb8)
#define HUD_WINDOW_STRIDE 0x3cc
#endif

#ifdef REBREW_GOLD
#define HUD_CONTROL_SELECTION(id) (d2_Controls[id].f28)
#define HUD_CONTROL_VALUE(id) (d2_Controls[id].f08)
#else
#define HUD_CONTROL_SELECTION(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_038)
#define HUD_CONTROL_VALUE(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_008)
#endif

/* ADDRESS: GOLDTL 0x004d0a20 */
/* ADDRESS: GOLDDE 0x004bdd10 */
void d2_UpdateCombatUnitHud(void)
{
	char buf[0x100];
	GUI_ENTRY* q;
	char* v;
	int* r;
	int val;
	int saved;
	char* item;
	int i;

	if (d2_DialogButtonAction != -1) {
		q = (GUI_ENTRY*) (HUD_CARD_END - 0xc0);
		do {
			if (q->win != -1 && d2_CurrentElementId == q->icon) {
				if (HUD_CONTROL_SELECTION(q->icon) != 0) {
					*(char*) ((int) q->unit + 0x188) = 1;
				}
				else {
					*(char*) ((int) q->unit + 0x188) = 0;
				}
			}
			q++;
		} while ((int) q < HUD_CARD_END);
	}
	ResetDisplayCounters();
	HUD_COUNTER = 0;
	for (i = 0; i < 6; i++) {
		if (d2_CombatUnitCards[i].win != -1) {
			v = d2_CombatUnitCards[i].unit;
			if (*(int*) (*(int*) (*(int*) (v + 0x184) + 0x34) + 0x218) == 1) {
				d2_SetSlotVisibility(
					((int*) d2_WindowElementIdView)[d2_CombatUnitCards[i].win * (HUD_WINDOW_STRIDE / 4)],
					0
				);
				d2_SetSlotVisibility(
					((int*) d2_WindowElementIdView)[d2_CombatUnitCards[i].frame * (HUD_WINDOW_STRIDE / 4)],
					0
				);
			}
			else {
				if (v[0x188] != 0) {
					((void (*)(int, int)) d2_AddDisplayCounter)(*(int*) (v + 0x18c), 1);
					d2_SetElementValue(d2_CombatUnitCards[i].icon, 1);
					HUD_COUNTER += 1;
				}
				else {
					d2_SetElementValue(d2_CombatUnitCards[i].icon, 0);
				}
				v = d2_CombatUnitCards[i].unit;
				io_FormatTextBuffer(
					buf,
					str_1N1_i,
					*(unsigned short*) d2_CombatUnitCards[i].unit,
					(int) (gm_GetEntityHealthRatio(v) * dbl_100_0)
				);
				d2_SetLabelText(d2_CombatUnitCards[i].text, buf);
				r = (int*) gm_GetUnitWeaponSpec(d2_CombatUnitCards[i].unit);
				if (r != 0 && *r != 0) {
					if (d2_CombatUnitCards[i].name != -1) {
						val = HUD_CONTROL_VALUE(d2_CombatUnitCards[i].name);
						if (val != *r + 0xdf) {
							saved = d2_CombatUnitCards[i].name;
							if (saved != -1) {
								d2_DestroyElement(saved);
							}
							goto relabel;
						}
						goto have_label;
					}
				relabel:
					d2_CurrentWindowId = d2_CombatUnitCards[i].win;
					d2_CombatUnitCards[i].name = d2_AddElementToWindow(0x54, 0xf, *r + 0xdf, d2_CurrentWindowId);
					d2_SetElementScale(d2_CombatUnitCards[i].name, 0xfffffffe);
				have_label:
					if (d2_CombatUnitCards[i].label != -1) {
						val = r[0x16];
						if (val == 1 || val == 2) {
							item = gm_FindEntityActiveItem(d2_CombatUnitCards[i].unit);
							if (item != 0) {
								sprintf(buf, "%i", *(int*) (item + 0x20));
								d2_SetLabelText(d2_CombatUnitCards[i].label, buf);
							}
							else {
								saved = d2_CombatUnitCards[i].label;
								if (saved != -1) {
									d2_SetLabelText(saved, str_empty);
								}
							}
						}
						else {
							saved = d2_CombatUnitCards[i].label;
							if (saved != -1) {
								d2_SetLabelText(saved, str_empty);
							}
						}
					}
				}
			}
		}
	}
}
