/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>

#include "Develop/Units/d3/d3_object_view_tl.h"
/* clang-format on */
typedef struct {
	char pad0[0x18];
	int x18;
	int x1c;
	char pad20[0x18];
	int x38;
	char pad3c[0x20];
	int x5c;
	char pad60[0x170];
	int x1d0;
	char pad1d4[0x2f4 - 0x1d4];
} Ctl;
/* SIZE 0x2f4 */

extern int* lb_LobbyPlayerList;
extern int d2_NetLobbyForm;
#include "Develop/Units/vfs/txt_text_ids.h"
extern int d2_LobbyPlayerSlotButtons[];
extern char* d2_LobbyLocalPlayerEntry;
extern int d2_NetLobbySelectedPlayerIdx;
extern int d2_NetLobbySelectedPlayerId;

void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int sprintf(char*, const char*, ...);
int d2_AddElementToWindow(int, int, int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#if defined(REBREW_GOLD)
#define D2_CTRL_ARR ((D2_CONTROL_GOLD*) d2_Controls)
#define D2_CTRL_F5C(h) (D2_CTRL_ARR[(h)].value_04c)
#define D2_CTRL_FLAGS(h) (D2_CTRL_ARR[(h)].flags_1c0)
#define D2_CTRL_F38(h) (D2_CTRL_ARR[(h)].value_028)
#else
#define D2_CTRL_ARR ((D2_CONTROL_TL*) d2_Controls)
#define D2_CTRL_F5C(h) (D2_CTRL_ARR[(h)].value_05c)
#define D2_CTRL_FLAGS(h) (D2_CTRL_ARR[(h)].flags_1d0)
#define D2_CTRL_F38(h) (D2_CTRL_ARR[(h)].value_038)
#endif

/* ADDRESS: GOLDDETL 0x00579200 */
void d2_PopulateNetLobbyPlayerList(void)
{
	int y;
	int i;
	char buf[0x100];
	char* p;
	int h;

	y = 10;
	d2_SetForm(d2_NetLobbyForm, 1);
	io_AppendText((char*) ((int) "$C"));
	for (i = 0; i < 8; i++) {
		p = lb_GetPlayerRecord(lb_LobbyPlayerList[i + 1]);
		if (p != 0) {
			h = d2_AddElementToWindow(5, y, ((D3_OBJECT_VIEW_TL*) p)->f_c + 0x59a, d2_CurrentWindowId);
			sprintf(
				buf,
				"%s %s %s ",
				p[0x10] == 0 ? txt_TextEntries[TXT_MALE_TITLE_FIRST] : txt_TextEntries[TXT_FEMALE_TITLE_FIRST],
				p + 0x12,
				p + 0x22
			);
			if (((D3_OBJECT_VIEW_TL*) p)->f_4 != 0) {
				strcat(buf, txt_TextEntries[17037]);
			}
			d2_ShowTxt(D2_CTRL_ARR[h].width + 10, y, buf, d2_CurrentWindowId);
			y = y + D2_CTRL_ARR[h].height + 5;
			d2_LobbyPlayerSlotButtons[i] = h;
			if (p == d2_LobbyLocalPlayerEntry) {
				d2_NetLobbySelectedPlayerIdx = i;
			}
			else {
				D2_CTRL_F5C(h) = 1;
				D2_CTRL_FLAGS(h) = 3;
			}
			if (d2_NetLobbySelectedPlayerId == ((D3_OBJECT_VIEW_TL*) p)->f_0.s32) {
				D2_CTRL_F38(h) = 1;
			}
		}
	}
}
