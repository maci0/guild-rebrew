extern int cut_DuelTurnCounter;
void __cdecl cut_ResolveSimpleCombat(void*);
void __cdecl cut_RunTacticalCombat(void*, void*);

/* ADDRESS: GOLDTL 0x004da170 */
/* ADDRESS: GOLDDE 0x004c6e60 */
void __cdecl cut_SkipCombatCutscene(void* p, void* q)
{
	if (cut_DuelTurnCounter == 0) {
		cut_ResolveSimpleCombat(p);
		return;
	}
	cut_RunTacticalCombat(p, q);
}
