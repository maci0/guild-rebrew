/* clang-format off */
#include "Develop/client_types.h"


#include <string.h>
/* clang-format on */

/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	char pad60[0x98];
} Packet;
/* SIZE 0xf8 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern int io_RightButtonReleased;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char str_privillegien_werbung2[22];

int gm_CalcWerbungSteps(int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int cm_SendCopyEntityData(Packet*);
void cm_StepCommandQueue(void);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
void io_ClearInputButtonFlags(int);

#if defined(REBREW_GOLD)
#define WERBUNG_ACCEPT 0
#define WERBUNG_FORM str_privillegien_werbung2
int gm_ComputeWerbungSteps(int, int);
void io_ClearInputAxes(int);
#define gm_CalcWerbungSteps gm_ComputeWerbungSteps
#define io_ClearInputButtonFlags io_ClearInputAxes
#else
#define WERBUNG_ACCEPT 2
#define WERBUNG_FORM "privillegien\\werbung2"
#endif

/* ADDRESS: GOLDDETL 0x005b4590 */
/* ADDRESS: GOLDDE 0x005c6910 */
int d2_RunWerbungDialog(unsigned short* target)
{
	Packet pkt;
	int cost;
	int dlg;
	int r;
	int h;

	cost = gm_CalcWerbungSteps(
		*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
		*(int*) (target + 2)
	);
	dlg = d2_LoadForm(0, 0, WERBUNG_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1ce5), *target, cost);
	d2_DialogButtonAction = -1;
	r = 0;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == WERBUNG_ACCEPT) {
				memset(&pkt, 0, sizeof(pkt));
				pkt.type = 0x41;
				pkt.x8 = *&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				pkt.xc = pkt.x8;
				pkt.name = (*&gm_GameTime);
				pkt.x36 = 2;
				pkt.x5c = *(int*) (target + 2);
				pkt.x58 = pkt.x8;
				h = cm_SendCopyEntityData(&pkt);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				r = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunWerbungDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	d2_DialogButtonAction = -1;
	io_ClearInputButtonFlags(0x11);
	return r;
}
