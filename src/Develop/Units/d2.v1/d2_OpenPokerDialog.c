/* SIZE 0x1c */
typedef struct {
	int win;
	int items[6];
} CARD_ROW_WIN;

extern int d2_CardGameFormId;
extern int d2_CardGameButtonIds[];
extern int d2_CardGameBetGaugeId;
extern CARD_ROW_WIN d2_CardGameRowWindows[];
extern int d2_CurrentWindowId;
extern char* txt_TextEntries[];

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int dlg, int stage);
void d2_CreateButtonRow(int windowId, int y, int* outIds, int labelCount, ...);
void d2_SetElementEnabled(int, int);

/* ADDRESS: GOLDTL 0x005e6ba0 */
/* ADDRESS: GOLD 0x005d9f30 */
/* ADDRESS: GOLDDETL 0x005c7e60 */
/* ADDRESS: GOLDDE 0x005d9de0 */
int d2_OpenPokerDialog(void)
{
	int i;

	if (d2_CardGameFormId != -1) {
		return 0;
	}
	d2_CardGameFormId = d2_LoadForm(0, 0, "Locations\\zigeuner\\poker");
	if (d2_CardGameFormId == -1) {
		return 0;
	}
	d2_CardGameBetGaugeId = -1;
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(d2_CardGameFormId);
	d2_SetForm(d2_CardGameFormId, 1);
	d2_CardGameRowWindows[1].win = d2_CurrentWindowId;
	for (i = 0; i < 5; i++) {
		d2_CardGameRowWindows[1].items[i] = -1;
	}
	d2_CardGameRowWindows[1].items[5] = 0;
	d2_SetForm(d2_CardGameFormId, 2);
	d2_CardGameRowWindows[2].win = d2_CurrentWindowId;
	for (i = 0; i < 5; i++) {
		d2_CardGameRowWindows[2].items[i] = -1;
	}
	d2_CardGameRowWindows[2].items[5] = 0;
	d2_SetForm(d2_CardGameFormId, 3);
	d2_CardGameRowWindows[0].win = d2_CurrentWindowId;
	for (i = 0; i < 5; i++) {
		d2_CardGameRowWindows[0].items[i] = -1;
	}
	d2_CardGameRowWindows[0].items[5] = 1;
	d2_SetForm(d2_CardGameFormId, 6);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		d2_CardGameButtonIds,
		5,
		txt_TextEntries[16970],
		txt_TextEntries[16971],
		txt_TextEntries[16972],
		txt_TextEntries[16973],
		txt_TextEntries[16974]
	);
	d2_SetElementEnabled(d2_CardGameButtonIds[2], 0);
	return 1;
}
