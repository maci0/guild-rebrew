#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char g_68c340[];
extern char* d2_CurrentWindow;
extern int d2_CurrentWindowId;
extern int cut_EventLoopFlags;
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_CurrentElementId;

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterForm(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
int __cdecl d2_UpdateProgressBar(int, int, int);
int __cdecl ai_CompareOfficeCandidates(unsigned short*, unsigned short*, unsigned short*, int*);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);


#if defined(REBREW_GOLD)
#define VOTE_WIN_WIDTH() (*(short*) (d2_CurrentWindow + 8))
#else
#define VOTE_WIN_WIDTH() (*(int*) (d2_CurrentWindow + 0xc))
#endif

/* ADDRESS: GOLDTL 0x004dc230 */
/* ADDRESS: GOLDDE 0x004c8d00 */
int __cdecl d2_RunCouncilVoteDialog(ENTITY_SLOT* a1, ENTITY_SLOT* a2, char* a3, int* out)
{
	int aux;
	int h;
	int t;
	int b0;
	int b2;
	int w;
	int res;

	*out = 0;
	h = d2_LoadForm(0, 0, g_68c340);
	d2_CenterForm(h, 1);
	d2_SetForm(h, 0);
	t = io_AppendText((char*) (0x12c6), a2->entity_index.u16, a1->entity_index.u16);
	b0 = d2_GetWindowListItem(h, 0, t);
	d2_GetWindowListItem(h, 0, t + 1);
	b2 = d2_GetWindowListItem(h, 0, t + 2);
	w = d2_AddWindowValueGauge((VOTE_WIN_WIDTH() - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(w, 0x5dc, 1);
	res = ai_CompareOfficeCandidates((unsigned short*) a1, (unsigned short*) a2, (unsigned short*) a3, &aux);
	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop(d2_RunCouncilVoteDialog, cut_EventLoopFlags) != 0) {
		if (d2_UpdateProgressBar(w, 0, 0) == 0) {
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction != -1) {
			res = 0;
			d2_DialogCloseRequested = 1;
			if (d2_CurrentElementId != b0)
				res = (d2_CurrentElementId != b2) + 1;
		}
	}
	d2_DestroyForm(h);
	return res;
}
