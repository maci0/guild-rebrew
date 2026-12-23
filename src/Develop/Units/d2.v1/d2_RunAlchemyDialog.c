/* Preserve the source order of the translation unit includes. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* txt_TextEntries[];
/* clang-format on */
extern int d2_RadioGroupItems[1];
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#define ALCHEMY_CONTROL(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)])
#define ALCHEMY_SELECTABLE value_04c
#define ALCHEMY_CENTERED value_05c
#define ALCHEMY_WINDOW_WIDTH(window) (d2_Windows[(window)].width)
#else
extern int d2_WindowMetricsView[];
#define ALCHEMY_CONTROL(id) (((D2_CONTROL_TL*) d2_Controls)[(id)])
#define ALCHEMY_SELECTABLE value_05c
#define ALCHEMY_CENTERED value_06c
#define ALCHEMY_WINDOW_WIDTH(window) (d2_WindowMetricsView[(window) * 0xf3])
#endif

int gm_FindOrAllocHeadSet(int, int);
void* d2_LoadForm(int, int, void*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(void*);
void d2_SetForm(void*, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_CreateRadioGroup(int n, ...);
int d2_AddElementToWindow(int, int, int, int);
int io_FormatTextBuffer(char*, int, ...);
void d2_SetElementFont(int, int);
void d2_CreateButtonRow(int, int, void*, int, int, int);
void d2_SetElementEnabled(void*, int);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(void*);
int d2_DispatchAlchemyOrder(char*, ALCHEMY_DRAW_SLOT*, int);
void d2_ShowGreenMessageBox(void*, char*, int);

extern char str_Locations_Domizil_Alchemistry1[];
#define ADDR_67D370 ((int) &d2_CurrentElementId)
#define ADDR_679060 ((int) str_fmt_s)
#define ADDR_68B3F8 ((int) str_s_s)
#define ADDR_6A9380 ((int) str_Locations_Domizil_Alchemistry1)
#define ADDR_868060 ((int) gm_TownTable)
void d2_RunAlchemyDialog(int, int);
#define ADDR_5848B0 ((int) d2_RunAlchemyDialog)
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x56a570: paired native operands (D18) */
#define ADDR_14B5404 ((int) txt_TextEntries + 0x100e4)
#define ADDR_14B5428 ((int) txt_TextEntries + 0x10108)
#define ADDR_14B542C ((int) txt_TextEntries + 0x1010c)
#define ADDR_14B58E8 ((int) txt_TextEntries + 0x105c8)
#define ADDR_14B58EC ((int) txt_TextEntries + 0x105cc)
#define ADDR_14B58F0 ((int) txt_TextEntries + 0x105d0)
#define ADDR_14B58F4 ((int) txt_TextEntries + 0x105d4)
#define ADDR_14B5908 ((int) txt_TextEntries + 0x105e8)
#define ADDR_14B596C ((int) txt_TextEntries + 0x1064c)
#else
#define ADDR_14B5404 ((int) txt_TextEntries + 0x100e4)
#define ADDR_14B5428 ((int) txt_TextEntries + 0x10108)
#define ADDR_14B542C ((int) txt_TextEntries + 0x1010c)
#define ADDR_14B58E8 ((int) txt_TextEntries + 0x105c8)
#define ADDR_14B58EC ((int) txt_TextEntries + 0x105cc)
#define ADDR_14B58F0 ((int) txt_TextEntries + 0x105d0)
#define ADDR_14B58F4 ((int) txt_TextEntries + 0x105d4)
#define ADDR_14B5908 ((int) txt_TextEntries + 0x105e8)
#define ADDR_14B596C ((int) txt_TextEntries + 0x1064c)
#endif
#if defined(REBREW_GOLD)
/* Gold d2_gui.h declares short coordinates; these calls pass ints. */
#define ALCHEMY_SHOW_TXT ((int (*)(int, int, char*, int)) d2_ShowTxt)
#else
#define ALCHEMY_SHOW_TXT d2_ShowTxt
#endif
/* ADDRESS: GOLDTL 0x5848b0 */
/* ADDRESS: GOLDDETL 0x0056a570 */
/* ADDRESS: GOLDDE 0x0057bf00 */
void d2_RunAlchemyDialog(char* a0)
{
	char msg[1024];
	char buf[256];
	unsigned int pt[7];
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
	void* r;
	void* w;
	unsigned int exp;
	int* fields;
	ALCHEMY_DRAW_SLOT* rp;

	count = 0;
	rec[0] = 0;
	rec[1] = 0;
	rec[2] = 0;
	pt[0] = gm_FindOrAllocHeadSet(0, 0x52);
	for (i = 0; i < 3; i++) {
		r = ahm_GetDrawSlot(i);
		if (((ALCHEMY_DRAW_SLOT*) r)->is_active != 0) {
			rec[count] = r;
			val[count] = ahm_CalcRecipeScore(r);
			count++;
		}
	}
	if (count == 0) {
		io_FormatTextBuffer(msg, 0x404a, gm_ActiveTownIndex * 0x2f4 + ADDR_868060);
		d2_ShowGreenMessageBox(*(void**) ADDR_14B5404, msg, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	w = d2_LoadForm(0, 0, (void*) ADDR_6A9380);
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
	i = 0;
	y = 0x31;
	off = 0;
	while (i < count) {
		*(int*) ((char*) item + off) = d2_AddElementToWindow(5, y - 0x19, 0x6c7, keep);
		fields = (int*) ((char*) pt[0] + 0x34);
		*(int*) ((char*) item + off) = d2_AddElementToWindow(7, y - 0x17, fields[i % 2] + 0x639, keep);
		ALCHEMY_CONTROL(*(int*) ((char*) item + off)).ALCHEMY_SELECTABLE = 1;
		d2_AddToRadioGroup(idx, *(int*) ((char*) item + off));
		rp = rec[i];
		io_FormatTextBuffer(
			buf,
			ADDR_68B3F8,
			*(unsigned int*) (ADDR_14B5908 + rp->screen_y * 4),
			*(unsigned int*) (ADDR_14B596C + rp->screen_x * 4)
		);
		id = ALCHEMY_SHOW_TXT(0, y - 0x30, buf, keep);
		ALCHEMY_CONTROL(id).width = ALCHEMY_WINDOW_WIDTH(keep);
		ALCHEMY_CONTROL(id).ALCHEMY_CENTERED = 1;
		d2_SetElementFont(id, 0x54);
		io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int*) ADDR_14B58E8);
		id = ALCHEMY_SHOW_TXT(0x50, y - 0x1a, buf, keep);
		ALCHEMY_CONTROL(id).width = ALCHEMY_WINDOW_WIDTH(keep) - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y - 0x1a, (unsigned char) rp->player_prototype.essence_0, 0x4df);
		io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int*) ADDR_14B58EC);
		id = ALCHEMY_SHOW_TXT(0x50, y - 0xd, buf, keep);
		ALCHEMY_CONTROL(id).width = ALCHEMY_WINDOW_WIDTH(keep) - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y - 0xd, (unsigned char) rp->player_prototype.essence_1, 0x4df);
		io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int*) ADDR_14B58F0);
		id = ALCHEMY_SHOW_TXT(0x50, y, buf, keep);
		ALCHEMY_CONTROL(id).width = ALCHEMY_WINDOW_WIDTH(keep) - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y, (unsigned char) rp->player_prototype.essence_2, 0x4df);
		io_FormatTextBuffer(buf, ADDR_679060, *(unsigned int*) ADDR_14B58F4);
		id = ALCHEMY_SHOW_TXT(0x50, y + 0xd, buf, keep);
		ALCHEMY_CONTROL(id).width = ALCHEMY_WINDOW_WIDTH(keep) - 0x50;
		d2_SetElementFont(id, 0x54);
		d2_DrawSegmentedBar(0x8c, y + 0xd, (unsigned char) rp->player_prototype.essence_3, 0x4df);
		io_FormatTextBuffer(buf, 0x403f, (unsigned char) rp->player_prototype.alchemist_kind);
		id = ALCHEMY_SHOW_TXT(0xfa, y - 0x1b, buf, keep);
		ALCHEMY_CONTROL(id).width = ALCHEMY_WINDOW_WIDTH(keep) - 0xfa;
		io_FormatTextBuffer(buf, 0x4040, ahm_CalcRecipeScore(rp));
		id = ALCHEMY_SHOW_TXT(0xfa, y - 0xe, buf, keep);
		ALCHEMY_CONTROL(id).width = ALCHEMY_WINDOW_WIDTH(keep) - 0xfa;
		io_FormatTextBuffer(buf, 0x4041, rp->player_prototype.recipe_object_id * 2 + 0x9a8);
		id = ALCHEMY_SHOW_TXT(0xfa, y - 1, buf, keep);
		ALCHEMY_CONTROL(id).width = ALCHEMY_WINDOW_WIDTH(keep) - 0xfa;
		y += 0x64;
		i++;
		off += 4;
	}
	d2_SetForm(w, 3);
	d2_CreateButtonRow(last, 0, pt, 2, *(int*) ADDR_14B5428, *(int*) ADDR_14B542C);
	d2_DialogButtonAction = -1;
	do {
		r = (void*) pt[0];
		d2_SetElementEnabled(r, d2_RadioGroupItems[idx * 0x23] != -1 && i != 0);
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			exp = *(unsigned int*) ADDR_67D370;
			if (exp == (unsigned int) r) {
				for (id = 0; id < 3; id++) {
					if (d2_RadioGroupItems[idx * 0x23] == id) {
						if (d2_DispatchAlchemyOrder(a0, rec[id], val[id])) {
							d2_DialogCloseRequested = 1;
						}
					}
				}
			}
			else if (exp == pt[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunAlchemyDialog, 0x677c7));
	d2_ClearRadioGroup(idx);
	d2_DestroyForm(w);
	d3_EndCameraAndUiMode();
}
