#include "Develop/Units/d2.v1/d2_gui.h"

void d2_AddElementToWindow(int, int, int, int);
void d2_ClearWindowChildren(int, int);
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLD 0x004d8c70 */
/* ADDRESS: GOLDDE 0x004d8c70 */
void d2_AddPageCounterElement(int unused, void* ctx)
{
	(void) unused;
	((void (*)(int, unsigned short, int, int)) d2_AddElementToWindow)(
		0x8c,
		(unsigned short) (0x44 - *(short*) ((char*) ctx + 0x2c) * 10),
		0x4df,
		d2_CurrentWindowId
	);
	(*(int*) ((char*) ctx + 0x2c))++;
}

/* ADDRESS: GOLD 0x004d8cb0 */
/* Twin of GOLDTL 0x4da510 without its (short) truncation of the x argument. */

/* ADDRESS: GOLDDE 0x004d8cb0 */
void d2_UpdateVoteTallyMarkers(int unused, int resetMarkers, int voteRowIndex)
{
	char buf[0x40];
	int h;

	(void) unused;

	if (resetMarkers != 0) {
		d2_ClearWindowChildren(d2_CurrentWindowId, 1);
		io_FormatTextBuffer(buf, 0x12d3);
		h = d2_ShowTxt(0, 0x20, buf, d2_CurrentWindowId);
		d2_SetElementFont(h, 0x54);
		io_FormatTextBuffer(buf, 0x12d4);
		h = d2_ShowTxt(0, 0x3e, buf, d2_CurrentWindowId);
		d2_SetElementFont(h, 0x54);
		io_FormatTextBuffer(buf, 0x12d5);
		h = d2_ShowTxt(0, 0x2f, buf, d2_CurrentWindowId);
		d2_SetElementFont(h, 0x54);
		d2_VoteRow0Count = 0;
		d2_VoteRow1Count = 0;
		d2_VoteRow2Count = 0;
		return;
	}
	if (voteRowIndex == 0) {
		d2_AddElementToWindow((d2_VoteRow0Count * 5 + 40) * 2, 0x20, 0x4df, d2_CurrentWindowId);
		d2_VoteRow0Count++;
		return;
	}
	if (voteRowIndex == 1) {
		d2_AddElementToWindow((d2_VoteRow1Count * 5 + 40) * 2, 0x3e, 0x4df, d2_CurrentWindowId);
		d2_VoteRow1Count++;
		return;
	}
	if (voteRowIndex == 2) {
		d2_AddElementToWindow((d2_VoteRow2Count * 5 + 40) * 2, 0x2f, 0x4df, d2_CurrentWindowId);
		d2_VoteRow2Count++;
	}
}
