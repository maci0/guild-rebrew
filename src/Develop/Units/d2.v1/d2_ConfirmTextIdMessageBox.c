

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
// SIZE 0x2f4

extern volatile int gm_GameTicks;
extern char g_77534d;
extern int main_LoopFlags;
extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char s_68d760[];
extern char s_68d74c[];
extern char s_68d730[];
extern char s_68d714[];
extern char s_68d704[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_CreateRadioGroup(int);
void __cdecl d2_AddToRadioGroup(int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_UpdateRadioGroup(int);
void __cdecl d2_BringFormToFront(int);
void __cdecl d2_ClearRadioGroup(int);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define CONFIRM_ACCEPT 0
#define s_68d760 ((char*) 0x60eaa4)
#define s_68d74c ((char*) 0x60ea90)
#define s_68d730 ((char*) 0x60ea74)
#define s_68d714 ((char*) 0x60ea58)
#define s_68d704 ((char*) 0x60ea48)
#define g_77534d (*(char*) 0x6f2f95)
#define gm_GameTicks (*(volatile int*) 0x6333cc)
#define main_LoopFlags (*(int*) 0x760638)
#define CONFIRM_COUNT (*(short*) (d2_CurrentWindow + 0x1c))
#define CONFIRM_IDS (*(int**) (d2_CurrentWindow + 0x18))
#define CONFIRM_KIND (*(int*) ((char*) g_00f8f080 + id * 0x2ec + 0x18))
#define d2_CreateRadioGroup ((int (__cdecl *)(int)) 0x46c480)
#define d2_UpdateRadioGroup ((void (__cdecl *)(int)) 0x46c6b0)
#else
#define CONFIRM_ACCEPT 2
#define CONFIRM_COUNT (((IdList*)d2_CurrentWindow)->count)
#define CONFIRM_IDS (((IdList*)d2_CurrentWindow)->ids)
#define CONFIRM_KIND (((D2_CONTROL_TL*)d2_Controls)[id].kind)
#endif

/* ADDRESS: GOLDDE 0x005c1410 */
int __cdecl d2_ConfirmTextIdMessageBox(int arg, unsigned int flags)
{
	int h;
	int wflags;
	int result;
	int start;
	int ctx;
	int i;
	int id;

	start = gm_GameTicks;
	result = 0;
	if (g_77534d) {
		return 0;
	}
	wflags = main_LoopFlags & ~0x38;
	if (flags & 2) {
		h = d2_LoadForm(0, 0, s_68d760);
	} else if (flags & 0x10) {
		h = d2_LoadForm(0, 0, s_68d74c);
	} else if (flags & 0x20) {
		h = d2_LoadForm(0, 0, s_68d730);
	} else if (flags & 0x100) {
		h = d2_LoadForm(0, 0, s_68d714);
		d2_SetForm(h, 1);
	} else {
		h = d2_LoadForm(0, 0, s_68d704);
	}
	if (flags & 8) {
		wflags = 0x717c6;
	}
	io_AppendText((char*) (arg));
	d2_CenterDialogWindows(h);
	g_77534d = 1;
	ctx = d2_CreateRadioGroup(0);
	for (i = 0; i < CONFIRM_COUNT; i++) {
		id = CONFIRM_IDS[i];
		if (CONFIRM_KIND != 0x40) {
			d2_AddToRadioGroup(ctx, id);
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
		} else {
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
	g_77534d = 0;
	d2_ClearRadioGroup(ctx);
	d2_DestroyForm(h);
	return result;
}

