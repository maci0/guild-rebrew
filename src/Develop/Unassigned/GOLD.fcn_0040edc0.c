int m_is_tracked(void *);
void d3_DestroyEffect(int);
void evt_LogScriptError(int, int, int);

extern char * evt_CurrentScript;
/* ADDRESS: GOLD 0x0040edc0 */
int ecmd_KillParticle(int *p)
{
	int g;

	if (m_is_tracked((void *)*p) != 0) {
		d3_DestroyEffect(*p);
		return 0;
	}
	g = *(int *) &evt_CurrentScript;
	evt_LogScriptError(g, *(int *)(g + 0x118), 0x5f2908);
	return 0;
}
