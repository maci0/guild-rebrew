#ifndef CLIENT_D3_DIALOG_H
#define CLIENT_D3_DIALOG_H

#include <windows.h>

/* Inferred argument-slot names; non-owning views with unknown backing storage. */
/* ADDRESS: GOLD 0x00631224 */
extern char DialogArgument4;
/* ADDRESS: GOLD 0x00631218 */
extern int DialogArgument5;
/* ADDRESS: GOLD 0x0063121c */
extern int DialogArgument1;

BOOL CALLBACK dd_SelDevDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void dd_SelectDeviceDlg(int a, int unused, HWND owner, char flag, int context);

#endif
