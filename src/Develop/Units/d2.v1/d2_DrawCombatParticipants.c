#include "Develop/DieGildeAddOn/game/entity_slot.h"
#if defined(REBREW_GOLD)
typedef struct {
	char pad0[8];
	short f_c;
	char pada[6];
} Screen;
#else
typedef struct {
	char pad0[0xc];
	int f_c;
} Screen;
#endif
// SIZE 0x10

extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d2_Controls;
extern char str_empty[];

char* __cdecl gm_LookupEntityRecordIn32SlotTable(int);
int __cdecl d2_AddElementToWindow(int, int, int, int);
#ifndef REBREW_GOLD
int __cdecl d2_ShowTxt(int, int, char*, int);
#endif
int __cdecl gm_GetScaledEntitySkill(char*, int);
void __cdecl d2_DrawSegmentedBar(int, int, int, int);
float __cdecl gm_GetEntityHealthRatio(char*);
int __cdecl io_FormatTextBuffer(char*, char*, ...);
void __cdecl d2_SetLabelText(int, char*);
int* __cdecl gm_GetEquippedCombatGear(char*);
void __cdecl d2_SetElementScale(int, int);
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
/* ADDRESS: GOLDTL 0x004d5740 */
/* ADDRESS: GOLDDE 0x004c2690 */
void __cdecl d2_DrawCombatParticipants(char* ids, int originX, int originY)
{
	char buf[0x100];
	int total;
	int i;
	int div;
	int id;
	int x;
	int y;
	int h;
	ENTITY_SLOT* rec;
	int* p;
	float f;
	int v;

	total = 0;
	for (i = 0; i < 0x10; i++)
		if (*(int*) (ids + i * 4) != -1)
			total++;
	div = (((Screen*) d2_CurrentWindow)->f_c - 0x30) / (total + 1);
	for (i = 0; i < 0x10; i++) {
		id = *(int*) (ids + i * 4);
		if (id == -1)
			continue;
		rec = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(id);
		x = (i % 6 + 1) * div + originX;
		y = originY + (i / 6) * 100;
		d2_AddElementToWindow(x - 0x10, y, 0x5da, d2_CurrentWindowId);
		d2_AddElementToWindow(x - 4, y, rec->target_id, d2_CurrentWindowId);
		f = (float) gm_GetScaledEntitySkill((char *) rec, 3);
		d2_DrawSegmentedBar(x, y + 0x3c, (int) f, 0x4eb);
		h = d2_ShowTxt(x - 0x24, y - 0x11, str_empty, d2_CurrentWindowId);
		((D2_CONTROL_TL*) (d2_Controls))[h].width = 0x78;
		((D2_CONTROL_TL*) (d2_Controls))[h].value_06c = 1;
		((D2_CONTROL_TL*) (d2_Controls))[h].font = 0x56;
		io_FormatTextBuffer(buf, "%1N1 %i%", rec->entity_index.u16,
			     (int) (gm_GetEntityHealthRatio((char *) rec) * 100.0));
		d2_SetLabelText(h, buf);
		p = gm_GetEquippedCombatGear((char *) rec);
		if (p != 0 && *p != 0) {
			v = d2_AddElementToWindow(x + 0x28, y + 0xf, *p + 0xdf, d2_CurrentWindowId);
			d2_SetElementScale(v, -2);
		}
		if (rec->health.c == 0) {
			v = (int) -(rec->scale.f32);
			if (rec->f_24 == (float) v - 20.0) {
				d2_AddElementToWindow(x, y + 6, 0x3b, d2_CurrentWindowId);
			} else {
				d2_AddElementToWindow(x, y + 6, 0x37, d2_CurrentWindowId);
			}
		}
	}
}
