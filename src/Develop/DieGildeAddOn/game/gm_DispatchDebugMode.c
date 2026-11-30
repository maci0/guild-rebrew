extern unsigned char io_LastKeyScancode;
extern int g_77480c;

extern void __cdecl gm_DispatchDebugSubsystemKeys(void);
extern void __cdecl gm_DispatchDebugActionKeys(void);
extern void __cdecl d2_DispatchDebugHotkey(void);

/* Mode byte g_14cf950 selects O/P/R; every other value re-dispatches the
 * cached mode in g_77480c. */
/* ADDRESS: GOLDTL 0x005365d0 */
void __cdecl gm_DispatchDebugMode(void)
{
	switch (io_LastKeyScancode) {
	case 0x4f:
		g_77480c = 1;
		break;
	case 0x50:
		g_77480c = 2;
		break;
	case 0x52:
		g_77480c = 0;
		break;
	}
	if (g_77480c == 0) {
		gm_DispatchDebugSubsystemKeys();
	} else if (g_77480c == 1) {
		gm_DispatchDebugActionKeys();
	} else if (g_77480c == 2) {
		d2_DispatchDebugHotkey();
	}
}
