#if defined(REBREW_GOLD)
#include <string.h>

typedef struct {
	unsigned char pad00[0xac];
	unsigned char f_ac;
	unsigned char padad;
	unsigned short f_ae;
} HE_ACTION;

typedef struct {
	unsigned char pad00[0x4c];
	int f4c;
	unsigned char pad50[0x24];
	short f74;
	unsigned char pad76[0x14a];
	int f1c0;
	unsigned char pad1c4[8];
	int f1cc;
	int f1d0;
	unsigned char pad1d4[0x118];
} D2_CONTROL;

typedef struct {
	int a;
	int b;
	int c;
	short d;
} POS14;

typedef struct {
	int f00;
	unsigned char kind;
	unsigned char pad05[3];
	int f08;
	int f0c;
	unsigned char pad10[0x18];
	int f28;
	int f2c;
	int f30;
	unsigned short f34;
	unsigned char f36;
	unsigned char pad37;
	unsigned int list[6];
	unsigned char pad50[8];
	unsigned char f58;
	unsigned char pad59;
	unsigned short f5a;
	unsigned char pad5c[4];
	int f60;
	unsigned char pad64[0x94];
} D2_HANDEL_SUCHEN_REQ;

extern int d2_CurrentWindowId;
extern unsigned char g_f8f128[];
extern D2_CONTROL* d2_Controls;
extern char* d2_ObjektNameTable[];
extern int d2_DialogButtonAction;
extern int g_5fe710;
extern unsigned char g_770b84[];
extern POS14 g_770ae0;
extern char* txt_TextEntries[];
extern int g_14673a0;
extern int d2_DialogCloseRequested;

unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);
int d2_CheckOwnerBlocked(void* entity);
HE_ACTION* he_StartHandlungSearch(int n, ...);
HE_ACTION* he_fn_Handlung(void);
int d2_LoadForm(short x, short y, char* name);
void d2_CenterTopLevelWindows(int k);
int d2_SetForm(int k, int i);
void d2_DrawWindowFrame(int wnd, int page, int icon);
int io_AppendText(char* format_selector, ...);
void d2_OpenPlayerBar(int unused, char arg);
void d2_ResetBuildingUiSlots(void);
int d2_AddElementToWindow(short x, short y, int image, int window);
void d2_SetControlText(int id, char* text);
void d2_SetElementEnabledVisibility(int idx, int flag);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
void d2_SyncWareProduktionSlotGrid(int a0, int a1);
void d2_RefreshWorkshopInventoryGrids(int a0, int a1, int a2, int a3);
int main_RunFrameLoop(int handler_fn, unsigned int flags);
void io_FormatTextBuffer(char* output, int format_selector, ...);
void d3snd_PlayWorkerOrderVoice(void);
void sv_ClearObjectSelection(void);
int cm_SendCopyEntityData(void* packet);
int cm_GetCommandStatus(int i);
int cm_GetCommandResult(int slot_idx);
void d2_ShowModalMessageBox(int a0, int a1);
void d2_RestoreHudAfterDialog(void);
void d2_FreeWindowSlot(int index);
void d3_EndCameraAndUiMode(void);
/* ADDRESS: GOLD 0x00595ae0 */
/* ADDRESS: GOLDDE 0x00595a00 */
void d2_RunHandelSuchenDialog(int gebaeude, int a1)
{
	int i;
	int h;
	int x;
	int sel;
	int cnt;
	char* p;
	unsigned int ids[7];
	int total;
	int handles[3];
	D2_HANDEL_SUCHEN_REQ req;
	char text[256];

	ids[0] = 0x1c1;
	ids[1] = 0x1c2;
	ids[2] = 0x1c3;
	ids[6] = (unsigned int) gm_QueryEntities(*(int*) (gebaeude + 0x5d), 2, 6, 0, 0x2a);
	if (d2_CheckOwnerBlocked((void*) gebaeude)) {
		return;
	}
	for (i = 3; i < 6; i++) {
		ids[i] = 0;
	}
	h = (int) he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (gebaeude + 1));
	while (h) {
		i = 0;
		do {
			if (*(unsigned short*) (h + 0xae) == ids[i]) {
				ids[i + 3] += *(unsigned char*) (h + 0xac);
				break;
			}
			i++;
		} while (i < 3);
		h = (int) he_fn_Handlung();
	}
	total = d2_LoadForm(0, 0, "HANDEL\\HANDEL_SUCHEN");
	d2_CenterTopLevelWindows(total);
	d2_SetForm(total, 0);
	d2_DrawWindowFrame(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(total, 3);
	io_AppendText((char*) 0x1806);
	d2_OpenPlayerBar(gebaeude, 0);
	d2_ResetBuildingUiSlots();
	d2_CenterTopLevelWindows(total);
	d2_SetForm(total, 2);
	x = *(short*) (g_f8f128 + d2_CurrentWindowId * 0x3c4) / 2 - 0xa8;
	for (i = 0; i < 3; i++) {
		h = d2_AddElementToWindow((short) (x + 0x28), (short) (i * 0x50 + 0x19), ids[i] + 0xdf, d2_CurrentWindowId);
		d2_Controls[h].f4c = 1;
		d2_Controls[h].f1c0 = 3;
		d2_Controls[h].f1cc = 100;
		d2_Controls[h].f1d0 = 0x10;
		d2_Controls[h].f74 = 0x54;
		d2_SetControlText(h, d2_ObjektNameTable[(int) ids[i] * 2]);
		handles[i] = h;
		d2_SetElementEnabledVisibility(h, 1);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid(gebaeude, ids[6]);
	d2_RefreshWorkshopInventoryGrids(total, 1, 0, gebaeude);
	sel = main_RunFrameLoop((int) d2_RunHandelSuchenDialog, 0x677c7);
	while (sel) {
		d2_SyncWareProduktionSlotGrid(gebaeude, ids[6]);
		d2_RefreshWorkshopInventoryGrids(total, 1, 0, gebaeude);
		for (i = 3; i < 6; i++) {
			ids[i] = 0;
		}
		h = (int) he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (gebaeude + 1));
		while (h) {
			i = 0;
			do {
				if (*(unsigned short*) (h + 0xae) == ids[i]) {
					ids[i + 3] += *(unsigned char*) (h + 0xac);
					break;
				}
				i++;
			} while (i < 3);
			h = (int) he_fn_Handlung();
		}
		d2_SetForm(total, 2);
		for (i = 0; i < 3; i++) {
			d2_SetElementEnabledVisibility(handles[i], 1);
			if (ids[i + 3] == 1) {
				io_FormatTextBuffer(text, 0x1807, ids[i + 3], (int) ids[i] * 2 + 0x9a8);
			}
			else if ((int) ids[i + 3] > 1) {
				io_FormatTextBuffer(text, 0x1808, ids[i + 3], (int) ids[i] * 2 + 0x9a8);
			}
			else {
				io_FormatTextBuffer(text, (int) ((int) "%s"), (int) ids[i] * 2 + 0x9a8);
			}
			d2_SetControlText(handles[i], text);
		}
		if (d2_DialogButtonAction != -1) {
			for (sel = 0; sel < 3; sel++) {
				if (handles[sel] == g_5fe710) {
					goto found;
				}
			}
			goto skip_req;
		found:
			if (sel != -1) {
				memset(&req, 0, 0xf8);
				req.kind = 0x15;
				req.f36 = 1;
				req.f08 = *(int*) (g_770b84 + *(unsigned short*) (gebaeude + 0x27) * 0x21c);
				req.f0c = *(int*) (gebaeude + 1);
				req.f28 = g_770ae0.a;
				req.f2c = g_770ae0.b;
				req.f30 = g_770ae0.c;
				req.f34 = g_770ae0.d;
				req.f5a = ids[sel];
				req.f60 = *(int*) (a1 + 2);
				cnt = 0;
				p = (char*) g_770b84;
				do {
					if (cnt >= 6) {
						break;
					}
					if (p[0x184] != 0) {
						req.list[cnt] = *(unsigned int*) p;
						cnt++;
					}
					p += 0x21c;
				} while ((int) p < 0x7d5f84);
				for (i = cnt; i < 6; i++) {
					req.list[i] = -1;
				}
				req.f58 = cnt;
				if (cnt != 0) {
					d3snd_PlayWorkerOrderVoice();
					sv_ClearObjectSelection();
					sel = cm_SendCopyEntityData(&req);
					while (!cm_GetCommandStatus(sel)) {
						main_RunFrameLoop(0, 0x20007);
					}
					cm_GetCommandResult(sel);
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[6145], 4);
				}
			}
		skip_req:;
		}
		else if (g_14673a0 != 0) {
			d2_DialogCloseRequested = 1;
		}
		sel = main_RunFrameLoop((int) d2_RunHandelSuchenDialog, 0x677c7);
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	d2_FreeWindowSlot(total);
	return d3_EndCameraAndUiMode();
}
#else
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;

#include "Develop/Units/d2.v1/d2_gui.h"
extern unsigned char g_entity_base[];
extern s_1015f4c d2_WindowMetricsView[];
extern int d2_ObjektNameTable[];

