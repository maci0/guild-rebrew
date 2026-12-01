extern char str_space[];
/* fcn_0044d350 — store the current value into the record's 0xdc slot. */

void* __cdecl fcn_0064f026(int, int);
float __cdecl fcn_0064d62e(void*);

/* ADDRESS: GOLD 0x0044eae0 */
/* ADDRESS: GOLDTL 0x0044d350 */
/* ADDRESS: GOLDDE 0x00443100 */
void __cdecl d3_ParseMatUvwRotate(int unused, int ctx)
{
	char* base;
	float value;

	value = fcn_0064d62e(fcn_0064f026(0, (int) &str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xdc) = value;
}
