
/* ecmd_ExitScript -- calls evt_RequestScriptExit(*arg). */

int evt_RequestScriptExit(int);

int ecmd_ExitScript(int* a)
{
	evt_RequestScriptExit(*a);
	return 0;
}
