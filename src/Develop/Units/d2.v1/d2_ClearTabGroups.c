extern char d2_SelectionDialogTabs[];
#ifdef REBREW_GOLD
#define VA_6AC8B0 ((int) &d2_SelectionDialogTabs + 0x8)
#define VA_6AC950 ((int) &d2_SelectionDialogTabs + 0xa8)
#else
#define VA_6AC8B0 ((int) &d2_SelectionDialogTabs + 0x8)
#define VA_6AC950 ((int) &d2_SelectionDialogTabs + 0xa8)
#endif

#if defined(REBREW_GOLDDETL)
#define TAB_GROUPS ((int) &d2_SelectionDialogTabs + 0x8)
#define TAB_GROUPS_END ((int) &d2_SelectionDialogTabs + 0xa8)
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
