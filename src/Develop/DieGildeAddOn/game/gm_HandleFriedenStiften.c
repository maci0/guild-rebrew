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

extern __int64 gm_TargetPersonTypeMask;
extern char str_empty[];
extern char s_6acdac[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

unsigned short gm_RandomMod(int);
unsigned char* gm_LookupEntityRecordById(int);
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
unsigned char* d2_OpenTargetPicker(Req*, char*, int, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_CheckActionBlocker(unsigned char*, int);
void d2_ShowModalMessageBox(char*, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005b9f00 */
int gm_HandleFriedenStiften(unsigned char* e, unsigned char* ctx)
{
	int result;
	int dlg;
	int cancel;
	int ok;
	Req req;
	char text[0x200];
	unsigned char* o1;
	unsigned char* o2;
	int a;
	int b;
	int id;

	if (e[2] != 6) {
		a = gm_RandomMod(0x28) + 0xf;
		b = gm_RandomMod(0x28) + 0xf;
		if (*(int*) (e + 0x194) < 3) {
			return 0x20;
		}
		o1 = gm_LookupEntityRecordById(*(int*) (ctx + 0x214));
		if (o1 == 0) {
			return 0x60;
		}
		o2 = gm_LookupEntityRecordById(*(int*) (ctx + 0x218));
		if (o2 == 0) {
			return 0x60;
		}
		cm_RequestCopyEntityData(*(int*) (o1 + 4), *(int*) (o2 + 4), a, 1);
		cm_RequestCopyEntityData(*(int*) (o2 + 4), *(int*) (o1 + 4), b, 1);
		cm_RequestModifyHealth(*(int*) (e + 4), -3);
		if (o1[2] == 6 || o1[2] == 7) {
			io_FormatTextBuffer(text, 0x1de8, *(unsigned short*) o2, *(unsigned short*) e);
			he_PostEntityMessage(*(int*) (o1 + 4), *(int*) (o1 + 4), text, 0, 0x5ec, str_empty);
		}
		if (o2[2] == 6 || o2[2] == 7) {
			io_FormatTextBuffer(text, 0x1de8, *(unsigned short*) o1, *(unsigned short*) e);
			he_PostEntityMessage(*(int*) (o2 + 4), *(int*) (o2 + 4), text, 0, 0x5ec, str_empty);
		}
		return 0x10;
	}
	result = 0;
	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	req.kind = 6;
	req.cd = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(text, 0x1de4);
	o1 = d2_OpenTargetPicker(&req, text, 0, 0);
	if (o1 == 0) {
		return 0;
	}
	io_FormatTextBuffer(text, 0x1de5, *(unsigned short*) o1);
	o2 = d2_OpenTargetPicker(&req, text, 0, 0);
	if (o2 == 0) {
		return 0;
	}
	dlg = d2_LoadForm(0, 0, s_6acdac);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText((char*) (0x1de6), 3, *(unsigned short*) o1, *(unsigned short*) o2);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_DialogButtonAction = -1;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (d2_CheckActionBlocker(e, 3)) {
					a = gm_RandomMod(0x28) + 0xf;
					b = gm_RandomMod(0x28) + 0xf;
					cm_RequestCopyEntityData(*(int*) (o1 + 4), *(int*) (o2 + 4), a, 1);
					cm_RequestCopyEntityData(*(int*) (o2 + 4), *(int*) (o1 + 4), b, 1);
					cm_RequestModifyHealth(*(int*) (e + 4), -3);
					io_FormatTextBuffer(text, 0x1de7, *(unsigned short*) o1, *(unsigned short*) o2);
					d2_ShowModalMessageBox(text, 0);
					if (o1[2] == 6 || o1[2] == 7) {
						io_FormatTextBuffer(text, 0x1de8, *(unsigned short*) o2, *(unsigned short*) e);
						he_PostEntityMessage(*(int*) (o1 + 4), *(int*) (o1 + 4), text, 0, 0x5ec, 0);
					}
					if (o2[2] == 6 || o2[2] == 7) {
						io_FormatTextBuffer(text, 0x1de8, *(unsigned short*) o1, *(unsigned short*) e);
						he_PostEntityMessage(*(int*) (o2 + 4), *(int*) (o2 + 4), text, 0, 0x5ec, 0);
					}
					d2_DialogCloseRequested = 1;
					result = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) gm_HandleFriedenStiften, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
