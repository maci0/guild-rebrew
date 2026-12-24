int evt_RequestScriptExit(int);

/* ADDRESS: GOLDTL 0x0040c610 */
/* ADDRESS: GOLDDETL 0x0040b420 */
/* ADDRESS: GOLD 0x0040b6f0 */
/* ADDRESS: GOLDDE 0x0040b6f0 */
int StopScript(int* p)
{
	evt_RequestScriptExit(*p);
	return 0;
}
