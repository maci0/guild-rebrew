extern char str_SetEmitterIsTrigger_invalid_handle[];
extern char evt_CurrentScript[];
typedef struct {
	unsigned char pad_000[0xd4];
	unsigned char rest : 7;
	unsigned char f7 : 1;
} H_4106b0;

int __cdecl m_is_tracked(int);
int __cdecl evt_LogScriptError(void *, int, int);

/* ADDRESS: GOLDTL 0x004106b0 */
/* ADDRESS: GOLDDE 0x0040f4b0 */
int __cdecl SetEmitterIsTrigger(int *o, unsigned char *p)
{
	H_4106b0 *h;
	int *g;

	h = (H_4106b0 *) o[0];
	if (m_is_tracked((int) h) == 0) {
		g = (int *) *(int *) &evt_CurrentScript;
		evt_LogScriptError(g, *(int *) ((char *) g + 0x118), (int) &str_SetEmitterIsTrigger_invalid_handle);
		return 0;
	}
	h->f7 = p[0];
	return 0;
}
