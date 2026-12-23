#include "Develop/Units/d2.v1/d2_gui.h"
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req;

#include "Develop/Units/vfs/txt_text_ids.h"

int d2_CheckOwnerBlocked(int);
void d2_InitPlayerBar(int, int);
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
void d2_RunCityScrollMapDialog(int, Req*, char*, void*, int);
void sv_ClearObjectSelection(void);

/* ADDRESS: GOLDDETL 0x00594170 */
/* ADDRESS: GOLDDE 0x005a61f0 */
void d2_OpenRazziaDialog(int e)
{
	Req req;

	if (d2_CheckOwnerBlocked(e) == 0) {
		memset(&req, 0, sizeof(req));
		req.size = 0x400;
		req.kind = 7;
		req.c = 0x90010;
		if (e != 0) {
			req.id = 0x727;
			d2_InitPlayerBar(e, 0);
			d2_RunCityScrollMapDialog(1, &req, txt_TextEntries[6764], d2_RunStadtwacheDispatchDialog, 0);
			d2_RestoreHudAfterDialog();
			sv_ClearObjectSelection();
		}
	}
}
