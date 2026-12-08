extern int g_6772bc;
extern int g_6772c0;
extern int g_6b5c64;
extern int g_6b5c6c;
extern int g_6b5c70;
extern int g_6b5c74;
extern int g_6b5c80;
extern int g_6b5c84;
/* ADDRESS: GOLDTL 0x004127a0 */
void __cdecl d2_ToggleMouseClipBounds(int save)
{
	if (save == 0) {
		g_6b5c64 = g_6772bc;
		g_6b5c6c = g_6772c0;
		g_6b5c70 = g_6b5c84;
		g_6b5c74 = g_6b5c80;
		g_6772bc = 32000;
		g_6772c0 = 32000;
		g_6b5c84 = -32000;
		g_6b5c80 = -32000;
	} else {
		g_6772bc = g_6b5c64;
		g_6772c0 = g_6b5c6c;
		g_6b5c84 = g_6b5c70;
		g_6b5c80 = g_6b5c74;
	}
}
