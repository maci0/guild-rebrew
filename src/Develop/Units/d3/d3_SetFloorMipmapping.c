extern unsigned char d3_FloorMipmapEnabled;

/* ADDRESS: GOLDTL 0x0043bbf0 */
/* ADDRESS: GOLDDE 0x00434980 */
void __cdecl d3_SetFloorMipmapping(unsigned char v)
{
	d3_FloorMipmapEnabled = v;
}
