/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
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

void d2_InitPlayerBar(int, int);
void d2_RunCityScrollMapDialog(int, Req*, int, void*, int);

/* ADDRESS: GOLDDETL 0x005825b0 */
/* ADDRESS: GOLDDE 0x00594470 */
void d2_SelectPickpocketTarget(int building)
{
	Req req;

	memset(&req, 0, sizeof(req));
	req.d = 0;
	req.size = 0x400;
	req.kind = 7;
	req.c = 0x93810;
	d2_InitPlayerBar(building, 0);
	d2_RunCityScrollMapDialog(1, &req, (int) txt_TextEntries[6637], (void*) d2_RunTaschendiebstahlDialog, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}
