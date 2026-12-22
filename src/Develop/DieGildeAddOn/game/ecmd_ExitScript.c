/* StopScript -- calls evt_RequestScriptExit(*arg). */

int evt_RequestScriptExit(int);

/* ADDRESS: GOLDDE 0x0040b6f0 */
int StopScript(int* a)
{
	evt_RequestScriptExit(*a);
	return 0;
}
