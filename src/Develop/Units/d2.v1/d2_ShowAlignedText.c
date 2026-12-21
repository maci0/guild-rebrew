typedef struct {
	char pad_000[0x14];
	short width;
	char pad_016[0x46];
	int value_5c;
	char pad_060[0x28c];
} D2_CONTROL_T;

extern int d2_CurrentWindowId;
extern int g_6ed968;
extern int g_6ed96c;
extern int g_6ed970;
extern int g_6ed974;
extern int g_f8f148[];
extern char* d2_Controls;

void d2_SetCurrentFont(int font);
void d2_RenderWrappedText(int x, int y, int w, int h, int zero, int text, int flags);
void d2_ClearPaintboxRect(int x, int y, int width, int height);
int d2_ShowTxt(int x, int y, char* text, int window);
void d2_AssignElementFont(int elem, int font);

/* ADDRESS: GOLD 0x005bd210 */
/* ADDRESS: GOLDDE 0x005bd0c0 */
void d2_ShowCenteredTxt(int text, int x, int y, int w, int font)
{
	int r;

	d2_SetCurrentFont(font);
	if (g_f8f148[d2_CurrentWindowId * 241] != 0) {
		d2_RenderWrappedText(x - w / 2, y, w, 0x140, 0, text, 8);
		d2_ClearPaintboxRect(g_6ed970, g_6ed974, g_6ed968, g_6ed96c);
	}
	r = d2_ShowTxt(x - w / 2, y, (char*) text, d2_CurrentWindowId);
	((D2_CONTROL_T*) d2_Controls)[r].value_5c = 1;
	((D2_CONTROL_T*) d2_Controls)[r].width = (short) w;
	d2_AssignElementFont(r, font);
}

/* ADDRESS: GOLD 0x005bd2e0 */
/* ADDRESS: GOLDDE 0x005bd190 */
void d2_ShowRightAlignedTxt(int text_address, int right_x, int y, int width, int font_id)
{
	int control_id;

	control_id = d2_ShowTxt(right_x - width, y, (char*) text_address, d2_CurrentWindowId);
	*(int*) (((unsigned char*) d2_Controls) + control_id * 0x2ec + 0x60) = 1;
	*(short*) (((unsigned char*) d2_Controls) + control_id * 0x2ec + 0x14) = (short) width;
	d2_AssignElementFont(control_id, font_id);
}

/* ADDRESS: GOLD 0x005bd340 */
/* ADDRESS: GOLDDE 0x005bd1f0 */
void d2_ShowTxtLeftAligned(int text_address, int left_x, int y, unsigned short width, int font_id)
{
	int control_id;

	control_id = d2_ShowTxt(left_x, y, (char*) text_address, d2_CurrentWindowId);
	*(int*) (((unsigned char*) d2_Controls) + control_id * 0x2ec + 0x60) = 0;
	*(unsigned short*) (((unsigned char*) d2_Controls) + control_id * 0x2ec + 0x14) = width;
	d2_AssignElementFont(control_id, font_id);
}
