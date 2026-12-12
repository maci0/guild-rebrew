#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/Units/d3/d3_object.h"
extern int d2_DialogCloseRequested;
#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_RadioGroupItems[1];
extern int d2_WindowMetricsView[1];
#ifdef REBREW_GOLD
#endif

int gm_FindOrAllocHeadSet(int, int);
void * d2_LoadForm(int, int, void *);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(void *);
void d2_SetForm(void *, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_CreateRadioGroup(int);
int d2_AddElementToWindow(int, int, int, int);
int d2_EqualizeWindowButtonWidths(int, int, char *, int);
int io_FormatTextBuffer(char *, int, ...);
void d2_SetElementFont(int, int);
void d2_CreateButtonRow(int, int, void *, int, int, int);
void d2_SetElementEnabled(void *, int);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(void *);
int d2_DispatchAlchemyOrder(char*, ALCHEMY_DRAW_SLOT*, int);
void d2_ShowGreenMessageBox(void *, char *, int);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x56a570: addresses read from its body (D18) */
#define ADDR_67D370 0x627b78
#else
#define ADDR_67D370 0x67d370
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x56a570: paired native operands (D18) */
#define ADDR_5848B0 0x56a570
#define ADDR_679060 0x623dd8
#define ADDR_68B3F8 0x635a48
#define ADDR_6A9380 0x653524
#define ADDR_868060 0x810100
#define ADDR_14B5404 0x145a364
#define ADDR_14B5428 0x145a388
#define ADDR_14B542C 0x145a38c
#define ADDR_14B58E8 0x145a848
#define ADDR_14B58EC 0x145a84c
#define ADDR_14B58F0 0x145a850
#define ADDR_14B58F4 0x145a854
#define ADDR_14B5908 0x145a868
#define ADDR_14B596C 0x145a8cc
#else
#define ADDR_5848B0 0x5848b0
#define ADDR_679060 0x679060
#define ADDR_68B3F8 0x68b3f8
#define ADDR_6A9380 0x6a9380
#define ADDR_868060 0x868060
#define ADDR_14B5404 0x14b5404
#define ADDR_14B5428 0x14b5428
#define ADDR_14B542C 0x14b542c
#define ADDR_14B58E8 0x14b58e8
#define ADDR_14B58EC 0x14b58ec
#define ADDR_14B58F0 0x14b58f0
#define ADDR_14B58F4 0x14b58f4
#define ADDR_14B5908 0x14b5908
#define ADDR_14B596C 0x14b596c
#endif
/* ADDRESS: GOLDTL 0x5848b0 */
/* ADDRESS: GOLDDE 0x0056a570 */
void d2_RunAlchemyDialog(char* a0)
{
	char msg[992];
	char buf[256];
	unsigned int pt[2];
	ALCHEMY_DRAW_SLOT* rec[3];
	int val[3];
	int item[3];
	int count;
	int i;
	int off;
	int y;
	int id;
	int idx;
	int keep;
	int last;
	int base;
	void *r;
	void *w;
	unsigned int exp;
	int *fields;
	int *ent;
	ALCHEMY_DRAW_SLOT* rp;

	memset(rec, 0, sizeof(rec));
	count = 0;
	pt[0] = gm_FindOrAllocHeadSet(0, 0x52);
	for (i = 0; i < 3; i++) {
		r = ahm_GetDrawSlot(i);
		if (((ALCHEMY_DRAW_SLOT*) r)->active != 0) {
			rec[count] = r;
			val[count] = ahm_CalcRecipeScore(r);
			count++;
		}
	}
	if (count == 0) {
		io_FormatTextBuffer(msg, 0x404a, ADDR_868060 + gm_ActiveTownIndex * 0x2f4);
		d2_ShowGreenMessageBox(*(void **)ADDR_14B5404, msg, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	w = d2_LoadForm(0, 0, (void *)ADDR_6A9380);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(w);
	d2_SetForm(w, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(w, 1);
	d2_SetForm(w, 2);
	keep = d2_CurrentWindowId;
	d2_SetForm(w, 3);
	last = d2_CurrentWindowId;
	d2_SetForm(w, 1);
	io_AppendText((char*) (0x4039));
	d2_SetForm(w, 2);
	idx = d2_CreateRadioGroup(0);
	y = 0x31;
	i = 0;
	off = 0;
	if (count > 0) {
		do {
			item[i] = d2_AddElementToWindow(5, y - 0x19, 0x6c7, keep);
			fields = (int *)((char *)pt[0] + 0x34);
			item[i] = d2_AddElementToWindow(7, y - 0x17, fields[i % 2] + 0x639, keep);
			ent = (int *)((unsigned int)d2_Controls + item[i] * 0x2f4);
			ent[0x5c / 4] = 1;
			d2_AddToRadioGroup(idx, item[i]);
			r = rec[off / 4];
			rp = r;
			io_FormatTextBuffer(buf, ADDR_68B3F8, *(unsigned int *)(ADDR_14B5908 + rp->y * 4), *(unsigned int *)(ADDR_14B596C + rp->x * 4));
			id = d2_EqualizeWindowButtonWidths(0, y - 0x30, buf, keep);
			base = *(int *)((char*) d2_WindowMetricsView + keep * 0x3cc);
			ent = (int *)((unsigned int)d2_Controls + id * 0x2f4);
			ent[0x18 / 4] = base;
			ent[0x6c / 4] = 1;
			d2_SetElementFont(id, 0x54);
			io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int *)ADDR_14B58E8);
			id = d2_EqualizeWindowButtonWidths(0x50, y - 0x1a, buf, keep);
			ent = (int *)((unsigned int)d2_Controls + id * 0x2f4);
			ent[0x18 / 4] = *(int *)((char*) d2_WindowMetricsView + keep * 0x3cc) - 0x50;
			d2_SetElementFont(id, 0x54);
			d2_DrawSegmentedBar(0x8c, y - 0x1a, (unsigned char) rp->v.b, 0x4df);
			io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int *)ADDR_14B58EC);
			id = d2_EqualizeWindowButtonWidths(0x50, y - 0xd, buf, keep);
			ent = (int *)((unsigned int)d2_Controls + id * 0x2f4);
			ent[0x18 / 4] = *(int *)((char*) d2_WindowMetricsView + keep * 0x3cc) - 0x50;
			d2_SetElementFont(id, 0x54);
			d2_DrawSegmentedBar(0x8c, y - 0xd, (unsigned char) rp->v.c, 0x4df);
			io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int *)ADDR_14B58F0);
			id = d2_EqualizeWindowButtonWidths(0x50, y, buf, keep);
			ent = (int *)((unsigned int)d2_Controls + id * 0x2f4);
			ent[0x18 / 4] = *(int *)((char*) d2_WindowMetricsView + keep * 0x3cc) - 0x50;
			d2_SetElementFont(id, 0x54);
			d2_DrawSegmentedBar(0x8c, y, (unsigned char) rp->v.d, 0x4df);
			io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int *)ADDR_14B58F4);
			id = d2_EqualizeWindowButtonWidths(0x50, y + 0xd, buf, keep);
			ent = (int *)((unsigned int)d2_Controls + id * 0x2f4);
			ent[0x18 / 4] = *(int *)((char*) d2_WindowMetricsView + keep * 0x3cc) - 0x50;
			d2_SetElementFont(id, 0x54);
			d2_DrawSegmentedBar(0x8c, y + 0xd, (unsigned char) rp->v.e, 0x4df);
			io_FormatTextBuffer(buf, 0x403f, (unsigned char) rp->v.k);
			id = d2_EqualizeWindowButtonWidths(0xfa, y - 0x1b, buf, keep);
			ent = (int *)((unsigned int)d2_Controls + id * 0x2f4);
			ent[0x18 / 4] = *(int *)((char*) d2_WindowMetricsView + keep * 0x3cc) - 0xfa;
			io_FormatTextBuffer(buf, 0x4040, ahm_CalcRecipeScore(r));
			id = d2_EqualizeWindowButtonWidths(0xfa, y - 0xe, buf, keep);
			ent = (int *)((unsigned int)d2_Controls + id * 0x2f4);
			ent[0x18 / 4] = *(int *)((char*) d2_WindowMetricsView + keep * 0x3cc) - 0xfa;
			io_FormatTextBuffer(buf, 0x4041, rp->v.f * 2 + 0x9a8);
			id = d2_EqualizeWindowButtonWidths(0xfa, y - 1, buf, keep);
			ent = (int *)((unsigned int)d2_Controls + id * 0x2f4);
			ent[0x18 / 4] = *(int *)((char*) d2_WindowMetricsView + keep * 0x3cc) - 0xfa;
			off += 4;
			y += 0x64;
			i++;
		} while (i < count);
	}
	d2_SetForm(w, 3);
	d2_CreateButtonRow(last, 0, pt, 2, *(int *)ADDR_14B5428, *(int *)ADDR_14B542C);
	d2_DialogButtonAction = -1;
	do {
		r = (void *)pt[0];
		exp = *(unsigned int *)((char*) d2_RadioGroupItems + idx * 0x8c);
		d2_SetElementEnabled(r, (exp != 0xffffffff) && (i != 0));
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction != -1) {
			if (*(unsigned int *)ADDR_67D370 == pt[0]) {
				for (id = 0; id < 3; id++) {
					if (exp == (unsigned int)id) {
						if (d2_DispatchAlchemyOrder(a0, rec[id], val[id])) {
							d2_DialogCloseRequested = 1;
						}
					}
				}
			} else if (*(unsigned int *)ADDR_67D370 == pt[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(ADDR_5848B0, 0x677c7));
	d2_ClearRadioGroup(idx);
	d2_DestroyForm(w);
	d3_EndCameraAndUiMode();
}
