/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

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

int d2_CheckOwnerBlocked(unsigned char*);
void d2_InitPlayerBar(unsigned char*, int);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowThievesGuildSpyDialog(void);
void d2_RunCityScrollMapDialog(int, Req*, char*, void*, int);

/* ADDRESS: GOLDDETL 0x00592460 */
/* ADDRESS: GOLDDE 0x005a44e0 */
void d2_StartThievesGuildSpyPicker(unsigned char* building)
{
	Req req;
	char text[0x400];

	if (d2_CheckOwnerBlocked(building) == 0) {
		memset(&req, 0, sizeof(req));
		req.size = 0x400;
		if (building != 0) {
			d2_InitPlayerBar(building, 0);
			req.id = 0x727;
			req.kind = 7;
			if (*(char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building].category == 0x13) {
				req.c = 0x90010;
				req.d = 0;
			}
			else {
				req.c = 0xa7fd43b4;
				req.d = 1;
			}
			io_FormatTextBuffer(text, 0x19f6);
			d2_RunCityScrollMapDialog(1, &req, text, d2_ShowThievesGuildSpyDialog, 0);
			d2_RestoreHudAfterDialog();
			sv_ClearObjectSelection();
		}
	}
}
