extern int d2_CombatTurnTimerGaugeId;
extern char d2_CurrentWindowId[];
extern char g_14a9a14[];
extern char *d2_Controls;
extern char str_dollar_C[];
/* Build the two dialog windows for the current city record and initialize
 * their screen offsets. */

int d2_LoadForm(int, int, int);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int d2_AddWindowTextButton(int, int, int, unsigned int, unsigned int);
void d2_CenterElement(int);
int d2_AddWindowValueGauge(int, int, int, int, unsigned int, int, int,
                        unsigned int);
int io_AppendText(char*, ...);
void d2_ClearCombatHudSlots(void);
void d2_InitCombatUnitCards(void);

#if defined(REBREW_GOLD)
#define HUD_CTRL_STRIDE 0x2ec
#define HUD_WIN_STRIDE 0x3c4
#define HUD_WIN_CHILD_OFF 0x30c
#define HUD_CTRL_FLAG_A 0x5c
#define HUD_CTRL_GAUGE_OFF 0x74
#define HUD_CTRL_GAUGE_TYPE unsigned short
#define HUD_CTRL_FLAG_B 0x4c
#define HUD_WIN_WIDTH(p) (*(short*) ((p) + 8))
#define HUD_FORM_NAME_OFF 0x714
#define HUD_DIALOG_SLOT_OFF 0x342c
#define HUD_GAUGE_MAX_OFF 0x800
#define HUD_SUBFORM_OFF 0x804
#else
#define HUD_CTRL_STRIDE 0x2f4
#define HUD_WIN_STRIDE 0x3cc
#define HUD_WIN_CHILD_OFF 0x31c
#define HUD_CTRL_FLAG_A 0x6c
#define HUD_CTRL_GAUGE_OFF 0x84
#define HUD_CTRL_GAUGE_TYPE unsigned int
#define HUD_CTRL_FLAG_B 0x5c
#define HUD_WIN_WIDTH(p) (*(int*) ((p) + 0xc))
#if defined(REBREW_GOLDDE)
#define HUD_FORM_NAME_OFF 0x714
#define HUD_GAUGE_MAX_OFF 0x800
#define HUD_SUBFORM_OFF 0x804
#else
#define HUD_FORM_NAME_OFF 0x72c
#define HUD_GAUGE_MAX_OFF 0x818
#define HUD_SUBFORM_OFF 0x81c
#endif
#define HUD_DIALOG_SLOT_OFF 0xa00
#endif

/* ADDRESS: GOLD 0x004d6a50 */
/* ADDRESS: GOLDTL 0x004d7e50 */
/* ADDRESS: GOLDDE 0x004c4da0 */
void d2_InitCombatHud(void)
{
	int dialog;
	extern int d2_CombatUnitCardFormId;
	extern int d2_CombatSpecialActionBtnId;
	extern int d2_CurrentWindow;
	extern int cut_TurnDurationTicks;
	extern int cut_DuelHudFormId;
	extern char g_00f8f38c[];

	dialog = d2_LoadForm(0, 0, ((int) &d2_CombatTurnTimerGaugeId + HUD_FORM_NAME_OFF));
	d2_CombatUnitCardFormId = dialog;
	d2_CenterForm(dialog, 3);
	d2_SetForm(dialog, 0);
	d2_CombatSpecialActionBtnId =
		d2_AddWindowTextButton(0x10, 0xc, 0xbf, *(unsigned int*) &g_14a9a14, *(unsigned int*) &d2_CurrentWindowId);
	*(unsigned int*) (*(unsigned int*) (int) &d2_Controls +
					  *(unsigned int*) &d2_CombatSpecialActionBtnId * HUD_CTRL_STRIDE + HUD_CTRL_FLAG_A) = 1;
	d2_CenterElement(*(unsigned int*) &d2_CombatSpecialActionBtnId);
	*(unsigned int*) &d2_CombatTurnTimerGaugeId = d2_AddWindowValueGauge(
		(HUD_WIN_WIDTH(*(unsigned int*) &d2_CurrentWindow) - 0x190) / 2,
		0x37,
		0x190,
		0,
		*(unsigned int*) &cut_TurnDurationTicks,
		0x83,
		0x42,
		*(unsigned int*) &d2_CurrentWindowId
	);
	*(HUD_CTRL_GAUGE_TYPE*) (*(unsigned int*) (int) &d2_Controls +
							 *(unsigned int*) &d2_CombatTurnTimerGaugeId * HUD_CTRL_STRIDE + HUD_CTRL_GAUGE_OFF) = 0x54;
	*(unsigned int*) (*(unsigned int*) (int) &d2_Controls +
					  *(int*) (*(unsigned int*) &d2_CurrentWindowId * HUD_WIN_STRIDE + (int) g_00f8f38c) *
						  HUD_CTRL_STRIDE +
					  HUD_CTRL_FLAG_B) = 1;
	d2_SetForm(*(unsigned int*) &cut_DuelHudFormId, 0);
	io_AppendText((char*) ((int) &str_dollar_C));
	d2_ClearCombatHudSlots();
	d2_InitCombatUnitCards();
}
