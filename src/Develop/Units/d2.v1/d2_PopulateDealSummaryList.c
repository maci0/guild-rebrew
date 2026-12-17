/* clang-format off */
#include <string.h>
/* clang-format on */
#pragma intrinsic(memset)

typedef struct {
	int w;
	char* p;
} D2_DEAL_SUMMARY_BTN;
/* SIZE 0x8 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

extern D2_DEAL_SUMMARY_BTN d2_DealSummaryButtons[256];

void d2_SetForm(int, int);
int gm_BuildDealSummary(int, char*);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

void d2_PopulateDealSummaryList(int win, int sub, int idx, int unused)
{
	char buf[0x220];
	int k;
	char* r;

	d2_SetForm(win, sub);
	memset(d2_DealSummaryButtons, 0, sizeof(d2_DealSummaryButtons));
	gm_BuildDealSummary(idx, buf);
	io_AppendText((char*) (0x1efa), ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].value_194);
	k = 0;
	while (*(int*) (buf + 0x35 + k * 0x1e) != 0 && k < 256) {
		r = buf + 0x35 + k * 0x1e;
		d2_DealSummaryButtons[k].w =
			d2_GetWindowListItem(win, sub, io_AppendText((char*) (0x1efb), 2, *(int*) (r + 8), *(int*) (r + 0xc)));
		d2_DealSummaryButtons[k].p = *(char**) (r + 4);
		d2_SetElementValue(d2_DealSummaryButtons[k].w, *(int*) (d2_DealSummaryButtons[k].p + 8));
		k++;
	}
}
