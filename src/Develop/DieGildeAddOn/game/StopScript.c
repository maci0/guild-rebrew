int evt_RequestScriptExit(int);

/* ADDRESS: GOLDDETL 0x0040b420 */
int StopScript(int* p)
{
	evt_RequestScriptExit(*p);
	return 0;
}
