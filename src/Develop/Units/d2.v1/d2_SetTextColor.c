void __cdecl d2_SetActiveTextColor(unsigned char r, unsigned char g, unsigned char b);

/* ADDRESS: GOLD 0x0046f170 */
/* ADDRESS: GOLDTL 0x0046bd00 */
/* ADDRESS: GOLDDE 0x0045f380 */
void __cdecl d2_SetTextColor(unsigned char r, unsigned char g, unsigned char b)
{
	d2_SetActiveTextColor(r, g, b);
}
