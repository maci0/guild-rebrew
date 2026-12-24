#if defined(REBREW_GOLD)
extern int g_14673a8;
extern short g_1467380;
extern short g_1467382;
extern short g_14683c0;
extern short g_14683c2;
extern int d2_GoldWindowDragActive;
extern int d2_GoldDragStartCursorX;
extern int d2_GoldDragStartCursorY;
extern int d2_GoldDragStartWindowX;
extern int d2_GoldDragStartWindowY;
extern int d2_GoldDragSavedMouseRightBound;
extern int d2_GoldDragSavedMouseBottomBound;
extern int d2_GoldDragSavedMouseLeftBound;
extern int d2_GoldDragSavedMouseTopBound;
extern int CursorOsBypass;
extern int io_MouseRightBound;
extern int io_MouseBottomBound;
extern int io_MouseLeftBound;
extern int io_MouseTopBound;
extern int g_6f4ee4;
extern int g_6f4ee8;
extern short g_f8a674;
extern short g_f8a676;

void io_SetMouseCursorPos(int x, int y);
/* ADDRESS: GOLD 0x005a7b30 */
/* ADDRESS: GOLDDE 0x005a79e0 */
int d2_UpdateWindowDrag(char* w)
{
	int dx;
	int dy;
	int r;

	r = 0;
	if (g_14673a8 != 0 && d2_GoldWindowDragActive == 0) {
		CursorOsBypass = 0;
		d2_GoldWindowDragActive = 1;
		d2_GoldDragStartCursorX = (int) g_1467380;
		d2_GoldDragStartCursorY = (int) g_1467382;
		d2_GoldDragStartWindowX = *(int*) (w + 0x258);
		d2_GoldDragStartWindowY = *(int*) (w + 0x248);
		d2_GoldDragSavedMouseRightBound = io_MouseRightBound;
		d2_GoldDragSavedMouseBottomBound = io_MouseBottomBound;
		d2_GoldDragSavedMouseLeftBound = io_MouseLeftBound;
		d2_GoldDragSavedMouseTopBound = io_MouseTopBound;
		io_MouseLeftBound = d2_GoldDragStartCursorX - d2_GoldDragStartWindowX;
		io_MouseRightBound = g_6f4ee8 - d2_GoldDragStartWindowX - 0x200 + d2_GoldDragStartCursorX;
		io_MouseTopBound = d2_GoldDragStartCursorY - d2_GoldDragStartWindowY;
		io_MouseBottomBound = g_6f4ee4 - d2_GoldDragStartWindowY - 0x168 + d2_GoldDragStartCursorY;
	}
	else if (g_14673a8 == 0) {
		if (d2_GoldWindowDragActive != 0) {
			io_MouseRightBound = d2_GoldDragSavedMouseRightBound;
			io_MouseBottomBound = d2_GoldDragSavedMouseBottomBound;
			io_MouseLeftBound = d2_GoldDragSavedMouseLeftBound;
			d2_GoldDragStartCursorX = 0;
			d2_GoldDragStartCursorY = 0;
			io_MouseTopBound = d2_GoldDragSavedMouseTopBound;
			CursorOsBypass = 1;
			io_SetMouseCursorPos(g_f8a674, g_f8a676);
			d2_GoldWindowDragActive = 0;
			return 0;
		}
		goto done;
	}
	dx = (int) (float) (g_14683c0 - d2_GoldDragStartCursorX);
	dy = (int) (float) (g_14683c2 - d2_GoldDragStartCursorY);
	if (*(int*) (w + 0x258) != d2_GoldDragStartWindowX + dx || *(int*) (w + 0x248) != d2_GoldDragStartWindowY + dy) {
		r = 1;
	}
	*(int*) (w + 0x258) = d2_GoldDragStartWindowX + dx;
	*(int*) (w + 0x248) = d2_GoldDragStartWindowY + dy;
done:
	return r;
}
#else
extern int g_14ce8e8;
extern short g_14ce8c0;
extern short g_14ce8c2;
extern short g_14cf900;
extern short g_14cf902;
extern int d2_WindowDragActive;
extern int d2_WindowDragStartMouseX;
extern int d2_WindowDragStartMouseY;
extern int d2_WindowDragStartWindowX;
extern int d2_WindowDragStartWindowY;
extern int d2_WindowDragSavedRightBound;
extern int d2_WindowDragSavedBottomBound;
extern int d2_WindowDragSavedLeftBound;
extern int d2_WindowDragSavedTopBound;
extern int CursorOsBypass;
extern int io_MouseRightBound;
extern int io_MouseBottomBound;
extern int g_6b5c80;
extern int g_6b5c84;
extern int g_778d20;
extern int g_778d24;
extern int g_100f1e8;
extern int g_100f1ec;

void io_SetMouseCursorPos(int x, int y);
/* ADDRESS: GOLDTL 0x005b0f00 */
/* ADDRESS: GOLDDETL 0x00595900 */
int d2_UpdateWindowDrag(char* w)
{
	int dx;
	int dy;
	int r;

	r = 0;
	if (g_14ce8e8 != 0 && d2_WindowDragActive == 0) {
		CursorOsBypass = 0;
		d2_WindowDragActive = 1;
		d2_WindowDragStartMouseX = (int) g_14ce8c0;
		d2_WindowDragStartMouseY = (int) g_14ce8c2;
		d2_WindowDragStartWindowX = *(int*) (w + 0x268);
		d2_WindowDragStartWindowY = *(int*) (w + 0x258);
		d2_WindowDragSavedRightBound = io_MouseRightBound;
		d2_WindowDragSavedBottomBound = io_MouseBottomBound;
		d2_WindowDragSavedLeftBound = g_6b5c80;
		d2_WindowDragSavedTopBound = g_6b5c84;
		g_6b5c80 = d2_WindowDragStartMouseX - d2_WindowDragStartWindowX;
		io_MouseRightBound = g_778d24 - d2_WindowDragStartWindowX - 0x200 + d2_WindowDragStartMouseX;
		g_6b5c84 = d2_WindowDragStartMouseY - d2_WindowDragStartWindowY;
		io_MouseBottomBound = g_778d20 - d2_WindowDragStartWindowY - 0x168 + d2_WindowDragStartMouseY;
	}
	else if (g_14ce8e8 == 0) {
		if (d2_WindowDragActive != 0) {
			io_MouseRightBound = d2_WindowDragSavedRightBound;
			io_MouseBottomBound = d2_WindowDragSavedBottomBound;
			g_6b5c80 = d2_WindowDragSavedLeftBound;
			d2_WindowDragStartMouseX = 0;
			d2_WindowDragStartMouseY = 0;
			g_6b5c84 = d2_WindowDragSavedTopBound;
			CursorOsBypass = 1;
			io_SetMouseCursorPos(g_100f1e8, g_100f1ec);
			d2_WindowDragActive = 0;
			return 0;
		}
		goto done;
	}
	dx = (int) (float) (g_14cf900 - d2_WindowDragStartMouseX);
	dy = (int) (float) (g_14cf902 - d2_WindowDragStartMouseY);
	if (*(int*) (w + 0x268) != d2_WindowDragStartWindowX + dx ||
		*(int*) (w + 0x258) != d2_WindowDragStartWindowY + dy) {
		r = 1;
	}
	*(int*) (w + 0x268) = d2_WindowDragStartWindowX + dx;
	*(int*) (w + 0x258) = d2_WindowDragStartWindowY + dy;
done:
	return r;
}
#endif
