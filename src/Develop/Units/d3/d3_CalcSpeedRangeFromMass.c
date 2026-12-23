
/* ADDRESS: GOLDDETL 0x005ca100 */
/* ADDRESS: GOLDDE 0x005dc210 */
void d3_CalcSpeedRangeFromMass(float x, float y, char* s, float* out)
{
	out[0] = x / *(float*) (s + 0x10) * 0.1f;
	out[1] = y / *(float*) (s + 0x10) * 0.1f;
}
