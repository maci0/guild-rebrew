extern char main_WindowMsg[];
typedef void* HWND;
__declspec(dllimport) int __stdcall PeekMessageA(void*, HWND, unsigned int, unsigned int, unsigned int);
__declspec(dllimport) int __stdcall GetMessageA(void*, HWND, unsigned int, unsigned int);
__declspec(dllimport) int __stdcall TranslateMessage(void*);
__declspec(dllimport) long __stdcall DispatchMessageA(void*);

extern HWND main_GameWindow;
extern int main_QuitRequested;

/* ADDRESS: GOLD 0x0052fbb0 */
/* ADDRESS: GOLDDE 0x0052fb80 */
int main_PumpWindowMessages(void)
{
	while (PeekMessageA((void*) main_WindowMsg, main_GameWindow, 0, 0, 0) != 0) {
		if (GetMessageA((void*) main_WindowMsg, main_GameWindow, 0, 0) == 0) {
			main_QuitRequested = 1;
		}
		else {
			TranslateMessage((void*) main_WindowMsg);
			DispatchMessageA((void*) main_WindowMsg);
		}
	}
	return 1;
}
