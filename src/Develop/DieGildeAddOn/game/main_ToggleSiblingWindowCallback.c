__declspec(dllimport) int __stdcall EnableWindow(int, int);
__declspec(dllimport) int __stdcall IsWindowVisible(int);
extern void* main_GameWindow;

int __stdcall main_ToggleSiblingWindowCallback(int window, int enable)
{
	if (window != (int) main_GameWindow) {
		if (IsWindowVisible(window) != 0) {
			EnableWindow(window, enable);
		}
	}
	return 1;
}
