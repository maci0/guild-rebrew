/* ADDRESS: GOLD 0x004ecdb0 */
/* ADDRESS: GOLDTL 0x004eebb0 */
/* ADDRESS: GOLDDETL 0x004daf80 */
/* ADDRESS: GOLDDE 0x004ecdb0 */
int ahm_AccumulateClampedValue(void* a, void* b)
{
	float clamped_sum;

	clamped_sum = *(float*) ((char*) a + 0x10) + *(float*) ((char*) b + 4);
	clamped_sum = (clamped_sum > 0.0f ? clamped_sum : 0.0f) < 1.0f ? (clamped_sum > 0.0f ? clamped_sum : 0.0f) : 1.0f;
	*(float*) ((char*) b + 4) = clamped_sum;
	return 1;
}
