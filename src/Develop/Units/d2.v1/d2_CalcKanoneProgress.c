#ifdef REBREW_GOLD
#define VA_665F14 0x5eec6c
#define VA_665F18 0x5eec70
#else
#define VA_665F14 0x665f14
#define VA_665F18 0x665f18
#endif


// fcn_00580070 — (a[0x10] - c0) / (c1 - c0) where c0=VA_665F18 c1=VA_665F14.

/* ADDRESS: GOLD 0x00580070 */
/* ADDRESS: GOLDTL 0x005886f0 */
/* ADDRESS: GOLDDE 0x0056e3b0 */
float __cdecl d2_CalcKanoneProgress(float* a)
{
	return (a[4] - *(float*) VA_665F18) / (*(float*) VA_665F14 - *(float*) VA_665F18);
}
