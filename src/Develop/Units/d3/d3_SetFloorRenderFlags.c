
extern unsigned char d3_FloorMipmapEnabled;
/* ADDRESS: GOLDTL 0x0043bc00 */
/* ADDRESS: GOLDDE 0x00434990 */
void __cdecl d3_SetFloorRenderFlags(char a, char b)
{
	*(char*) &d3_FloorMipmapEnabled = a;
	*(char*) ((int) &d3_FloorMipmapEnabled + 1) = b;
}
