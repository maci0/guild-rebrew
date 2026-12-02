
// gm_SameEntityId — a->[1] == b->[1] (b at [esp+4]).

/* ADDRESS: GOLDTL 0x004f1820 */
/* ADDRESS: GOLDDE 0x004dd910 */
int __cdecl gm_SameEntityId(int* b, int* a)
{
	return a[1] == b[1];
}

