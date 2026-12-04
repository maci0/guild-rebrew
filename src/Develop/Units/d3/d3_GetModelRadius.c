
extern float flt_0_0;
/* ADDRESS: GOLDTL 0x0044c0c0 */
/* ADDRESS: GOLDDE 0x00442560 */
float __cdecl d3_GetModelRadius(int unused, char* node)
{
	if (node != 0) {
		if (*(int*) (node + 0x318) != 0) {
			return *(float*) (*(int*) (node + 0x318) + 0x1d4);
		}
	}
#if defined(REBREW_GOLDDE)
	return *(float*) 0x6157c8;
#else
	return flt_0_0;
#endif
}
