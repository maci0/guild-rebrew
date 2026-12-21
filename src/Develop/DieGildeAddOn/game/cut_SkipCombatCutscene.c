extern int cut_DuelTurnCounter;
void cut_ResolveSimpleCombat(void*);
void cut_RunTacticalCombat(void*, void*);

/* ADDRESS: GOLD 0x004d8b10 */
/* ADDRESS: GOLDTL 0x004da170 */
/* ADDRESS: GOLDDETL 0x004c6e60 */
/* ADDRESS: GOLDDE 0x004d8b10 */
void cut_SkipCombatCutscene(void* p, void* q)
{
	if (cut_DuelTurnCounter == 0) {
		cut_ResolveSimpleCombat(p);
		return;
	}
	cut_RunTacticalCombat(p, q);
}
