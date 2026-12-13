#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern int d2_DialogCloseRequested;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_CreateRadioGroup(int);
int d2_CreateWindowTextButton(int, int, int);
char* gm_QueryEntities(int, int, int, ...);
void d2_AddToRadioGroup(int, int);
void d2_SelectRadioGroup(int, int);
void d2_ResetSelectionAndInput(void);
int d2_ClearWindowChildren(int, int);
int d2_GetFormWindow(int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_ClearRadioGroup(int);
void d2_DestroyForm(int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int main_RunFrameLoop(void* fn, int arg);
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_RadioGroupItems[1];
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x4ac7a0: paired native operands (D18) */
#define ADDR_14A56E8 0x144a648
#else
#define ADDR_14A56E8 0x14a56e8
#endif
/* ADDRESS: GOLDTL 0x004bec20 */
/* ADDRESS: GOLDDE 0x004ac7a0 */
unsigned int d2_ChooseRoutingGood(BUILDING_RECORD* a0, int a1, unsigned int a2)
{
	int k;
	int i;
	int n;
	unsigned int selection;
	int v18;
	int v2;
	int closeButton;
	int g;
	int v6;
	unsigned int v7;
	int x;
	int y;
	char* p;
	OBJECT_INSTANCE* p2;
	int ids[7];
	int list[0x30];
	int items[0x30];
	int handles[0x4c];

	selection = a2;
	v2 = 1;
	v18 = -1;
	ids[0] = 0x95;
	ids[1] = 0x92;
	ids[2] = 0x93;
	ids[3] = 0x94;
	ids[4] = 0x97;
	ids[5] = 0x96;
	ids[6] = 0x2db;
	g = d2_LoadForm(0, 0, "misc\\routing_choose_good_enhanced");
	d2_CenterDialogWindows(g);
	d2_SetForm(g, 1);
	io_AppendText("$Z%2N3$A%1G", a0->slot_index.u16, a0);
	d2_SetForm(g, 4);
	closeButton = d2_GetWindowListItem(g, 4, io_AppendText((char*) (0x7d)));
	d2_SetForm(g, 3);
	k = d2_CreateRadioGroup(0);
	n = 4;
	i = 0;
	do {
		v6 = d2_CreateWindowTextButton(0, n, *(int*) (ADDR_14A56E8 + i));
		handles[i >> 2] = v6;
		v7 = gm_QueryEntities(a0->f_5d.s32, 2, 6, 0, *(ids + (i >> 2)));
		*(int*) (&((D2_CONTROL_TL*) (d2_Controls))[v6].associated_object) = v7;
		d2_AddToRadioGroup(k, v6);
		n += 0x1e;
		i += 4;
	} while (n < 0xd6);
	d2_SelectRadioGroup(k, 0);
	d2_ResetSelectionAndInput();
	n = k * 0x23;
	for (;;) {
		if (io_RightButtonReleased != 0 || selection != 0 ||
			(d2_DialogButtonAction != -1 && d2_CurrentElementId == closeButton)) {
			d2_DialogCloseRequested = 1;
		}
		if (*(d2_RadioGroupItems + n) != v18 || v2) {
			d2_SetForm(g, 2);
			d2_ClearWindowChildren(d2_GetFormWindow(g, 2), 0);
			for (i = 0; i < 0x30; i++) {
				list[i] = -1;
			}
			i = 0;
			v6 = *(int*) (&((D2_CONTROL_TL*) (d2_Controls))[handles[d2_RadioGroupItems[n]]].associated_object);
			p = gm_QueryEntities(
				(v6 = *(int*) (&((D2_CONTROL_TL*) (d2_Controls))[handles[*(d2_RadioGroupItems + n)]].associated_object),
				 v6 != 0 ? *(unsigned int*) (v6 + 0x14) : a0->f_5d.u32),
				1,
				0,
				0xff
			);
			if (p != 0) {
				p2 = (OBJECT_INSTANCE*) gm_QueryEntities(*(unsigned int*) (p + 0x14), 1, 5);
				while (p2 != 0) {
					y = (i / 4) * 0x40;
					x = (i % 4) * 0x40;
					v6 = d2_AddElementToWindow(
						(x = (i % 4) * 0x40, x),
						(y = (i / 4) * 0x40, y),
						(v7 = p2->type.u16, v7 + 0xdf),
						d2_CurrentWindowId
					);
					list[i] = v6;
					((D2_CONTROL_TL*) (d2_Controls))[v6].value_05c = 1;
					((D2_CONTROL_TL*) (d2_Controls))[v6].flags_1d0 = 3;
					((D2_CONTROL_TL*) (d2_Controls))[v6].value_1e4 = 0x525;
					items[i] = p2->type.u16;
					p2 = gm_NextEntityQueryMatch();
					i++;
				}
			}
			items[i] = 0;
			v6 = d2_AddElementToWindow((i % 4) * 0x40 + 7, (i / 4) * 0x40 + 7, 0x527, d2_CurrentWindowId);
			list[i] = v6;
			v2 = 0;
			((D2_CONTROL_TL*) (d2_Controls))[v6].value_05c = 1;
			((D2_CONTROL_TL*) (d2_Controls))[v6].flags_1d0 = 3;
			v18 = *(d2_RadioGroupItems + n);
		}
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 0x30; i++) {
				if (d2_CurrentElementId == list[i]) {
					selection = items[i];
					break;
				}
			}
		}
		if (!main_RunFrameLoop((void*) d2_ChooseRoutingGood, 0x657c7)) {
			d2_ClearRadioGroup(k);
			d2_DestroyForm(g);
			io_ClearInputState();
			return selection;
		}
	}
}
