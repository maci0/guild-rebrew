extern float flt_0_0;

#ifdef REBREW_GOLD
#define NODE_MODEL 0x10
#else
#define NODE_MODEL 0x318
#endif

/* ADDRESS: GOLDTL 0x0044c0c0 */
/* ADDRESS: GOLD 0x0044df20 */
/* ADDRESS: GOLDDE 0x0044df20 */
/* ADDRESS: GOLDDETL 0x00442560 */
float d3_GetModelRadius(int unused, char* node)
{
	if (node != 0) {
		if (*(int*) (node + NODE_MODEL) != 0) {
			return *(float*) (*(int*) (node + NODE_MODEL) + 0x1d4);
		}
	}
#if defined(REBREW_GOLDDETL)
	return flt_0_0;
#else
	return flt_0_0;
#endif
}
