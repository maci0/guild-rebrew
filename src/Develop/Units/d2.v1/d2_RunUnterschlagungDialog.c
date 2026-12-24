#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
typedef unsigned char u8;
typedef unsigned short u16;

static const float flt_0_005 = 0.005f;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"

void* d2_LoadForm(int a, int b, char* name);
void d2_SetOverlayAnimation(int a, int b);
void d2_CenterDialogWindows(int dlg);
void d2_SetForm(int dlg, int a);
int io_AppendText(char*, ...);
void amt_ProcessPrivilegeIncome(u16 id, int a, void* out);
int gm_RandomMod(int a);
int __ftol(void);
int cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, int slot_kind, int amount);
int cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
void cm_StepCommandQueue(void);
void io_FormatTextBuffer(char* out, int id, ...);
int d2_ShowModalMessageBox(char* text, int a);
int main_RunFrameLoop(void* handler_fn, int flags);
int d2_CheckActionBlocker(int a, int b);

#if defined(REBREW_GOLD)
#define UNTERSCHLAGUNG_ACCEPT 0
#else
#define UNTERSCHLAGUNG_ACCEPT 2
#endif
#define UNTERSCHLAGUNG_FORM "privillegien\\unterschlagung"

typedef struct {
	char kind;
	char pad[3];
	int total;
	int unk[2];
} INCOME;
typedef struct {
	u16 id;
	u8 kind;
	u8 pad;
	int key;
} ENT;
/* ADDRESS: GOLDTL 0x005d6c50 */
/* ADDRESS: GOLD 0x005ca9b0 */
/* ADDRESS: GOLDDETL 0x005b84b0 */
/* ADDRESS: GOLDDE 0x005ca860 */
int d2_RunUnterschlagungDialog(char* entity, int* request)
{
	char text[0x100];
	ENT* q;
	int v;
	ENT* p;
	INCOME out = {0};
	int amount;
	int dlg;
	ENT* en = (ENT*) entity;
	int result = 0;

	if (*request == 3) {
		p = (ENT*) en;
	}
	else if (*request == 4) {
		q = *(ENT**) ((char*) request + 0x21c);
		if (q == 0) {
			return 0x60;
		}
		p = q;
	}
	else {
		return 0x60;
	}
	amt_ProcessPrivilegeIncome(p->id, 0, &out);
	amount = (double) ((gm_RandomMod(0xb0) & 0xffff) + 0x19) * flt_0_005 * out.total;
	if (en->kind != 6) {
		if (*(int*) ((char*) en + 0x194) < 4) {
			return 0x20;
		}
		cm_RequestTransferCurrencyNoKill(*(int*) ((char*) en + 4), -1, 0, amount);
		cm_RequestModifyHealth(*(int*) ((char*) en + 4), -4);
		cm_RequestChangeBits(p->key, 0x1c8, 4, 0x400000, 0);
	}
	else {
		dlg = (int) d2_LoadForm(0, 0, UNTERSCHLAGUNG_FORM);
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows(dlg);
		d2_SetForm(dlg, 1);
		io_AppendText((char*) 0x1dc2, en->id);
		d2_DialogButtonAction = -1;
		do {
			if (d2_DialogButtonAction != -1) {
				if (d2_DialogButtonAction == UNTERSCHLAGUNG_ACCEPT) {
					if (d2_CheckActionBlocker((int) en, 4) != 0) {
						cm_RequestTransferCurrencyNoKill(*(int*) ((char*) en + 4), -1, 0, amount);
						cm_RequestModifyHealth(*(int*) ((char*) en + 4), -4);
						v = cm_RequestChangeBits(p->key, 0x1c8, 4, 0x400000, 0);
						while (cm_GetCommandStatus(v) == 0) {
							cm_StepCommandQueue();
						}
						io_FormatTextBuffer(text, 0x1dc3, amount);
						d2_ShowModalMessageBox(text, 0);
						result = 0x90;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_DialogButtonAction == 1) {
					d2_DialogCloseRequested = 1;
				}
			}
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_RunUnterschlagungDialog, 0x657c7) != 0);
		d2_DestroyForm(dlg);
	}
	return result;
}
