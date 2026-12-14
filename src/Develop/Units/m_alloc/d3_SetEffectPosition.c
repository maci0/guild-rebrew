


void d3_SetNodePosition(char*, float*);

/* ADDRESS: GOLD 0x00455a10 */
/* ADDRESS: GOLDTL 0x004526d0 */
/* ADDRESS: GOLDDE 0x00447f80 */
void d3_SetEffectPosition(char* p, float* position)
{
	if (p == 0) {
		return;
	}
	d3_SetNodePosition(p + 0xe8, position);
}
