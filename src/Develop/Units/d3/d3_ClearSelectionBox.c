#if defined(REBREW_GOLDDE)
#define SELECTION_BOX_ACTIVE 0x78c600
#else
#define SELECTION_BOX_ACTIVE 0x7e4300
#endif

/* ADDRESS: GOLDTL 0x005345a0 */
/* ADDRESS: GOLDDE 0x0051ce90 */
void __cdecl d3_ClearSelectionBox(void)
{
	*(int*) SELECTION_BOX_ACTIVE = 0;
}
