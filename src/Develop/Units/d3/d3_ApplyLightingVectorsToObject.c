extern int g_7e4530;
extern unsigned char _dpad_6a2938[];
extern unsigned char _dpad_6a2a88[];
/* ADDRESS: GOLDTL 0x0052a320 */
/* ADDRESS: GOLDDE 0x00513530 */
char __cdecl d3_ApplyLightingVectorsToObject(char* e)
{
	char* base;
	int* src;
	int i;

	if (g_7e4530 == 0) {
		if (e[0x215] & 4)
			base = (char*) (_dpad_6a2938 + 0x70);
		else
			base = (char*) _dpad_6a2938;
	} else {
		base = (char*) (_dpad_6a2a88 + 0x70);
		if (!(e[0x215] & 4))
			base = (char*) _dpad_6a2a88;
	}
	src = (int*) base;
	i = 0;
	do {
		*(int*) (*(char**) (e + 0x1e8) + i + 0x18) = *src;
		*(int*) (*(char**) (e + 0x1e8) + i + 0x1c) = src[1];
		*(int*) (*(char**) (e + 0x1e8) + i + 0x20) = src[2];
		*(int*) (*(char**) (e + 0x1e8) + i + 0x24) = src[3];
		src += 4;
		i += 0x38;
	} while (i < 0x150);
	return 1;
}
