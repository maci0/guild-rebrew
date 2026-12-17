/* ADDRESS: GOLDTL 0x00451120 */
/* ADDRESS: GOLDDETL 0x00446d00 */
int d3_CompareLightWeightDesc(float* lhs, float* rhs)
{
	if (*rhs > *lhs) {
		return 1;
	}
	if (*lhs > *rhs) {
		return -1;
	}
	return 0;
}
