extern int g_772f2c;
void cut_ResolveSimpleCombat(void*);
void cut_RunTacticalCombat(void*, void*);

/* ADDRESS: GOLDTL 0x004da170 */
/* ADDRESS: GOLDDE 0x004c6e60 */
void cut_SkipCombatCutscene(void* p, void* q)
{
	if (g_772f2c == 0) {
		cut_ResolveSimpleCombat(p);
		return;
	}
	cut_RunTacticalCombat(p, q);
}
