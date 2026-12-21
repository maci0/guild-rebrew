float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
double gm_RandomFloat01(void);

/* ADDRESS: GOLDTL 0x0050e720 */
/* ADDRESS: GOLDDETL 0x004f9460 */
/* ADDRESS: GOLDDE 0x0050b290 */
int gm_RollFavorRatioCheck(int entity1, int entity2, int numerator, int denominator)
{
	double scaledFavor;

	scaledFavor = gm_CalcEntityFavor(entity1, entity2, 1) * 0.01f;
	return scaledFavor * numerator / denominator > gm_RandomFloat01() + 0.15;
}
