/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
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

void d2_InitPlayerBar(int, int);
void d2_RunCityScrollMapDialog(int, Req*, int, void*, int);
void sv_ClearObjectSelection(void);

/* ADDRESS: GOLDDETL 0x00592ab0 */
/* ADDRESS: GOLDDE 0x005a4b30 */
void d2_OpenAngriffDialog(int a)
{
	Req req;

	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	req.kind = 7;
	req.c = 0x90010;
	d2_InitPlayerBar(a, 0);
	d2_RunCityScrollMapDialog(1, &req, (int) txt_TextEntries[6637], (void*) d2_OpenTaschendiebstahlDialog, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}
