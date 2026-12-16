/* ADDRESS: GOLD 0x0041d1c0 */
int __stdcall dd_EnumVideoModesCallback(int surface_desc, int requested_bpp)
{
	if ((*(unsigned char*) (surface_desc + 0x4c) & 0x40) != 0) {
		if (*(int*) (surface_desc + 0x54) == requested_bpp) {
			if (*(int*) (surface_desc + 0xc) == 0x320 && *(int*) (surface_desc + 8) == 0x258) {
				*(unsigned char*) 0x631225 = 1;
			}
			if (*(int*) (surface_desc + 0xc) == 0x400 && *(int*) (surface_desc + 8) == 0x300) {
				*(unsigned char*) 0x631226 = 1;
			}
			if (*(int*) (surface_desc + 0xc) == 0x480 && *(int*) (surface_desc + 8) == 0x360) {
				*(unsigned char*) 0x631227 = 1;
			}
		}
	}
	return 1;
}
