/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
/* clang-format on */
extern int g_f8f4b8;
extern int g_f8f4bc;
extern int g_f8f4c0;
extern int g_f8f4c4;
#if defined(REBREW_GOLDDETL)
#define WEALTH_VA(tl, de) (de)
#else
#define WEALTH_VA(tl, de) (tl)
#endif
/* Offset of the four window insets. */
#ifdef REBREW_GOLD
#define WINDOW_INSETS 0x398
#else
#define WINDOW_INSETS 0x3a8
#endif
int gm_CalcPersonWealth(unsigned short);
int gm_AccumulateTyped2(int);
int d2_LoadForm(int, int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_GetFormWindow(int, int);
int d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int d2_CloseWindow(int);
int d2_ClearWindowChildren(int, int);
int d2_PopulateOwnerBuildingList(int, int, int);
int d2_PopulateKreditCards(int, int, int, int, int);
int main_RunFrameLoop(int, int);
/* ADDRESS: GOLDTL 0x005a6e90 */
/* ADDRESS: GOLDDETL 0x0058bba0 */
/* ADDRESS: GOLD 0x0059dd50 */
/* ADDRESS: GOLDDE 0x0059dc00 */
int d2_ShowWealthOverviewDialog(unsigned short* subjectRecord)
{
	int activeTab, refreshNeeded;
	int s1c, s20, s24;
	int arr[9][3];
	int i;
	int edi, dialogWindow, r;
	int q1, q2;
	int g;
	int* p;

	refreshNeeded = 1;
	activeTab = 1;

	if (subjectRecord == 0) {
		return 1;
	}

	for (i = 0; i < 9; i++) {
		arr[i][0] = -1;
		arr[i][1] = -1;
		arr[i][2] = 0;
	}

	edi = gm_CalcPersonWealth(*subjectRecord);
	r = gm_AccumulateTyped2((int) subjectRecord);
	dialogWindow = d2_LoadForm(0, 0, ((int) "locations\\geldleihe\\geldleihe_info"));
	d2_SetForm(dialogWindow, 0);

#ifdef REBREW_GOLD
	g = d2_CurrentWindowId * 0x3c4;
	*(int*) ((char*) &g_f8f4b8 + g) = 0xc;
	*(int*) ((char*) &g_f8f4bc + g) = 0x14;
	*(int*) ((char*) &g_f8f4c0 + g) = 0xc;
	*(int*) ((char*) &g_f8f4c4 + g) = 0xc;
#else
	g = d2_CurrentWindowId;
	*(int*) (((int) d2_Windows + WINDOW_INSETS) + g * 0x3cc) = 0xc;
	*(int*) (((int) d2_Windows + WINDOW_INSETS + 4) + g * 0x3cc) = 0x14;
	*(int*) (((int) d2_Windows + WINDOW_INSETS + 8) + g * 0x3cc) = 0xc;
	*(int*) (((int) d2_Windows + WINDOW_INSETS + 12) + g * 0x3cc) = 0xc;
#endif

	d2_SetForm(dialogWindow, 1);
	io_AppendText((char*) (0x18ed));
	d2_SetForm(dialogWindow, 4);
	io_AppendText((char*) (0x18ee), *subjectRecord);
	io_AppendText((char*) (0x18ef), edi, r);

	d2_SetForm(dialogWindow, 3);
	q1 = d2_GetWindowListItem(dialogWindow, 3, io_AppendText((char*) (0x18f0)));
	d2_SetForm(dialogWindow, 5);
	q2 = d2_GetWindowListItem(dialogWindow, 5, io_AppendText((char*) (0x18f1)));
	d2_SetForm(dialogWindow, 0);

#ifdef REBREW_GOLD
	d2_CreateWindowScrollbar(
		0x206,
		0x167,
		(unsigned int) d2_CurrentWindowId,
		d2_GetFormWindow(dialogWindow, 2),
		0x100,
		&s20,
		&s24,
		&s1c
	);
#else
	d2_CreateWindowScrollbar(
		0x206,
		0x167,
		d2_CurrentWindowId,
		d2_GetFormWindow(dialogWindow, 2),
		0x100,
		&s20,
		&s24,
		&s1c
	);
#endif
	d2_CenterDialogWindows(dialogWindow);

	d2_DialogButtonAction = -1;
	d2_CurrentElementId = -1;

	while (1) {
		int k;
		if (refreshNeeded != 0) {
			refreshNeeded = 0;

			for (k = 0; k < 9; k++) {
				if (activeTab != 1) {
					break;
				}
				p = &arr[k][0];
				if (*p != -1) {
					d2_CloseWindow(*p);
					d2_DestroyElement(p[1]);
					p[0] = -1;
					p[1] = -1;
					p[2] = 0;
				}
			}

			d2_SetForm(dialogWindow, 2);
			d2_ClearPaintbox();
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);

			edi = activeTab;
			if (edi == 1) {
				if (d2_PopulateOwnerBuildingList((int) subjectRecord, 0, 0) <= 0) {
					io_AppendText((char*) (0x18f2), *subjectRecord);
				}
			}
			else if (edi == 2) {
				r = d2_PopulateKreditCards((int) subjectRecord, 9, (int) arr, dialogWindow, edi);
				if (r == 0) {
					io_AppendText((char*) (0x18f3), *subjectRecord);
				}
			}
		}
		edi = activeTab;
		if (d2_DialogButtonAction != -1) {
			int eax = d2_CurrentElementId;
			if (eax == q1) {
				if (edi != 1) {
					activeTab = 1;
					refreshNeeded = 1;
				}
			}
			else if (eax == q2) {
				if (edi != 2) {
					activeTab = 2;
					refreshNeeded = 1;
				}
			}
		}

		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}

		if (main_RunFrameLoop(((int) d2_ShowWealthOverviewDialog), 0x677c7) != 0) {
			continue;
		}

		for (i = 0; i < 9; i++) {
			p = &arr[i][0];
			if (*p != -1) {
				d2_CloseWindow(*p);
				d2_DestroyElement(p[1]);
				p[0] = -1;
				p[1] = -1;
				p[2] = 0;
			}
		}

		return ((int (*)(int)) d2_DestroyForm)(dialogWindow);
	}

done:
	return 0;
}
