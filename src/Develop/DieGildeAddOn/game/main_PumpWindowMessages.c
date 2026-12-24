extern char main_WindowMsg[];
typedef void* HWND;

extern HWND main_GameWindow;
extern int main_QuitRequested;

__declspec(dllimport) int __stdcall PeekMessageA(void*, HWND, unsigned int, unsigned int, unsigned int);
__declspec(dllimport) int __stdcall GetMessageA(void*, HWND, unsigned int, unsigned int);
__declspec(dllimport) int __stdcall TranslateMessage(void*);
__declspec(dllimport) int __stdcall DispatchMessageA(void*);

/* ADDRESS: GOLDTL 0x005356e0 */
/* ADDRESS: GOLDDETL 0x0051df40 */
/* ADDRESS: GOLD 0x0052fbb0 */
/* ADDRESS: GOLDDE 0x0052fb80 */
int main_PumpWindowMessages(void)
{
	while (PeekMessageA(main_WindowMsg, main_GameWindow, 0, 0, 0) != 0) {
		if (GetMessageA(main_WindowMsg, main_GameWindow, 0, 0) == 0) {
			main_QuitRequested = 1;
		}
		else {
			TranslateMessage(main_WindowMsg);
			DispatchMessageA(main_WindowMsg);
		}
	}
	return 1;
}
