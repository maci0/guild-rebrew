
int ahm_CheckFlag(char* p);

/* ADDRESS: GOLDDETL 0x004d8cf0 */
/* ADDRESS: GOLDDE 0x004eab20 */
float ahm_GetEssenceValue(char* p, int which)
{
	if (ahm_CheckFlag(p)) {
		if (which == 0) {
			return (*(unsigned char**) (*(char**) (p + 0x16c) + 0x65))[8] * 0.003968254f;
		}
		if (which == 1) {
			return (*(unsigned char**) (*(char**) (p + 0x16c) + 0x65))[9] * 0.003968254f;
		}
		if (which == 2) {
			return (*(unsigned char**) (*(char**) (p + 0x16c) + 0x65))[0xa] * 0.003968254f;
		}
		if (which == 3) {
			return (*(unsigned char**) (*(char**) (p + 0x16c) + 0x65))[0xb] * 0.003968254f;
		}
	}
	return -1.0f;
}
