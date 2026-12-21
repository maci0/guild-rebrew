int evt_FindScriptByName(int id);

/* ADDRESS: GOLDDETL 0x0040b4d0 */
/* ADDRESS: GOLDDE 0x0040b7a0 */
int FindScript(int* a)
{
	return evt_FindScriptByName(*a);
}
