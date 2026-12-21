#ifdef REBREW_GOLD
#define VA_6AC8B0 0x62d150
#define VA_6AC950 0x62d1f0
#else
#define VA_6AC8B0 0x6ac8b0
#define VA_6AC950 0x6ac950
#endif

#if defined(REBREW_GOLDDETL)
#define TAB_GROUPS 0x656408
#define TAB_GROUPS_END 0x6564a8
#else
#define TAB_GROUPS VA_6AC8B0
#define TAB_GROUPS_END VA_6AC950
#endif

/* ADDRESS: GOLD 0x005c0a00 */
/* ADDRESS: GOLDTL 0x005ccbe0 */
/* ADDRESS: GOLDDETL 0x005ae670 */
/* ADDRESS: GOLDDE 0x005c08b0 */
void d2_ClearTabGroups(void)
{
	int tab_group_address;

	for (tab_group_address = TAB_GROUPS; tab_group_address < TAB_GROUPS_END; tab_group_address += 0x14) {
		*(int*) (tab_group_address - 4) = 0;
		*(int*) tab_group_address = 0;
	}
}
