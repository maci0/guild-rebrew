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

/* ADDRESS: GOLDDETL 0x005828d0 */
/* ADDRESS: GOLDDE 0x00594790 */
void d2_SelectSchutzgeldTarget(char* building)
{
	Req req;

	if (d2_CheckOwnerBlocked(building) != 0 || building == 0) {
		return;
	}
	memset(&req, 0, sizeof(req));
	req.a = 1;
	req.size = -1;
	req.kind = 6;
	req.c = 0xa07c43a0;
	req.d = 1;
	d2_InitPlayerBar(building, 0);
	d2_RunCityScrollMapDialog(1, &req, (int) txt_TextEntries[6794], (void*) d2_RunRaeuberlagerTargetDialog, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}
