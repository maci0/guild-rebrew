int m_is_tracked(void*);
void d3_FreeMeshObject(int);
void evt_LogScriptError(int, int, int);

extern char* evt_CurrentScript;
/* ADDRESS: GOLD 0x0040f0c0 */
/* ADDRESS: GOLDDE 0x0040f0c0 */
int ecmd_KillEmitter(int* p)
{
	int g;

	if (m_is_tracked((void*) *p) != 0) {
		d3_FreeMeshObject(*p);
		return 0;
	}
	g = *(int*) &evt_CurrentScript;
	evt_LogScriptError(g, *(int*) (g + 0x118), ((int) "KillEmitter: invalid handle..."));
	return 0;
}
