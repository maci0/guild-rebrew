


extern float flt_0_1_2;

/* ADDRESS: GOLDDE 0x005ca100 */
void __cdecl d3_CalcSpeedRangeFromMass(float x, float y, char* s, float* out)
{
	out[0] = x / *(float*) (s + 0x10) * flt_0_1_2;
	out[1] = y / *(float*) (s + 0x10) * flt_0_1_2;
}
