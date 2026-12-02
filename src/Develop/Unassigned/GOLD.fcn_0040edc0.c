int __cdecl m_is_tracked(void *);
void __cdecl d3_DestroyEffect(int);
void __cdecl evt_LogScriptError(int, int, int);

/* ADDRESS: GOLD 0x0040edc0 */
int __cdecl ecmd_KillParticle(int *p)
{
	int g;

	if (m_is_tracked((void *)*p) != 0) {
		d3_DestroyEffect(*p);
		return 0;
	}
	g = *(int *)0x6332b8;
	evt_LogScriptError(g, *(int *)(g + 0x118), 0x5f2908);
	return 0;
}
