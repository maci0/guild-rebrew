/* ecmd_ExitScript -- calls evt_RequestScriptExit(*arg). */

int evt_RequestScriptExit(int);

/* ADDRESS: GOLDDE 0x0040b6f0 */
int ecmd_ExitScript(int* a)
{
	evt_RequestScriptExit(*a);
	return 0;
}
