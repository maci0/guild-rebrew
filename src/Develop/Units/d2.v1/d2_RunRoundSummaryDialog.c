#include <string.h>

extern int gm_LocalPlayerSlot;
extern int g_774968;
extern int g_774978;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_InsideBuildingActive;
extern int main_LoopFlags;
extern int g_6a3420;
extern int d3_ActiveCamera;
extern int d2_CurrentWindowId;
extern int d2_ScreenSurface;
extern int d2_CurrentWindow;
extern int g_1040480;
extern int g_1040484;
extern int g_1040488;
extern int g_104048c;
extern int d2_ScreenHeight;
extern int g_1040494;
extern int d2_DialogButtonAction;
extern char io_LastKeyScancode;
extern char gm_GameTime[];
extern char gm_EntitySlotTable[];
extern double dbl_0_01;
extern char gm_EntityIdField[];

int __cdecl io_AppendText(char*, ...);
char* __cdecl d2_StartScreenFade(int, int, int, int, char*, int, int);
void __cdecl d2_ReleaseOverlaySprite(unsigned char*);
int __cdecl main_RunFrameLoop(int, int);
int __cdecl gm_GetEntityTableEntry(int);
void __cdecl d3_SetNodePosition(char*, int*);
void __cdecl d3_SetObjectRotation(char*, int*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_DestroyHudOverlay(void);
void __cdecl d2_UpdateViewportCenter(int);
int __cdecl d2_CreateScrollPerga(void);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl gm_PackGameTime(void*, void*);
int __cdecl gm_StartFilteredEntitySearch(int, int);
int __cdecl fcn_00503e80(void);
int __cdecl gm_GetBuildingTypeCategory(int);
int __cdecl gm_CalcBuildingRoundBalance(char*, int, int*);
int __cdecl he_GetActiveKrediteByLender(int, int, int, int*);
int __cdecl he_GetActiveKrediteByBorrower(int, char*, int*);
int __cdecl gm_AccumulateTyped2(int);
int __cdecl amt_ProcessPrivilegeIncome(unsigned short, int, int*);
int __cdecl gm_CalcEntityTaxSlots(unsigned short, int*, int);
void __cdecl d2_ToggleActionPopupBar(int);
void __cdecl d2_ClearSurface(int);
void __cdecl d2_SetBackdropResource(int);
void __cdecl d2_AddWindowScrollButtons(int, int, int, int, int);
void __cdecl sb_PlayVoice(char*, char*, int, int, int, int, int);
void __cdecl d2_UpdateScrollPerga(void);
void __cdecl d2_DestroyScrollPerga(void);
int __cdecl gm_CheckAndCollectEntityDebt(char*, int);
void __cdecl cut_ExecuteCutscene(void*);
void __cdecl gm_ResetDynastySlot(int);


/* Black editor panel for the current 0x7f4ca0 entity: prints the building
 * and unit counters, then runs the modal 0x24087 message loop. */
#if defined(REBREW_GOLD)
void __cdecl d2_CenterTopLevelWindows(int);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_StartScreenFade ((char* (__cdecl*)(int,int,int,int,char*,int,int))0x4767c0)
#define d2_ReleaseOverlaySprite ((void (__cdecl*)(unsigned char*))0x476850)
#define fcn_00503e80 ((int (__cdecl*)(void))0x501030)
#define d2_ToggleActionPopupBar ((void (__cdecl*)(int))0x53dc50)
#define d2_SetBackdropResource ((void (__cdecl*)(int))0x46cfc0)
#define d2_UpdateScrollPerga ((void (__cdecl*)(void))0x52fb00)
#define gm_LocalPlayerSlot (*(int*)0x6f25b8)
#define g_774968 (*(int*)0x6f25b0)
#define g_774978 (*(int*)0x6f25c0)
#define d2_InsideBuildingActive (*(int*)0x75e8c0)
#define main_LoopFlags (*(int*)0x760638)
#define g_6a3420 (*(int*)0x624568)
#define d3_ActiveCamera (*(int*)0xfc2dec)
#define d2_CurrentWindowId (*(int*)0x6ed938)
#define d2_ScreenSurface (*(int*)0x6ed924)
#define d2_CurrentWindow (*(int*)0x6ed980)
#define g_1040480 (*(int*)0xfb9060)
#define g_1040484 (*(int*)0xfb9064)
#define g_1040488 (*(int*)0xfb9068)
#define g_104048c (*(int*)0xfb906c)
#define d2_ScreenHeight (*(short*)0xfb9070)
#define g_1040494 (*(short*)0xfb9072)
#define d2_DialogButtonAction (*(int*)0xf8a668)
#define io_LastKeyScancode (*(char*)0x1468410)
#define d2_DialogCloseRequested (*(int*)0x6f22a0)
#define gm_GameTime ((char*)0x770ae0)
#define gm_EntitySlotTable ((char*)0x770b80)
#define gm_EntityIdField ((char*)0x770b84)
#define SUMMARY_BLACK ((char*)0x5fea18)
#define SUMMARY_VOICE ((char*)0x60c26c)
#define SUMMARY_WINDOW_STRIDE 0x3c4
#define SUMMARY_SCROLL_FIELD 0xf8f384
#define SUMMARY_ACCEPT_ACTION 0
#define ADDR_7F4E09 0x770ce9
#define SUMMARY_INCOME_A 0x770d24
#define SUMMARY_INCOME_B 0x770d20
#define SUMMARY_RECEIVED 0x770d1c
#define SUMMARY_PAID 0x770d18
#define SUMMARY_TITLE_A 0x770ce6
#define SUMMARY_GENDER 0x770b89
#define SUMMARY_SEPARATOR 0x6024c4
#define SUMMARY_TAX_FORMAT 0x6253b8
#else
#define SUMMARY_BLACK "BLACK"
#define SUMMARY_VOICE "RollenKurz_s_01"
#define SUMMARY_WINDOW_STRIDE 0x3cc
#define SUMMARY_SCROLL_FIELD 0x10161b4
#define SUMMARY_ACCEPT_ACTION 2
#define SUMMARY_INCOME_A 0x7f4e44
#define SUMMARY_INCOME_B 0x7f4e40
#define SUMMARY_RECEIVED 0x7f4e3c
#define SUMMARY_PAID 0x7f4e38
#define SUMMARY_TITLE_A 0x7f4e06
#define SUMMARY_GENDER 0x7f4ca9
#define SUMMARY_SEPARATOR 0x68112c
#define SUMMARY_TAX_FORMAT 0x6a4340
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x527eb0: addresses read from its body (D18) */
#define ADDR_7F4E09 0xff2538
#else
#define ADDR_7F4E09 0x7f4e09
#endif
#endif
/* ADDRESS: GOLD 0x00539ad0 */
/* ADDRESS: GOLDTL 0x00541620 */
/* ADDRESS: GOLDDE 0x00527eb0 */
void __cdecl d2_RunRoundSummaryDialog(void)
{
	unsigned char panel[0x114];
	struct { unsigned char names[6]; int vals[6]; int vals2[6]; } revenue;

	int dlg;
	int info[0x15];
	int v1d0[10];
	int stamp[10];
	unsigned char* win;
	char* ent;

	unsigned char b;
	int runningTotal;
	int b200;
	int c1fc;
	int d1f8;
	int e1ec;
	int f1e8;
	int g1f4;
	int h1f0;
	int n;
	int i;
	int k;
	int sel;
	int kind;
	double dbl;

	b200 = 0;
	runningTotal = 0;
	f1e8 = 0;
	g1f4 = 0;
	e1ec = 0;
	*(int*) (char*) &d2_InsideBuildingActive = 0;
	if (g_6a3420 != 0) {
		win = (unsigned char*) d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, SUMMARY_BLACK, 0x1e, 1);
		while ((*win & 4) == 0) {
			main_RunFrameLoop(0, main_LoopFlags);
		}
		g1f4 = (int) win;
	}

	sel = gm_GetEntityTableEntry((((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c + (int) gm_EntitySlotTable);
	k = (((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c;
	*(int*) (sel + 0x3c) += *(int*) (k + SUMMARY_INCOME_A) + *(int*) (k + SUMMARY_INCOME_B);
	d3_SetNodePosition((char*) d3_ActiveCamera, (int*) (sel + 0x8c));
	d3_SetObjectRotation((char*) d3_ActiveCamera, (int*) (sel + 0x9c));
	if (g_6a3420 == 0) {
		goto fold;
	}
	d1f8 = 0;
	d2_SetOverlayAnimation(0, 0);
	d2_DestroyHudOverlay();
	d2_UpdateViewportCenter(0x24087);
	dlg = d2_CreateScrollPerga();
	d2_CenterDialogWindows(dlg);
	if (g1f4 != 0) {
		d2_ReleaseOverlaySprite((unsigned char*) g1f4);
		g1f4 = 0;
	}
	d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, SUMMARY_BLACK, 0x1e, 10);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x7d));
	gm_PackGameTime(gm_GameTime, stamp);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x2007));
	k = (((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c;
	runningTotal = *(int*) (k + SUMMARY_RECEIVED);
	c1fc = runningTotal - *(int*) (k + SUMMARY_PAID);
	if (runningTotal != 0) {
		io_AppendText((char*) (0x2008), runningTotal);
	}
	runningTotal = *(int*) ((((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c + SUMMARY_PAID);
	if (runningTotal != 0) {
		io_AppendText((char*) (0x2009), runningTotal);
	}
	runningTotal = c1fc;
	if (*(int*) (sel + 0x40) != 0) {
		io_AppendText((char*) (0x2014), *(int*) (sel + 0x40));
		b200 = *(int*) (sel + 0x40);
		runningTotal = c1fc - b200;
	}
	if (*(int*) (sel + 0x44) != 0) {
		io_AppendText((char*) (0x2016), *(int*) (sel + 0x44));
		runningTotal -= *(int*) (sel + 0x44);
		b200 += *(int*) (sel + 0x44);
	}
	if (*(int*) (sel + 0x48) != 0) {
		io_AppendText((char*) (0x201b), *(int*) (sel + 0x48));
		runningTotal -= *(int*) (sel + 0x48);
		b200 += *(int*) (sel + 0x48);
	}
	if (*(int*) (sel + 0x4c) != 0) {
		io_AppendText((char*) (0x201a), *(int*) (sel + 0x4c));
		runningTotal -= *(int*) (sel + 0x4c);
		b200 += *(int*) (sel + 0x4c);
	}
	if (*(int*) (sel + 0x54) != 0) {
		io_AppendText((char*) (0x2015), *(int*) (sel + 0x54));
		runningTotal -= *(int*) (sel + 0x54);
		b200 += *(int*) (sel + 0x54);
	}
	if (*(int*) (sel + 0x28) != 0) {
		io_AppendText((char*) (0x201c), *(int*) (sel + 0x28));
		runningTotal -= *(int*) (sel + 0x28);
		b200 += *(int*) (sel + 0x28);
	}
	if (*(int*) (sel + 0x14) != 0) {
		io_AppendText((char*) (0x200d), *(int*) (sel + 0x14));
		runningTotal += *(int*) (sel + 0x14);
		c1fc += *(int*) (sel + 0x14);
	}
	if (*(int*) (sel + 0x18) != 0) {
		io_AppendText((char*) (0x200c), *(int*) (sel + 0x18));
		runningTotal += *(int*) (sel + 0x18);
		c1fc += *(int*) (sel + 0x18);
	}
	if (*(int*) (sel + 0x1c) != 0) {
		io_AppendText((char*) (0x200b), *(int*) (sel + 0x1c));
		runningTotal += *(int*) (sel + 0x1c);
		c1fc += *(int*) (sel + 0x1c);
	}
	if (*(int*) (sel + 0x20) != 0) {
		io_AppendText((char*) (0x2010), *(int*) (sel + 0x20));
		runningTotal += *(int*) (sel + 0x20);
		c1fc += *(int*) (sel + 0x20);
	}
	if (*(int*) (sel + 0x50) != 0) {
		io_AppendText((char*) (0x201d), *(int*) (sel + 0x50));
		runningTotal -= *(int*) (sel + 0x50);
		b200 += *(int*) (sel + 0x50);
	}
	if (runningTotal == 0) {
		io_AppendText((char*) (0x201e));
	} else {
		io_AppendText((char*) (0x204c), runningTotal);
	}
	d2_SetForm(dlg, 3);
#if defined(REBREW_GOLD)
	*(short*)((char*)d2_CurrentWindow + 0x27c) = 0x55;
#else
	*(int*) ((char*) d2_CurrentWindow + 0x28c) = 0x55;
#endif
	io_AppendText((char*) (0x2005));
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (SUMMARY_SEPARATOR));
	ent = (char*) gm_StartFilteredEntitySearch(1, 6);
	while (ent != 0) {
		if (*(short*) (ent + 0x27) == (short) (((unsigned short)gm_LocalPlayerSlot) & 0xffff) ||
		    *(short*) (ent + 0x25) == (short) (((unsigned short)gm_LocalPlayerSlot) & 0xffff)) {
			b = *(unsigned char*) ent;
			kind = gm_GetBuildingTypeCategory(b);
			n = gm_CalcBuildingRoundBalance(ent, (((unsigned short)gm_LocalPlayerSlot) & 0xffff), info);
			if (n != 0 || (kind != 5 && kind != 6)) {
				c1fc += *(int*) ((char*) info + 0x44);
				e1ec += *(int*) ((char*) info + 0xc);
				b200 += *(int*) ((char*) info + 0x40);
				d1f8 += *(int*) ((char*) info + 0x50);
			}
		}
		ent = (char*) fcn_00503e80();
	}
	n = he_GetActiveKrediteByLender(((unsigned short)gm_LocalPlayerSlot) & 0xffff, 0, 0xffff, v1d0);
	i = 0; k = 0;
	if (n > 0) {
		do {
			dbl = (double) *(int*) ((char*) v1d0[i] + 0xc0) * 0.01
				* *(int*) ((char*) v1d0[i] + 0xb4);
			c1fc = (c1fc + dbl);
			k = (k + dbl);
			d1f8 = (d1f8 + dbl);
			i++;
		} while (i < n);
		if (k != 0) {
			io_AppendText((char*) (0x2048), k);
		}
	}
	k = (((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c;
	if (*(char*) (k + SUMMARY_TITLE_A) != 0 || *(char*) (k + ADDR_7F4E09) != 0) {
		amt_ProcessPrivilegeIncome((gm_LocalPlayerSlot), 0, v1d0);
		k = (((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c;
		h1f0 = (-(*(char*) (k + SUMMARY_GENDER) != 0) & 0x28) + 0x253;
		b = *(unsigned char*) (k + SUMMARY_TITLE_A);
		if (b != 0) {
			io_AppendText((char*) (0x2049), (int) b + h1f0, v1d0[1]);
		}
		b = *(unsigned char*) ((((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c + ADDR_7F4E09);
		if (b != 0) {
			io_AppendText((char*) (0x2049), (int) b + h1f0, v1d0[2]);
		}
		d1f8 += v1d0[1] + v1d0[2];
		c1fc += v1d0[1] + v1d0[2];
	}
	n = gm_CalcEntityTaxSlots((gm_LocalPlayerSlot), (int*)&revenue, 0);
	if (n != 0) {
		i = 0;
		do {

			if (revenue.names[i] == 0) {
				break;
			}
			io_AppendText((char*) (SUMMARY_TAX_FORMAT), revenue.names[i] + 0x1f64,
				revenue.vals2[i], revenue.vals[i]);
			b200 += revenue.vals[i];
			d1f8 -= revenue.vals[i];
			f1e8 += revenue.vals[i];
			i++;

		} while (i < 6);
	}
	if (e1ec != 0) {
		io_AppendText((char*) (0x204a), e1ec);
	}
	n = he_GetActiveKrediteByBorrower(((unsigned short)gm_LocalPlayerSlot) & 0xffff, 0, v1d0);
	runningTotal = 0;
	i = 0;
	if (n > 0) {
		do {
			dbl = (double) *(int*) ((char*) v1d0[i] + 0xc0) * 0.01
				* *(int*) ((char*) v1d0[i] + 0xb4);
			b200 = (b200 + dbl);
			runningTotal = (runningTotal + dbl);
			d1f8 = (d1f8 - dbl);
			i++;
		} while (i < n);
	}
	if (b200 != 0 && runningTotal != 0) {
		io_AppendText((char*) (0x204b), runningTotal);
	}
	io_AppendText((char*) (0x204c), d1f8);
	c1fc -= b200;
	if (c1fc > 0) {
		io_AppendText((char*) (0x204d), c1fc);
	} else if (c1fc < 0) {
		io_AppendText((char*) (0x204e), c1fc);
	}
	n = gm_AccumulateTyped2((((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c + (int) gm_EntitySlotTable);
	io_AppendText((char*) (0x2029), ((n - f1e8) - e1ec) - runningTotal);
	d2_ToggleActionPopupBar(0xffff);
	d2_ClearSurface(d2_ScreenSurface);
	d2_SetBackdropResource(0x79d);
	g_774978 = 1;
	g_1040488 = 0;
	g_1040480 = g_1040494;
	g_1040484 = 0;
	g_104048c = d2_ScreenHeight;
	d2_SetForm(dlg, 1);
	k = d2_CurrentWindowId;
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x7d));
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, k, 0x767);
	*(int*) (k * SUMMARY_WINDOW_STRIDE + SUMMARY_SCROLL_FIELD) = 0x18;
	sb_PlayVoice(0, SUMMARY_VOICE, 1, 0x3f, 0x7f, 0, 0);
	i = main_RunFrameLoop((int) d2_RunRoundSummaryDialog, 0x24087);
	while (i != 0) {
		d2_UpdateScrollPerga();
		if (d2_DialogButtonAction == SUMMARY_ACCEPT_ACTION || io_LastKeyScancode == 0x1c) {
			d2_DialogCloseRequested = 1;
		}
		i = main_RunFrameLoop((int) d2_RunRoundSummaryDialog, 0x24087);
	}
	d2_DestroyScrollPerga();
fold:
	*(int*) (sel + 0x2c) += *(int*) (sel + 0x14) + *(int*) (sel + 0x18);
	*(int*) (sel + 0x14) = 0;
	*(int*) (sel + 0x30) += *(int*) (sel + 0x1c);
	*(int*) (sel + 0x18) = 0;
	*(int*) (sel + 0x34) += *(int*) (sel + 0x20);
	*(int*) (sel + 0x1c) = 0;
	*(int*) (sel + 0x38) += *(int*) (sel + 0x24);
	*(int*) (sel + 0x20) = 0;
	*(int*) (sel + 0x24) = 0;
	*(int*) (sel + 0x28) = 0;
	*(int*) (sel + 0x40) = 0;
	*(int*) (sel + 0x44) = 0;
	*(int*) (sel + 0x48) = 0;
	*(int*) (sel + 0x4c) = 0;
	*(int*) (sel + 0x50) = 0;
	*(int*) (sel + 0x54) = 0;
	if (g1f4 != 0) {
		d2_ReleaseOverlaySprite((unsigned char*) g1f4);
		g1f4 = 0;
	}
	n = gm_CheckAndCollectEntityDebt((char*) ((((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c + (int) gm_EntitySlotTable),
		-(f1e8 + e1ec + runningTotal));
	if (n != 0) {
		memset(panel, 0, 0x114);
		panel[8] = 9;
		panel[0x26] = 0x60;
		*(int*) (panel + 0x14) = -1;
		panel[0x30] = 1;
		*(int*) (panel + 0xc) = *(int*) ((((unsigned short)gm_LocalPlayerSlot) & 0xffff) * 0x21c + gm_EntityIdField);
		*(int*) (panel + 0x34) = *(int*) (panel + 0xc);
		if (g1f4 != 0) {
			d2_ReleaseOverlaySprite((unsigned char*) g1f4);
		}
		cut_ExecuteCutscene(panel);
		if (g_774968 != 0) {
			gm_ResetDynastySlot(((unsigned short)gm_LocalPlayerSlot) & 0xffff);
		}
		g_774968 = 0;
	}
}
