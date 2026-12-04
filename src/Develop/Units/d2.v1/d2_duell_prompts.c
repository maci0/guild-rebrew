#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char g_68ce48[];
extern unsigned short* cut_ActivePlayerEntity;
extern char str_empty[];
extern int d2_CurrentWindowId;
extern char* d2_CurrentWindow;
extern int g_68bfbc;
extern int cut_EventLoopFlags;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_DialogButtonAction;

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterForm(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
int __cdecl d2_UpdateProgressBar(int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);
extern int g_772f2c;
extern int d2_CurrentElementId;

char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterForm(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
int __cdecl d2_UpdateProgressBar(int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_UpdateFloatingStatTexts(void);
void __cdecl d2_DestroyForm(int);

void __cdecl d2_PromptDuellAcceptDialog(void);
void __cdecl d2_PromptDuellChoiceDialog(void);

#if defined(REBREW_GOLD)
#define DUELL_WIN_WIDTH() (*(short*) (d2_CurrentWindow + 8))
#define DUELL_ACCEPT_ACTION 0
#else
#define DUELL_WIN_WIDTH() (*(int*) (d2_CurrentWindow + 0xc))
#define DUELL_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x004e15c0 */
/* ADDRESS: GOLDDE 0x004cdfe0 */
void __cdecl d2_PromptDuellAcceptDialog(char* state)
{
	int h;
	int w;

	h = d2_LoadForm(0, 0, g_68ce48);
	d2_CenterForm(h, 3);
	d2_SetForm(h, 0);
	io_AppendText((char*) (0x10de), *cut_ActivePlayerEntity);
	state[0x94] = 0;
	state[0x14] = (*str_empty);
	w = d2_AddWindowValueGauge((DUELL_WIN_WIDTH() - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(w, g_68bfbc * 75, 1);
	while (main_RunFrameLoop(d2_PromptDuellAcceptDialog, cut_EventLoopFlags) != 0) {
		if (d2_UpdateProgressBar(w, 0, 0) == 0)
			d2_DialogCloseRequested = 1;
		if (d2_DialogButtonAction == DUELL_ACCEPT_ACTION) {
			state[0x94] = 1;
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction == 1) {
			state[0x94] = 0;
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}

/* ADDRESS: GOLDTL 0x004e16e0 */
/* ADDRESS: GOLDDE 0x004ce100 */
void __cdecl d2_PromptDuellChoiceDialog(char* state, int* event)
{
	int b2;
	char* x;
	char* y;
	ENTITY_SLOT* who;
	int h;
	int t;
	int b0;
	int b1;
	int w;

	x = gm_LookupEntityRecordById(event[13]);
	y = gm_LookupEntityRecordById(event[14]);
	if (((ENTITY_SLOT*) x)->entity_id.s32 == ((int*)cut_ActivePlayerEntity)[1])
		who = y;
	else
		who = x;
	h = d2_LoadForm(0, 0, g_68ce48);
	d2_CenterForm(h, 3);
	d2_SetForm(h, 0);
	t = io_AppendText((char*) (0x10e6), g_772f2c, *(unsigned short*) ((int*)cut_ActivePlayerEntity), who->entity_index.u16);
	b0 = d2_GetWindowListItem(h, 0, t);
	b1 = d2_GetWindowListItem(h, 0, t + 1);
	b2 = d2_GetWindowListItem(h, 0, t + 2);
	state[0x94] = 4;
	state[0x14] = (*str_empty);
	w = d2_AddWindowValueGauge((DUELL_WIN_WIDTH() - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(w, g_68bfbc * 75, 1);
	while (main_RunFrameLoop(d2_PromptDuellChoiceDialog, cut_EventLoopFlags) != 0) {
		d2_UpdateFloatingStatTexts();
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b0)
				state[0x94] = 2;
			else if (d2_CurrentElementId == b1)
				state[0x94] = 3;
			else if (d2_CurrentElementId == b2)
				state[0x94] = 4;
			d2_DialogCloseRequested = 1;
		}
		if (d2_UpdateProgressBar(w, 0, 0) == 0)
			d2_DialogCloseRequested = 1;
	}
	d2_DestroyForm(h);
}

/* ADDRESS: GOLDTL 0x004e1900 */
/* ADDRESS: GOLDDE 0x004ce320 */
void __cdecl d2_RunDuellPromptDialog(void)
{
	if (g_772f2c == 0) {
		d2_PromptDuellAcceptDialog();
	} else {
		d2_PromptDuellChoiceDialog();
	}
}
