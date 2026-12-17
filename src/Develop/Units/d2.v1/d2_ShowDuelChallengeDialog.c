#if defined(REBREW_GOLD)
#include <string.h>

typedef struct {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	int p28;
	int p2c;
	int p30;
	unsigned short p34;
	char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	unsigned short w60;
	unsigned short w62;
	char pad64[0x94];
} Msg;

extern int d2_DialogButtonAction;
extern int d2_DialogCloseRequested;
extern int g_14673a0;
extern unsigned short g_6f25b8;
extern int g_770ae0;
extern int g_770ae4;
extern int g_770ae8;
extern unsigned short g_770aec;
extern unsigned char g_770b80[];
#define DUEL_ENTITY_RECORD(idx) (g_770b80 + (idx) * 0x21c)

void io_FormatTextBuffer(char* output, int format_selector, ...);
void d2_ShowModalMessageBox(char* output, int unused);
int d2_LoadForm(short x, short y, char* name);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
void d2_CenterTopLevelWindows(int k);
int d2_SetForm(int k, int i);
int io_AppendText(char* format_selector, ...);
void d2_DrawLawCandidateStatus(int* o);
int d2_CheckActionBlocker(void* obj, int value);
unsigned short gm_RandomMod(unsigned short n);
int cm_SendCopyEntityData(char* packet);
int cm_GetCommandStatus(int i);
void cm_StepCommandQueue(void);
void cm_RequestModifyHealth(int entityId, int delta);
int main_RunFrameLoop(void* handler_fn, unsigned int flags);
void d2_FreeWindowSlot(int index);
/* ADDRESS: GOLD 0x005c9ae0 */
int d2_ShowDuelChallengeDialog(unsigned char* e)
{
	int dlg;
	char text[0x100];
	int result;
	int kind;
	unsigned short a;
	unsigned short b;
	int h;

	result = 0;
	if (*(int*) (e + 0x1c8) & 0x400) {
		io_FormatTextBuffer(text, 0x1d7f, *(unsigned short*) e);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	kind = (e[9] != 0) + 0x1d68;
	dlg = d2_LoadForm(0, 0, "misc\\perga_rolle");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterTopLevelWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1d67), *(unsigned short*) e, 2, *(unsigned short*) e, kind, *(unsigned short*) e);
	{
		int arr[6];

		memset(arr, 0xff, sizeof(arr));
		arr[0] = dlg;
		arr[1] = 2;
		arr[2] = 3;
		arr[3] = 4;
		arr[4] = 4;
		arr[5] = 4;
		d2_DrawLawCandidateStatus(arr);
	}
	d2_DialogButtonAction = -1;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == 0) {
				if (d2_CheckActionBlocker(DUEL_ENTITY_RECORD(g_6f25b8), 2)) {
					Msg m;

					a = gm_RandomMod(9) + 0x1d76;
					b = gm_RandomMod(9) + 0x1d6d;
					memset(&m, 0, sizeof(m));
					m.f8 = *(int*) (DUEL_ENTITY_RECORD(g_6f25b8) + 4);
					m.p28 = g_770ae0;
					m.p2c = g_770ae4;
					m.p30 = g_770ae8;
					m.p34 = g_770aec;
					m.b4 = 0x47;
					m.b36 = 2;
					m.w60 = b;
					m.w62 = a;
					m.f5c = *(int*) (e + 4);
					m.fc = *(int*) (DUEL_ENTITY_RECORD(g_6f25b8) + 4);
					m.f58 = *(int*) (DUEL_ENTITY_RECORD(g_6f25b8) + 4);
					h = cm_SendCopyEntityData((char*) &m);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					cm_RequestModifyHealth(*(int*) (DUEL_ENTITY_RECORD(g_6f25b8) + 4), -2);
					io_FormatTextBuffer(text, 0x1d6a, b, *(unsigned short*) e, a);
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 3;
					result = 1;
				}
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 2;
			}
		}
		if (g_14673a0 != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowDuelChallengeDialog, 0x657c7) != 0);
	d2_FreeWindowSlot(dlg);
	return result;
}
#else
#include <string.h>

/* SIZE 0xf8 */
#include "Develop/client_types.h"
struct msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	unsigned short w60;
	unsigned short w62;
	char pad64[0x94];
};

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

extern pos14_7f4c00 gm_GameTime;

#include "Develop/DieGildeAddOn/game/game_player.h"
extern char s_6ac494[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"

void io_FormatTextBuffer(char*, int, ...);
void d2_ShowModalMessageBox(char*, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_CheckActionBlocker(ENTITY_RECORD*, int);
unsigned short gm_RandomMod(int);
int cm_SendCopyEntityData(struct msg*);
void cm_StepCommandQueue(void);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define DUEL_ACCEPT 0
#define s_6ac494 ((char*) 0x62cd48)
#define d2_ShowModalMessageBox ((void (*)(char*, int)) 0x521180)
#define d2_DrawLawCandidateStatus ((void (*)(int*)) 0x5bd3a0)
#else
#define DUEL_ACCEPT 2
#endif

/* ADDRESS: GOLDDETL 0x005b75d0 */
int d2_ShowDuelChallengeDialog(unsigned char* e)
{
	int dlg;
	char text[0x100];
	int result;
	int kind;
	unsigned short a;
	unsigned short b;
	int h;

	result = 0;
	if (*(int*) (e + 0x1c8) & 0x400) {
		io_FormatTextBuffer(text, 0x1d7f, *(unsigned short*) e);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	kind = (e[9] != 0) + 0x1d68;
	dlg = d2_LoadForm(0, 0, s_6ac494);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1d67), *(unsigned short*) e, 2, *(unsigned short*) e, kind, *(unsigned short*) e);
	{
		int arr[6];

		memset(arr, 0xff, sizeof(arr));
		arr[0] = dlg;
		arr[1] = 2;
		arr[2] = 3;
		arr[3] = 4;
		arr[4] = 4;
		arr[5] = 4;
		d2_DrawLawCandidateStatus(arr);
	}
	d2_DialogButtonAction = -1;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == DUEL_ACCEPT) {
				if (d2_CheckActionBlocker(
						((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
						2
					)) {
					struct msg m;

					a = gm_RandomMod(9) + 0x1d76;
					b = gm_RandomMod(9) + 0x1d6d;
					memset(&m, 0, sizeof(m));
					m.f8 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					m.pos = gm_GameTime;
					m.b4 = 0x47;
					m.b36 = 2;
					m.w60 = b;
					m.w62 = a;
					m.f5c = *(int*) (e + 4);
					m.fc = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					m.f58 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					h = cm_SendCopyEntityData(&m);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					cm_RequestModifyHealth(
						((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						-2
					);
					io_FormatTextBuffer(text, 0x1d6a, b, *(unsigned short*) e, a);
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 3;
					result = 1;
				}
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 2;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowDuelChallengeDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
#endif