typedef struct D2_HANDEL_SUCHEN_REQ {
	int f00;            /* 0x00 */
	unsigned char kind; /* 0x04 */
	unsigned char pad05[3];
	int f08;                   /* 0x08 */
	int f0c;                   /* 0x0c */
	unsigned char pad10[0x18]; /* 0x10 */
	int f28;                   /* 0x28 */
	int f2c;                   /* 0x2c */
	int f30;                   /* 0x30 */
	unsigned short f34;        /* 0x34 */
	unsigned char f36;         /* 0x36 */
	unsigned char pad37;
	unsigned int list[6];
	unsigned char pad50[8];
	unsigned char f58; /* 0x58 */
	unsigned char pad59;
	unsigned short f5a; /* 0x5a */
	unsigned char pad5c[4];
	int f60; /* 0x60 */
	unsigned char pad64[0x94];
} D2_HANDEL_SUCHEN_REQ;

int gm_QueryEntities(int, int, ...);
int d2_CheckOwnerBlocked(int);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_DrawPanelFrame(int, int, int);
int io_AppendText(char*, ...);
void d2_InitPlayerBar(int, int);
void d2_ResetBuildingUiSlots(void);
int d2_AddElementToWindow(int, int, int, int);
void d2_SetControlText(int, int);
void d2_SetElementEnabled(int, int);
void d2_SetOverlayAnimation(int, int);
int d2_SyncWareProduktionSlotGrid(char* building, char* a1);
void d2_RefreshWorkshopInventoryGrids(int, int, int, int);
int main_RunFrameLoop(int, int);
void io_FormatTextBuffer(void*, int, ...);
int cm_SendCopyEntityData(void*);
int cm_GetCommandResult(int);
void d2_ShowModalMessageBox(int, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void d2_CenterTopLevelWindows(int);
void d2_DrawWindowFrame(int, int, int);
void d2_OpenPlayerBar(int, int);
void d2_SetElementEnabledVisibility(int, int);
void d2_FreeWindowSlot(int);
#define ADDR_6A9750 "HANDEL\\HANDEL_SUCHEN"
#define D2_CENTER_DLG d2_CenterTopLevelWindows
#define D2_DRAW_FRAME d2_DrawWindowFrame
#define D2_INIT_PBAR d2_OpenPlayerBar
#define D2_SET_ENABLED d2_SetElementEnabledVisibility
#define D2_DESTROY_FORM d2_FreeWindowSlot
#define D2_WIN_WIDTH(id) (*(short*) ((char*) d2_WindowMetricsView + (id) * 0x3c4))
#define D2_CTL_V05C(h) (((D2_CONTROL_GOLD*) d2_Controls)[(h)].value_04c)
#define D2_CTL_FLAGS1D0(h) (((D2_CONTROL_GOLD*) d2_Controls)[(h)].flags_1c0)
#define D2_CTL_V1DC(h) (((D2_CONTROL_GOLD*) d2_Controls)[(h)].value_1cc)
#define D2_CTL_V1E0(h) (((D2_CONTROL_GOLD*) d2_Controls)[(h)].value_1d0)
#define D2_CTL_FONT(h) (((D2_CONTROL_GOLD*) d2_Controls)[(h)].font)
#else
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x583b40: addresses read from its body (D18) */
#define ADDR_6A9750 "HANDEL\\HANDEL_SUCHEN"
#else
#define ADDR_6A9750 "HANDEL\\HANDEL_SUCHEN"
#endif
#define D2_CENTER_DLG d2_CenterDialogWindows
#define D2_DRAW_FRAME d2_DrawPanelFrame
#define D2_INIT_PBAR d2_InitPlayerBar
#define D2_SET_ENABLED d2_SetElementEnabled
#define D2_DESTROY_FORM d2_DestroyForm
#define D2_WIN_WIDTH(id) (*(int*) ((char*) d2_WindowMetricsView + (id) * 0x3cc))
#define D2_CTL_V05C(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].value_05c)
#define D2_CTL_FLAGS1D0(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].flags_1d0)
#define D2_CTL_V1DC(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].value_1dc)
#define D2_CTL_V1E0(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].value_1e0)
#define D2_CTL_FONT(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].font)
#endif
/* ADDRESS: GOLDTL 0x0059ecc0 */
/* ADDRESS: GOLDDETL 0x00583b40 */
void d2_RunHandelSuchenDialog(int gebaeude, int a1)
{
	int i;
	int h;
	int x;
	int sel;
	int cnt;
	char* p;
	unsigned int ids[7];
	int y;
	int total;
	int handles[3];
	D2_HANDEL_SUCHEN_REQ req;
	char text[256];

	ids[0] = 0x1c1;
	ids[1] = 0x1c2;
	ids[2] = 0x1c3;
	{
		int owner = *(int*) (gebaeude + 0x5d);
		ids[6] = gm_QueryEntities(owner, 2, 6, 0, 0x2a);
	}
	if (d2_CheckOwnerBlocked(gebaeude)) {
		return;
	}
	for (i = 3; i < 6; i++) {
		ids[i] = 0;
	}
	h = he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (gebaeude + 1));
	while (h) {
		i = 0;
		do {
			if (*(unsigned short*) (h + 0xae) == ids[i]) {
				ids[i + 3] += *(unsigned char*) (h + 0xac);
				break;
			}
			i++;
		} while (i < 3);
		h = he_fn_Handlung();
	}
	total = d2_LoadForm(0, 0, (char*) ADDR_6A9750);
	D2_CENTER_DLG(total);
	d2_SetForm(total, 0);
	D2_DRAW_FRAME(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(total, 3);
	io_AppendText((char*) (0x1806));
	D2_INIT_PBAR(gebaeude, 0);
	d2_ResetBuildingUiSlots();
	D2_CENTER_DLG(total);
	d2_SetForm(total, 2);
	y = -0x80 + D2_WIN_WIDTH(d2_CurrentWindowId) / 2;
	for (x = 0x19, cnt = 0; x < 0x109; x += 0x50, cnt++) {
		h = d2_AddElementToWindow(y, x, (int) ids[cnt] + 0xdf, d2_CurrentWindowId);
		D2_CTL_V05C(h) = 1;
		D2_CTL_FLAGS1D0(h) = 3;
		D2_CTL_V1DC(h) = 100;
		D2_CTL_V1E0(h) = 0x10;
		D2_CTL_FONT(h) = 0x54;
		d2_SetControlText(h, d2_ObjektNameTable[(int) ids[cnt] * 2]);
		handles[cnt] = h;
		D2_SET_ENABLED(h, 1);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid(gebaeude, ids[6]);
	d2_RefreshWorkshopInventoryGrids(total, 1, 0, gebaeude);
	sel = main_RunFrameLoop((int) d2_RunHandelSuchenDialog, 0x677c7);
	while (sel) {
		d2_SyncWareProduktionSlotGrid(gebaeude, ids[6]);
		d2_RefreshWorkshopInventoryGrids(total, 1, 0, gebaeude);
		for (i = 3; i < 6; i++) {
			ids[i] = 0;
		}
		h = he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (gebaeude + 1));
		while (h) {
			i = 0;
			do {
				if (*(unsigned short*) (h + 0xae) == ids[i]) {
					ids[i + 3] += *(unsigned char*) (h + 0xac);
					break;
				}
				i++;
			} while (i < 3);
			h = he_fn_Handlung();
		}
		d2_SetForm(total, 2);
		for (i = 0; i < 3; i++) {
			D2_SET_ENABLED(handles[i], 1);
			if (ids[i + 3] == 1) {
				io_FormatTextBuffer(text, 0x1807, ids[i + 3], (int) ids[i] * 2 + 0x9a8);
			}
			else if ((int) ids[i + 3] > 1) {
				io_FormatTextBuffer(text, 0x1808, ids[i + 3], (int) ids[i] * 2 + 0x9a8);
			}
			else {
				io_FormatTextBuffer(text, (int) str_fmt_s, (int) ids[i] * 2 + 0x9a8);
			}
			d2_SetControlText(handles[i], text);
		}
		if (d2_DialogButtonAction != -1) {
			for (sel = 0; sel < 3; sel++) {
				if (handles[sel] == d2_CurrentElementId) {
					goto found;
				}
			}
			goto skip_req;
		found:
			if (sel != -1) {
				memset(&req, 0, 0xf8);
				req.kind = 0x15;
				req.f36 = 1;
				req.f08 = *(int*) (*(unsigned short*) (gebaeude + 0x27) * 0x21c + gm_EntityIdField);
				req.f0c = *(int*) (gebaeude + 1);
				*(pos14_7f4c00*) &req.f28 = gm_GameTime;

				req.f5a = ids[sel];
				req.f60 = *(int*) (a1 + 2);
				cnt = 0;
				p = gm_EntityIdField;
				do {
					if (cnt >= 6) {
						break;
					}
					if (p[0x184] != 0) {
						req.list[cnt] = *(unsigned int*) p;
						cnt++;
					}
					p += 0x21c;
				} while ((int) p < ((int) g_entity_base + 0x4));
				for (i = cnt; i < 6; i++) {
					req.list[i] = -1;
				}
				req.f58 = cnt;
				if (cnt != 0) {
					d3snd_PlayWorkerOrderVoice();
					sv_ClearObjectSelection();
					sel = cm_SendCopyEntityData(&req);
					while (!cm_GetCommandStatus(sel)) {
						main_RunFrameLoop(0, 0x20007);
					}
					cm_GetCommandResult(sel);
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[6145], 4);
				}
			}
		skip_req:;
		}
		else if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		sel = main_RunFrameLoop((int) d2_RunHandelSuchenDialog, 0x677c7);
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	D2_DESTROY_FORM(total);
	return d3_EndCameraAndUiMode();
}
#endif
