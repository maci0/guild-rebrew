extern char str_Panel_Panel_AP[15];
extern int __cdecl d2_LoadForm(int a, int b, char *name);
extern int d2_CurrentElementId;
extern int d2_DialogButtonAction;
extern int d2_DialogCloseRequested;
extern unsigned short gm_LocalPlayerSlot;
extern int io_RightButtonReleased;
extern char str_dollar_C[];
void __cdecl d2_CenterDialogWindows(int obj);
void __cdecl d2_SetForm(int obj, int a);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_PopulateDealSummaryList(int win, int sub, int idx, int flag);
int __cdecl d2_GetControlValue(int key);
int __cdecl main_RunFrameLoop(void *proc, int msg);
void __cdecl d2_DestroyForm(int obj);

/* ADDRESS: GOLDTL 0x005c4dc0 */
void __cdecl d2_ShowApPanel(void)
{
	int dlg;
	int i;
	int v;
	int* p;
	int* q;

	dlg = d2_LoadForm(0, 0, str_Panel_Panel_AP);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1ef9));
	d2_PopulateDealSummaryList(dlg, 0, gm_LocalPlayerSlot, 0);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			v = d2_CurrentElementId;
			p = (int *) 0x776ca4;
			q = (int *) 0x776ca0;
			for (i = 0; i < 0x100; i++) {
				if (p[i * 2] != 0 && q[i * 2] == v) {
					*(int *) (p[i * 2] + 8) = d2_GetControlValue(q[i * 2]);
					d2_SetForm(dlg, 0);
					io_AppendText(str_dollar_C);
					d2_PopulateDealSummaryList(dlg, 0, gm_LocalPlayerSlot, 0);
					break;
				}
			}
		}
	} while (main_RunFrameLoop((void *) d2_ShowApPanel, 0x657c7) != 0);
	d2_DestroyForm(dlg);
}
