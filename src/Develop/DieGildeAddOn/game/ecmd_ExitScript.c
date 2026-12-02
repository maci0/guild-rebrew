
// ecmd_ExitScript — calls evt_RequestScriptExit(*arg).

int __cdecl evt_RequestScriptExit(int);

int __cdecl ecmd_ExitScript(int* a)
{
	evt_RequestScriptExit(*a);
	return 0;
}
