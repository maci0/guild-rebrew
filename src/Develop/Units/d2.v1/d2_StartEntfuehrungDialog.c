#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req;
/* SIZE 0x50 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_ids.h"

int d2_CheckOwnerBlocked(char*);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
char* gm_LookupEntityRecordById(int);
int cm_SendSetHE(int, char*);
void io_FormatTextBuffer(char*, int, ...);
void d2_InitPlayerBar(char*, int);
int d2_OpenTargetPicker(Req*, char*, int, void*);
void d2_ShowModalMessageBox(int, int);
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDETL 0x00593360 */
/* ADDRESS: GOLDDE 0x005a53e0 */
void d2_StartEntfuehrungDialog(char* building)
{
	Req req;
	char text[0x40];
	char* p;
	char* q;

	if (d2_CheckOwnerBlocked(building) != 0) {
		return;
	}
	for (p = he_StartHandlungSearch(1, 0, 0x3c); p != 0; p = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) p)->f_b4.s32 == *(int*) (building + 1)) {
			d2_ShowModalMessageBox((int) txt_TextEntries[6587], 0);
			return;
		}
	}
	for (p = he_StartHandlungSearch(1, 0, 0x3d); p != 0; p = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) p)->f_b0 == *(int*) (building + 1)) {
			q = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) p)->f_ac.s32);
			if (q != 0 && (unsigned char) q[0x1b1] > 0) {
				d2_ShowModalMessageBox((int) txt_TextEntries[6587], 0);
				return;
			}
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(-1, p);
		}
	}
	memset(&req, 0, sizeof(req));
	memset(&req.pad[2], -1, 0x20);
	req.a = 0;
	req.size = 0x400;
	req.kind = 6;
	req.c = (*(int*) &gm_TargetPersonTypeMask);
	req.d = ((int*) &gm_TargetPersonTypeMask)[1];
	io_FormatTextBuffer(text, 0x19b8);
	d2_InitPlayerBar(building, 0);
	d2_OpenTargetPicker(&req, text, 0, (void*) d2_RunEntfuehrungDialog);
	d2_RestoreHudAfterDialog();
	d3_EndCameraAndUiMode();
}
