/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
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

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

void io_FormatTextBuffer(char*, int, ...);
int d2_OpenTargetPicker(Req*, char*, int, void*);

/* ADDRESS: GOLDDETL 0x005a2ab0 */
/* ADDRESS: GOLDDE 0x005b4bf0 */
void d2_OpenPaymentTargetPicker(void)
{
	Req req;
	char text[0x100];

	memset(&req, 0, sizeof(req));
	req.size = 0x40400;
	req.kind = 6;
	req.d = ((int*) &gm_TargetPersonTypeMask)[1];
	req.c = 0;
	io_FormatTextBuffer(text, 0x174f);
	d2_OpenTargetPicker(&req, text, 0, (void*) d2_RunPaymentTargetDialog);
	d3_EndCameraAndUiMode();
}
