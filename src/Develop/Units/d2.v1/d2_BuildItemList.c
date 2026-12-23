/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	char pad0[0x14];
	short x14;
	char pad16[0x44 - 0x16];
	int x44;
	char pad48[4];
	int x4c;
	char pad50[0xc];
	int x5c;
	char pad60[0x2ec - 0x60];
} Ctl;
/* SIZE 0x2ec */

typedef struct {
	int icon;
	int name;
	int info;
	int id;
	unsigned char owner;
	char pad11[0xb];
} Row;
/* SIZE 0x1c */

typedef struct {
	char pad0[8];
	short width;
} Screen;

extern char* d2_CurrentWindow;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#include "Develop/Units/vfs/txt_text_ids.h"

void d2_SetForm(int, int);
int d2_AddWindowField(int, int, int, int, int);
int d2_AddElementToWindow(short, short, int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void io_FormatTextBuffer(void*, char*, ...);
void d2_SetLabelText(int, char*);
void d2_SetElementFont(int, int);

/* ADDRESS: GOLDDE 0x0059c450 */
void d2_BuildItemList(Row* rows, int form_id, int sub_form, int mode)
{
	char buf[0x80];
	int i;

	for (i = 0; i < 16; i++) {
		if (rows[i].id == 0) {
			return;
		}
		d2_SetForm(form_id, sub_form);
		if (mode != 0) {
			rows[i].icon = d2_AddWindowField(
				(((Screen*) d2_CurrentWindow)->width - 0x30) >> 1,
				i * 0x4c,
				rows[i].id + 0xdf,
				0x82,
				d2_CurrentWindowId
			);
		}
		else {
			rows[i].icon = d2_AddElementToWindow(
				(((Screen*) d2_CurrentWindow)->width - 0x30) >> 1,
				i * 0x4c,
				rows[i].id + 0xdf,
				d2_CurrentWindowId
			);
			((Ctl*) d2_Controls)[rows[i].icon].x4c = 1;
		}
		((Ctl*) d2_Controls)[rows[i].icon].x44 = 1;
		rows[i].name =
			d2_ShowTxt((((Screen*) d2_CurrentWindow)->width - 0xbe) >> 1, i * 0x4c + 0x30, "", d2_CurrentWindowId);
		io_FormatTextBuffer(buf, "%S", (int) txt_TextEntries[TXT_OBJEKT_NAMES + rows[i].id * 2]);
		d2_SetLabelText(rows[i].name, buf);
		d2_SetElementFont(rows[i].icon, 0x54);
		d2_SetElementFont(rows[i].name, 0x54);
		((Ctl*) d2_Controls)[rows[i].name].x5c = 1;
		((Ctl*) d2_Controls)[rows[i].name].x14 = 0xbe;
		rows[i].info =
			d2_ShowTxt((((Screen*) d2_CurrentWindow)->width - 0xbe) >> 1, i * 0x4c + 0x3f, "", d2_CurrentWindowId);
		io_FormatTextBuffer(buf, "%s", gm_TownTable + rows[i].owner * 0x2f4);
		d2_SetLabelText(rows[i].info, buf);
		d2_SetElementFont(rows[i].info, 0x54);
		((Ctl*) d2_Controls)[rows[i].info].x5c = 1;
		((Ctl*) d2_Controls)[rows[i].info].x14 = 0xbe;
	}
}
