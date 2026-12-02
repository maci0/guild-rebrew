

int __cdecl main_RunRainierProtectionCheck(void);
void __stdcall exit(int);

int __cdecl main_VerifyMath64Protection(void)
{
	if (main_RunRainierProtectionCheck() != 0) {
		exit(-1);
	}
	return 0;
}
