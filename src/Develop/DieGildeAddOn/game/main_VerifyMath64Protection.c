

int main_RunRainierProtectionCheck(void);
void __stdcall exit(int);

int main_VerifyMath64Protection(void)
{
	if (main_RunRainierProtectionCheck() != 0) {
		exit(-1);
	}
	return 0;
}
