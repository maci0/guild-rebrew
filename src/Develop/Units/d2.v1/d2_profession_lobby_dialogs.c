#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct {
	char pad0[0x5c];
	int x5c;
	char pad60[0x6c];
	char name[0x100];
	int x1cc;
	int x1d0;
	char pad1d4[0x2f4 - 0x1d4];
} Ctl;

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/text_log_record.h"
#include "Develop/Units/vfs/txt_text_ids.h"
extern char d2_PlayerProfession;
#include "Develop/Units/d2.v1/client_dialog_state.h"

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_CreateRadioGroup(int);
int d2_AddElementToWindow(int, int, int, int);
int main_RunFrameLoop(void*, int);
void d2_ShowChooseProfessionDialog(void);
void d2_UpdateRadioGroup(int);
char gm_GetRangeStatId(int, int);
void d2_DestroyForm(int);
#include "Develop/Units/d2.v1/d2_win.h"

extern int d2_NetLobbyForm;
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern int d2_LobbyChatLineCount;
extern int d2_LobbyChatPrevLineCount;
extern char* d2_LobbyLocalPlayerEntry;

/* Leading members of the record that lb_GetPlayerRecord returns. */
typedef struct {
	int id;
	int unknown_04;
	int unknown_08;
	int color;
} SCENE_ENTRY_HEAD;

SCENE_ENTRY_HEAD* lb_GetPlayerRecord(int);
int sprintf(char*, const char*, ...);

#if defined(REBREW_GOLD)
#define D2_PROF_CTL_V05C(h) (((D2_CONTROL_GOLD*) d2_Controls)[(h)].value_04c)
#define D2_PROF_CTL_FLAGS1D0(h) (((D2_CONTROL_GOLD*) d2_Controls)[(h)].flags_1c0)
#define D2_PROF_CTL_NAME(h) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[(h)] + 0xbc)
#define D2_PROF_CTL_V1CC(h) (*(int*) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[(h)] + 0x1bc))
#define D2_CHAT_WIN_LIMIT(id) (*(int*) ((char*) &((GuiWin*) d2_Windows)[(id)] + 0x244))
#define D2_CHAT_WIN_SCROLL(id) (*(int*) ((char*) &((GuiWin*) d2_Windows)[(id)] + 0x248))
#define D2_CHAT_WIN_HEIGHT(id) (((GuiWin*) d2_Windows)[(id)].height)
#else
#define D2_PROF_CTL_V05C(h) (*&((D2_CONTROL_TL*) d2_Controls)[(h)].value_05c)
#define D2_PROF_CTL_FLAGS1D0(h) (*&((D2_CONTROL_TL*) d2_Controls)[(h)].flags_1d0)
#define D2_PROF_CTL_NAME(h) ((char*) &((D2_CONTROL_TL*) d2_Controls)[(h)] + 0xcc)
#define D2_PROF_CTL_V1CC(h) (*&((D2_CONTROL_TL*) d2_Controls)[(h)].value_1cc)
#define D2_CHAT_WIN_LIMIT(id) (*(int*) &((D2_WIN*) d2_Windows)[(id)].pad3c[0x218])
#define D2_CHAT_WIN_SCROLL(id) (*(int*) &((D2_WIN*) d2_Windows)[(id)].pad3c[0x21c])
#define D2_CHAT_WIN_HEIGHT(id) (((D2_WIN*) d2_Windows)[(id)].height)
#endif

