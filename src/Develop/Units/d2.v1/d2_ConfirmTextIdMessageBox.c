#include "Develop/Units/d2.v1/control_kinds.h"
typedef struct IdList {
	char pad0[0x28];
	int* ids;
	int count;
} IdList;

typedef struct Obj2f4 {
	char pad0[0x20];
	int kind;
	char pad24[0x2f4 - 0x24];
} Obj2f4;
/* SIZE 0x2f4 */

extern volatile int gm_GameTicks;
extern char d2_ConfirmTextMsgBoxLock;
extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char s_68d760[];
extern char s_68d74c[];
extern char s_68d730[];
extern char s_68d714[];
extern char s_68d704[];

int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CenterDialogWindows(int);
int d2_CreateRadioGroup(int n, ...);
int main_RunFrameLoop(void*, int);
void d2_UpdateRadioGroup(int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define CONFIRM_ACCEPT 0
#define CONFIRM_COUNT (*(short*) (d2_CurrentWindow + 0x1c))
#define CONFIRM_IDS (*(int**) (d2_CurrentWindow + 0x18))
#define CONFIRM_KIND (*(int*) ((char*) d2_Controls + id * 0x2ec + 0x18))
#else
#define CONFIRM_ACCEPT 2
#define CONFIRM_COUNT (((IdList*) d2_CurrentWindow)->count)
#define CONFIRM_IDS (((IdList*) d2_CurrentWindow)->ids)
#define CONFIRM_KIND (((D2_CONTROL_TL*) d2_Controls)[id].kind)
#endif

#if defined(REBREW_GOLD)
extern char str_misc_Messagebox[];
extern char str_misc_Messagebox_NONE_PERGA[];
extern char str_misc_Messagebox_VERY_BIG[];
extern char str_misc_Messagebox_BIG[];
extern char str_misc_Messagebox_Autosize[];
#define s_68d704 str_misc_Messagebox
#define s_68d714 str_misc_Messagebox_NONE_PERGA
#define s_68d730 str_misc_Messagebox_VERY_BIG
#define s_68d74c str_misc_Messagebox_BIG
#define s_68d760 str_misc_Messagebox_Autosize
#endif

/* ADDRESS: GOLDDETL 0x005c1410 */
int d2_ConfirmTextIdMessageBox(int arg, unsigned int flags)
{
	int h;
	int wflags;
	int result;
	int start;
	int ctx;
	int i;
	int id;
	int* ids;

	start = gm_GameTicks;
	result = 0;
	if (d2_ConfirmTextMsgBoxLock) {
		return 0;
	}
	wflags = main_LoopFlags & ~0x38;
	if (flags & 2) {
		h = d2_LoadForm(0, 0, s_68d760);
	}
	else if (flags & 0x10) {
		h = d2_LoadForm(0, 0, s_68d74c);
	}
	else if (flags & 0x20) {
		h = d2_LoadForm(0, 0, s_68d730);
	}
	else if (flags & 0x100) {
		h = d2_LoadForm(0, 0, s_68d714);
		d2_SetForm(h, 1);
	}
	else {
		h = d2_LoadForm(0, 0, s_68d704);
	}
	if (flags & 8) {
		wflags = 0x717c6;
	}
	io_AppendText((char*) (arg));
	d2_CenterDialogWindows(h);
	d2_ConfirmTextMsgBoxLock = 1;
	ctx = d2_CreateRadioGroup(0);
	for (i = 0; i < CONFIRM_COUNT; i++) {
		ids = CONFIRM_IDS;
		id = ids[i];
		if (CONFIRM_KIND != d2_CONTROL_WINDOW) {
			d2_AddToRadioGroup(ctx, ids[i]);
		}
	}
	while (main_RunFrameLoop(d2_ConfirmTextIdMessageBox, wflags)) {
		d2_UpdateRadioGroup(ctx);
		if (flags & 0x40) {
			d2_BringFormToFront(h);
		}
		if (d2_DialogButtonAction != CONFIRM_ACCEPT) {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
				result = 0;
			}
		}
		else {
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if ((flags & 4) && (unsigned int) gm_GameTicks > (unsigned int) (start + 500)) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_ConfirmTextMsgBoxLock = 0;
	d2_ClearRadioGroup(ctx);
	d2_DestroyForm(h);
	return result;
}
