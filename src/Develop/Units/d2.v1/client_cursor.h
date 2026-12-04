#ifndef CLIENT_CURSOR_H
#define CLIENT_CURSOR_H

/* Inferred access views; backing allocations and storage owners are unknown. */
/* ADDRESS: GOLD 0x005f3240 */
extern int CursorOsBypass;
/* ADDRESS: GOLD 0x014683c0 */
extern short io_PolledCursorX;
/* ADDRESS: GOLD 0x014683c2 */
extern short CursorY1;
/* ADDRESS: GOLD 0x014673e0 */
extern short io_ActiveInputCursorX;
/* ADDRESS: GOLD 0x014673e2 */
extern short CursorY2;
/* ADDRESS: GOLD 0x01467380 */
extern short io_CursorXGold;
/* ADDRESS: GOLD 0x01467382 */
extern short io_CursorYGold;

void __cdecl io_SetMouseCursorPos(int x, int y);

#endif
