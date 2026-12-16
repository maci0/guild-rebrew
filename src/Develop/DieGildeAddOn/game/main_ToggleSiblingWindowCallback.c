typedef int(__stdcall* WND_IS_VISIBLE_FN)(int);
typedef void(__stdcall* WND_ENABLE_FN)(int, int);

int __stdcall main_ToggleSiblingWindowCallback(int window, int enable)
{
	if (window != *(int*) 0x774940) {
		if ((*(WND_IS_VISIBLE_FN*) 0x662284)(window) != 0) {
			(*(WND_ENABLE_FN*) 0x6622f0)(window, enable);
		}
	}
	return 1;
}
