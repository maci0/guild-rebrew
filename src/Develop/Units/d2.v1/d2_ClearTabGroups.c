#if defined(REBREW_GOLDDE)
#define TAB_GROUPS 0x656408
#define TAB_GROUPS_END 0x6564a8
#else
#define TAB_GROUPS 0x6ac8b0
#define TAB_GROUPS_END 0x6ac950
#endif

/* ADDRESS: GOLDTL 0x005ccbe0 */
/* ADDRESS: GOLDDE 0x005ae670 */
void __cdecl d2_ClearTabGroups(void)
{
	int a;

	for (a = TAB_GROUPS; a < TAB_GROUPS_END; a += 0x14) {
		*(int*) (a - 4) = 0;
		*(int*) a = 0;
	}
}
