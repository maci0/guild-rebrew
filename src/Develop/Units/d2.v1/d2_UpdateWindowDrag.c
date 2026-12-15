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
extern int io_GoldCursorOsBypass;
extern int io_GoldMouseRightBound;
extern int io_GoldMouseBottomBound;
extern int io_GoldMouseLeftBound;
extern int io_GoldMouseTopBound;
extern int g_6f4ee4;
extern int g_6f4ee8;
extern short g_f8a674;
extern short g_f8a676;

void io_SetMouseCursorPos(int x, int y);
/* ADDRESS: GOLD 0x005a7b30 */
int d2_UpdateWindowDrag(char* w)
{
	int dx;
	int dy;
	int r;

	r = 0;
	if (g_14673a8 != 0 && d2_GoldWindowDragActive == 0) {
		io_GoldCursorOsBypass = 0;
		d2_GoldWindowDragActive = 1;
		d2_GoldDragStartCursorX = (int) g_1467380;
		d2_GoldDragStartCursorY = (int) g_1467382;
		d2_GoldDragStartWindowX = *(int*) (w + 0x258);
		d2_GoldDragStartWindowY = *(int*) (w + 0x248);
		d2_GoldDragSavedMouseRightBound = io_GoldMouseRightBound;
		d2_GoldDragSavedMouseBottomBound = io_GoldMouseBottomBound;
		d2_GoldDragSavedMouseLeftBound = io_GoldMouseLeftBound;
		d2_GoldDragSavedMouseTopBound = io_GoldMouseTopBound;
		io_GoldMouseLeftBound = d2_GoldDragStartCursorX - d2_GoldDragStartWindowX;
		io_GoldMouseRightBound = g_6f4ee8 - d2_GoldDragStartWindowX - 0x200 + d2_GoldDragStartCursorX;
		io_GoldMouseTopBound = d2_GoldDragStartCursorY - d2_GoldDragStartWindowY;
		io_GoldMouseBottomBound = g_6f4ee4 - d2_GoldDragStartWindowY - 0x168 + d2_GoldDragStartCursorY;
	}
	else if (g_14673a8 == 0) {
		if (d2_GoldWindowDragActive != 0) {
			io_GoldMouseBottomBound = d2_GoldDragSavedMouseBottomBound;
			io_GoldMouseLeftBound = d2_GoldDragSavedMouseLeftBound;
			io_GoldMouseRightBound = d2_GoldDragSavedMouseRightBound;
			d2_GoldDragStartCursorX = 0;
			d2_GoldDragStartCursorY = 0;
			io_GoldMouseTopBound = d2_GoldDragSavedMouseTopBound;
			io_GoldCursorOsBypass = 1;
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
extern int g_774a74;
extern int g_774a6c;
extern int g_774a70;
extern int g_774a5c;
extern int g_774a60;
extern int g_774a50;
extern int g_774a44;
extern int g_774a54;
extern int g_774a48;
extern int g_6772c4;
extern int g_6772bc;
extern int g_6772c0;
extern int g_6b5c80;
extern int g_6b5c84;
extern int g_778d20;
extern int g_778d24;
extern int g_100f1e8;
extern int g_100f1ec;

void io_SetMouseCursorPos(int x, int y);
/* ADDRESS: GOLDTL 0x005b0f00 */
/* ADDRESS: GOLDDE 0x00595900 */
int d2_UpdateWindowDrag(char* w)
{
	int dx;
	int dy;
	int r;

	r = 0;
	if (g_14ce8e8 != 0 && g_774a74 == 0) {
		g_6772c4 = 0;
		g_774a74 = 1;
		g_774a6c = (int) g_14ce8c0;
		g_774a70 = (int) g_14ce8c2;
		g_774a5c = *(int*) (w + 0x268);
		g_774a60 = *(int*) (w + 0x258);
		g_774a50 = g_6772bc;
		g_774a44 = g_6772c0;
		g_774a54 = g_6b5c80;
		g_774a48 = g_6b5c84;
		g_6b5c80 = g_774a6c - g_774a5c;
		g_6772bc = g_778d24 - g_774a5c - 0x200 + g_774a6c;
		g_6b5c84 = g_774a70 - g_774a60;
		g_6772c0 = g_778d20 - g_774a60 - 0x168 + g_774a70;
	}
	else if (g_14ce8e8 == 0) {
		if (g_774a74 != 0) {
			g_6772c0 = g_774a44;
			g_6b5c80 = g_774a54;
			g_6772bc = g_774a50;
			g_774a6c = 0;
			g_774a70 = 0;
			g_6b5c84 = g_774a48;
			g_6772c4 = 1;
			io_SetMouseCursorPos(g_100f1e8, g_100f1ec);
			g_774a74 = 0;
			return 0;
		}
		goto done;
	}
	dx = (int) (float) (g_14cf900 - g_774a6c);
	dy = (int) (float) (g_14cf902 - g_774a70);
	if (*(int*) (w + 0x268) != g_774a5c + dx || *(int*) (w + 0x258) != g_774a60 + dy) {
		r = 1;
	}
	*(int*) (w + 0x268) = g_774a5c + dx;
	*(int*) (w + 0x258) = g_774a60 + dy;
done:
	return r;
}
#endif
