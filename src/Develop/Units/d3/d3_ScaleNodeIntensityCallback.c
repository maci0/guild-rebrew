/* ADDRESS: GOLDTL 0x00445d00 */
/* ADDRESS: GOLDDETL 0x0043da90 */
/* ADDRESS: GOLDDE 0x00449d80 */
char d3_ScaleNodeIntensityCallback(char* p, float* q)
{
	*(float*) (p + 0x94) = *q * *(float*) (p + 0x94);
	return 1;
}
