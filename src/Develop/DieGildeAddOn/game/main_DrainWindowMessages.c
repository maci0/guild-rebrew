typedef void* HWND;
__declspec(dllimport) int __stdcall PeekMessageA(void*, HWND, unsigned int, unsigned int, unsigned int);
__declspec(dllimport) int __stdcall GetMessageA(void*, HWND, unsigned int, unsigned int);
__declspec(dllimport) int __stdcall TranslateMessage(void*);
__declspec(dllimport) long __stdcall DispatchMessageA(void*);

extern HWND main_GameWindow;
extern int main_QuitRequested;

/* ADDRESS: GOLD 0x0052fbb0 */
/* ADDRESS: GOLDDE 0x0052fb80 */
int main_DrainWindowMessages(void)
{
	while (PeekMessageA((void*) 0x75ec40, main_GameWindow, 0, 0, 0) != 0) {
		if (GetMessageA((void*) 0x75ec40, main_GameWindow, 0, 0) == 0) {
			main_QuitRequested = 1;
		}
		else {
			TranslateMessage((void*) 0x75ec40);
			DispatchMessageA((void*) 0x75ec40);
		}
	}
	return 1;
}
