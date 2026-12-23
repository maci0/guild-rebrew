#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include "Develop/Units/vfs/txt_text_ids.h"

int amt_FindOfficeSlotByType(int, void*);
char* gm_LookupEntityRecordById(int);
int d2_ShowModalMessageBox(char*, int);
void* he_StartHandlungSearch(int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void* d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(void*);
void d2_DestroyForm(void*);
void d2_SetForm(void*, int);
int d2_GetWindowListItem(void*, int, int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(int, ...);
int gm_AmountToUnits(int, unsigned char);
int gm_ConvertUnitsToAmount(int, unsigned char);
int d2_GetControlValue(int);
void cm_SendLogAction(char*);
void cm_SendTraceEnd(char*);
void cm_RequestMoveCredits(int, int, unsigned char, int);
void cm_SendCopyEntityData(void*);
int main_RunFrameLoop(void*, int);
void d3_EndCameraAndUiMode(void);

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x26];
	unsigned char x36;
	char pad37;
	int ids[8];
	int x58;
	int x5c;
	int x60;
	char pad64[0x94];
} Packet;

typedef struct {
	unsigned char id;
	char pad1[3];
	int x4;
	unsigned char type;
	char pad9[3];
	int xc;
	unsigned char x10;
	char pad11[7];
} Rec18;

/* ADDRESS: GOLDDETL 0x00591b10 */
/* ADDRESS: GOLD 0x005a3ce0 */
/* ADDRESS: GOLDTL 0x005ad000 */
/* ADDRESS: GOLDDE 0x005a3b90 */
void d2_RunKerkermeisterBribeDialog(char* building)
{
	int ctl2;
	Rec18 rec;
	Packet pkt;
	char buf[0x800];
	char* obj;
	void* dlg;
	int ctl1;
	int id;
	int objid;

	if (amt_FindOfficeSlotByType(0x11, &rec) == 0) {
		return;
	}
	obj = gm_LookupEntityRecordById(rec.x4);
	if (obj == 0) {
		d2_ShowModalMessageBox(txt_TextEntries[6581], 0);
		d3_EndCameraAndUiMode();
		return;
	}
	if (he_StartHandlungSearch(2, 0, 0x39, 2, gm_LocalPlayerSlot) != 0) {
		io_FormatTextBuffer(buf, 0x19b6, *(unsigned short*) obj);
		d2_ShowModalMessageBox(buf, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	dlg = d2_LoadForm(0, 0, "locations\\kerker\\kerker_bestechen");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText(0x19b1, gm_ActiveTownIndex, gm_ActiveTownIndex, *(unsigned short*) obj);
	ctl1 = d2_GetWindowListItem(dlg, 1, id);
	ctl2 = d2_GetWindowListItem(dlg, 1, id + 1);
	id = gm_SumSlotTreasury(gm_LocalPlayerSlot);
	d2_SetElementValue(ctl1, 0x96, gm_AmountToUnits(id, gm_ActiveTownIndex), 0xfa);
	d2_SetOverlayAnimation(0, 0);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == ctl2) {
			objid = *(int*) (obj + 4);
			pkt.type = 0x39;
			pkt.x8 = objid;
			pkt.xc = -1;
			pkt.x36 = 9;
			pkt.x58 = ((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87];
			pkt.x5c = objid;
			pkt.x60 = gm_ConvertUnitsToAmount(d2_GetControlValue(ctl1), gm_ActiveTownIndex);
			cm_SendLogAction("kerkermeister_bestechen");
			cm_RequestMoveCredits(
				*(int*) (obj + 4),
				((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87],
				gm_ActiveTownIndex,
				pkt.x60
			);
			cm_SendCopyEntityData(&pkt);
			cm_SendTraceEnd("kerkermeister_bestechen");
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunKerkermeisterBribeDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
