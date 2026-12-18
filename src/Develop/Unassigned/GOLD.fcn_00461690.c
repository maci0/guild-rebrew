void __cdecl d3_CloneTexture(unsigned char *param_1, char param_2, char param_3);
/* ADDRESS: GOLD 0x00461690 */
void __cdecl fcn_00461690(unsigned char *param_1, char param_2, char param_3)
{
	if (param_1[0x6c] >= 0xff && (param_1[0x6e] & 1) == 0 && param_2 != -1) {
		d3_CloneTexture(param_1, param_2, param_3);
	}
}
