extern int io_MouseRightBound;
extern int io_MouseBottomBound;
extern int g_6b5c64;
extern int g_6b5c6c;
extern int g_6b5c70;
extern int g_6b5c74;
extern int g_6b5c80;
extern int g_6b5c84;
/* ADDRESS: GOLDTL 0x004127a0 */
void d2_ToggleMouseClipBounds(int save)
{
	if (save == 0) {
		g_6b5c64 = io_MouseRightBound;
		g_6b5c6c = io_MouseBottomBound;
		g_6b5c74 = g_6b5c80;
		g_6b5c70 = g_6b5c84;
		io_MouseRightBound = 32000;
		io_MouseBottomBound = 32000;
		g_6b5c80 = -32000;
		g_6b5c84 = -32000;
	}
	else {
		io_MouseRightBound = g_6b5c64;
		io_MouseBottomBound = g_6b5c6c;
		g_6b5c80 = g_6b5c74;
		g_6b5c84 = g_6b5c70;
	}
}
