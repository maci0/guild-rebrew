extern float flt_inv_252;

int ahm_CheckFlag(char* p);

/* ADDRESS: GOLDDETL 0x004d8cf0 */
/* ADDRESS: GOLDDE 0x004eab20 */
float ahm_GetEssenceValue(char* p, int which)
{
	if (ahm_CheckFlag(p)) {
		if (which == 0) {
			return (*(unsigned char**) (*(char**) (p + 0x16c) + 0x65))[8] * flt_inv_252;
		}
		if (which == 1) {
			return (*(unsigned char**) (*(char**) (p + 0x16c) + 0x65))[9] * flt_inv_252;
		}
		if (which == 2) {
			return (*(unsigned char**) (*(char**) (p + 0x16c) + 0x65))[0xa] * flt_inv_252;
		}
		if (which == 3) {
			return (*(unsigned char**) (*(char**) (p + 0x16c) + 0x65))[0xb] * flt_inv_252;
		}
	}
	return -1.0f;
}
