/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include <string.h>
/* clang-format on */

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int pad14[15];
} Req;

/* SIZE 0x18 */
typedef struct {
	int f0;
	char pad4[0x14];
} Info;

extern __int64 gm_TargetPersonTypeMask;
extern unsigned short gm_GameTimeHour;
extern char* g_14acb58;
extern int g_14ac6a0;
extern char s_6acd74[];
extern char s_6ace58[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

unsigned char* gm_LookupEntityRecordById(int);
int amt_FindOfficeSlotByType(int, Info*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/aemter.h"
/* clang-format on */
void gm_ModifyHealth(int, int);
int cm_RequestChangeBits(int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void d2_ShowModalMessageBox(char*, int);
unsigned char* d2_OpenTargetPicker(Req*, char*, int, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_CheckActionBlocker(unsigned char*, int);
void cm_StepCommandQueue(void);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005bc570 */
int gm_HandleVerhoer(unsigned char* e, unsigned char* action)
{
	int result;
	int cancel;
	int ok;
	Info info;
	Req req;
	char text[0x200];
	unsigned char* o;
	int dlg;
	int id;
	int h;

	if (e[2] != 6) {
		if (*(int*) (e + 0x1cc) & 0x40000) {
			return 0x20;
		}
		if (*(int*) (e + 0x194) < 8) {
			return 0x20;
		}
		o = gm_LookupEntityRecordById(*(int*) (action + 0x214));
		if (o == 0) {
			return 0x60;
		}
		if (o[0x166] == 0) {
			return 0x60;
		}
		if (!amt_FindOfficeSlotByType(o[0x166], &info)) {
			return 0x40;
		}
		amt_SendOfficeCommand(info.f0, 0, 0, gm_GameTimeHour > 0xd ? 0xff : 3, 0xff);
		gm_ModifyHealth(*(int*) (e + 4), -8);
		cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x40000, 0);
		if (o[2] == 6 || o[2] == 7) {
			io_FormatTextBuffer(text, 0x1e10, *(unsigned short*) e, o[9] == 0 ? 0x253 : o[0x166] + 0x27b);
			he_PostEntityMessage(*(int*) (o + 4), -1, text, 0, 0x5fb, s_6ace58);
		}
		return 0x10;
	}
	result = 2;
	memset(&req, 0, sizeof(req));
	if (*(int*) (e + 0x1cc) & 0x40000) {
		d2_ShowModalMessageBox(((char*) g_14ac6a0), 0);
		return 0x81;
	}
	req.size = 0xc00;
	req.kind = 6;
	req.cd = gm_TargetPersonTypeMask;
	o = d2_OpenTargetPicker(&req, g_14acb58, 0, 0);
	if (o == 0) {
		return 2;
	}
	if (!amt_FindOfficeSlotByType(o[0x166], &info)) {
		return 0x40;
	}
	dlg = d2_LoadForm(0, 0, s_6acd74);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText((char*) (0x1e0f), *(unsigned short*) o);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_DialogButtonAction = -1;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok && d2_CheckActionBlocker(e, 8)) {
				amt_SendOfficeCommand(info.f0, 0, 0, gm_GameTimeHour > 0xd ? 0xff : 3, 0xff);
				gm_ModifyHealth(*(int*) (e + 4), -8);
				h = cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x40000, 0);
				while (h != -1 && cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
				result = 0x91;
				if (o[2] == 6 || o[2] == 7) {
					io_FormatTextBuffer(text, 0x1e10, *(unsigned short*) e, o[9] == 0 ? 0x253 : o[0x166] + 0x27b);
					he_PostEntityMessage(*(int*) (o + 4), -1, text, 0, 0x5fb, 0);
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) gm_HandleVerhoer, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
