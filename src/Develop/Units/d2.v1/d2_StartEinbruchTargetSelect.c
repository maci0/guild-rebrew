/* clang-format off */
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

int d2_CheckOwnerBlocked(char*);
void d2_InitPlayerBar(char*, int);
void io_FormatTextBuffer(char*, int, ...);
void d2_RunCityScrollMapDialog(int, Req*, char*, void*, int);
void d2_RestoreHudAfterDialog(void);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x005920b0 */
/* ADDRESS: GOLDDE 0x005a4130 */
void d2_StartEinbruchTargetSelect(char* building)
{
	Req req;
	char text[0x80];

	if (d2_CheckOwnerBlocked(building) != 0) {
		return;
	}
	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	if (building == 0) {
		return;
	}
	d2_InitPlayerBar(building, 0);
	io_FormatTextBuffer(text, 0x19e2);
	req.id = 0x727;
	req.kind = 7;
	req.c = 0xa07443b4;
	req.d = 1;
	d2_RunCityScrollMapDialog(1, &req, text, (void*) d2_ConfirmEinbruch, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}