/* ADDRESS: GOLDTL 0x00593ff0 */
int d2_ChooseProfession(int a1)
{
	int grp;
	int r;
	int dlg;
	int types[11];
	int btns[11];
	int i;
	int t;
	int h;
	char* s;
	char* d;
	char c;

	r = 0;
	types[0] = 1;
	types[1] = 2;
	types[2] = 3;
	types[3] = 4;
	types[4] = 5;
	types[5] = 6;
	types[6] = 7;
	types[7] = 11;
	types[8] = 13;
	types[9] = 14;
	types[10] = 15;
	dlg = d2_LoadForm(0, 0, "Menu\\CHOOSEPROFESSION");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	io_AppendText((char*) (0x1afa));
	grp = d2_CreateRadioGroup(0);
	for (i = 0; i < 11; i++) {
		t = types[i];
		h = d2_AddElementToWindow(i % 3 * 96 + 100, (i / 3 + 1) * 80, t + 0x5a1, d2_CurrentWindowId);
		btns[i] = h;
		D2_PROF_CTL_V05C(h) = 1;
		D2_PROF_CTL_FLAGS1D0(h) = 3;
		s = txt_TextEntries[494 + t];
		d = D2_PROF_CTL_NAME(h);
		do {
			c = *s++;
			*d++ = c;
		} while (c != 0);
		D2_PROF_CTL_V1CC(h) = 0x56;
		d2_AddToRadioGroup(grp, h);
	}
	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((void*) d2_ShowChooseProfessionDialog, a1) != 0) {
		d2_UpdateRadioGroup(grp);
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 11; i++) {
				if (d2_CurrentElementId == btns[i]) {
					d2_PlayerProfession = gm_GetRangeStatId(types[i], 1);
					d2_DialogCloseRequested = 1;
					r = 1;
					break;
				}
			}
		}
	}
	d2_ClearRadioGroup(grp);
	d2_DestroyForm(dlg);
	return r;
}

/* ADDRESS: GOLDTL 0x005941e0 */
/* ADDRESS: GOLD 0x0058bb50 */
/* ADDRESS: GOLDDE 0x0058ba70 */
/* ADDRESS: GOLDDETL 0x00579ca0 */
void d2_RefreshNetLobbyChatLog(void)
{
	char buf[0x160];
	int last;
	int h;
	int n;
	char* e;
	SCENE_ENTRY_HEAD* p;

	last = -1;
	e = lb_GetFirstChatRecord();
	d2_SetForm(d2_NetLobbyForm, 5);
	h = D2_CHAT_WIN_LIMIT(d2_CurrentWindowId);
	io_AppendText((char*) ((int) "$C"));
	d2_LobbyChatLineCount = 0;
	while (e != 0) {
		d2_LobbyChatLineCount++;
		p = lb_GetPlayerRecord(((TEXT_LOG_RECORD*) e)->scene_entry_id);
		if (p != 0 && p->id == ((TEXT_LOG_RECORD*) e)->scene_entry_id) {
			n = p->color;
		}
		else {
			n = 9;
		}
		if (*(int*) (e + 0x64) != 0) {
			if ((((int*) d2_LobbyLocalPlayerEntry) != 0 && *(int*) (e + 0x64) == *((int*) d2_LobbyLocalPlayerEntry)) ||
				((TEXT_LOG_RECORD*) e)->scene_entry_id == *((int*) d2_LobbyLocalPlayerEntry)) {
				sprintf(buf, "$%dFF%s (%s): %s$A", n, e + 0x40, txt_TextEntries[17038], e);
			}
		}
		else {
			sprintf(buf, "$%dFF%s: %s$A", n, e + 0x40, e);
		}
		last = io_AppendText((char*) ((int) buf));
		e = lb_GetNextChatRecord();
	}
	if (d2_LobbyChatLineCount > d2_LobbyChatPrevLineCount && last >= 0 && h > D2_CHAT_WIN_HEIGHT(d2_CurrentWindowId)) {
		d2_LobbyChatPrevLineCount = d2_LobbyChatLineCount;
		n = h + 0x18;
		D2_CHAT_WIN_LIMIT(d2_CurrentWindowId) = n;
		D2_CHAT_WIN_SCROLL(d2_CurrentWindowId) = n - D2_CHAT_WIN_HEIGHT(d2_CurrentWindowId);
		d2_UpdateWindowScroll(d2_CurrentWindowId);
	}
}
