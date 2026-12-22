extern int d2_CombatCommandFormId;
#if defined(REBREW_GOLD)
int d2_DestroyForm(int);
#else
void d2_DestroyForm(int);
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004cefe0 */
/* ADDRESS: GOLDDE 0x004cefe0 */
void d2_DestroyHudForm(void)
{
	int h;
	h = d2_CombatCommandFormId;
	if (h != -1) {
		d2_DestroyForm(h);
		d2_CombatCommandFormId = -1;
	}
}
#else
/* ADDRESS: GOLDTL 0x004d0050 */
/* ADDRESS: GOLDDETL 0x004bd340 */
void d2_DestroyHudForm(void)
{
	if (*&d2_CombatCommandFormId != -1) {
		d2_DestroyForm(*&d2_CombatCommandFormId);
		*&d2_CombatCommandFormId = -1;
	}
}
#endif
