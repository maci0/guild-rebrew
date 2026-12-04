extern int d2_SelectedPerson;
extern char * d3_FocusedEntityObject;
#ifdef REBREW_GOLD
#define ENTITY_RESET_FIRST 0x770d08
#define ENTITY_RESET_END 0x7d6108
#define ENTITY_RESET_STATE_3 0x6f2334
#elif defined(REBREW_GOLDDE)
#define ENTITY_RESET_FIRST 0x79cec8
#define ENTITY_RESET_END 0x8022c8
#define ENTITY_RESET_STATE_3 0x71d80c
#else
#define ENTITY_RESET_FIRST 0x7f4e28
#define ENTITY_RESET_END 0x85a228
#define ENTITY_RESET_STATE_3 0x7746f0
#endif

/* ADDRESS: GOLDTL 0x005305a0 */
/* ADDRESS: GOLDDE 0x00518f20 */
void __cdecl sv_ClearObjectSelection(void)
{
	int p;
	d2_SelectedPerson = 0;
	*(int*) &d3_FocusedEntityObject = 0;
	for (p = ENTITY_RESET_FIRST; p < ENTITY_RESET_END; p += 0x21c) {
		*(char*) p = 0;
	}
	*(int*) ENTITY_RESET_STATE_3 = 0;
}
