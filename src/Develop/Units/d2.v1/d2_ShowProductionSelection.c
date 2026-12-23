/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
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

#include "Develop/Units/vfs/txt_text_ids.h"

int d2_CheckOwnerBlocked(char*);
void d2_InitPlayerBar(char*, int);
void d2_RunCityScrollMapDialog(int, Req*, int, void*, int);

/* ADDRESS: GOLDDETL 0x00593ee0 */
/* ADDRESS: GOLDDE 0x005a5f60 */
void d2_ShowProductionSelection(char* a)
{
	Req req;

	if (d2_CheckOwnerBlocked(a) != 0) {
		return;
	}
	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	req.kind = 2;
	req.c = 0;
	if (a == 0) {
		return;
	}
	d2_InitPlayerBar(a, 0);
	d2_RunCityScrollMapDialog(1, &req, (int) txt_TextEntries[6760], (void*) ConfirmProductionSelection, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}
