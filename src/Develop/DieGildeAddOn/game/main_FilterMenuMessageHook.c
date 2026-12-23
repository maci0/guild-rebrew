__declspec(dllimport) int __stdcall CallNextHookEx(int, int, int, int);
__declspec(dllimport) short __stdcall GetAsyncKeyState(int);
extern int main_MessageHook;

/* ADDRESS: GOLDTL 0x00537fe0 */
int __stdcall main_FilterMenuMessageHook(int arg0, int arg1, void* arg2)
{
	int x;
	int s;

	if (arg0 == 0) {
		x = GetAsyncKeyState(0x11);
		s = (short) x >> 15;
		if (*(int*) arg2 == 0x1b && s) {
			return 1;
		}
		if (*(int*) arg2 == 9 && (*(unsigned char*) ((char*) arg2 + 8) & 0x20)) {
			return 1;
		}
		if (*(int*) arg2 == 0x1b && (*(unsigned char*) ((char*) arg2 + 8) & 0x20)) {
			return 1;
		}
	}
	return CallNextHookEx(main_MessageHook, arg0, arg1, (int) arg2);
}
