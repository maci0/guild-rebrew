
/* ADDRESS: GOLDTL 0x00549b50 */
void __cdecl he_InitializeAction41Time(char* dst)
{
	dst += 0x52;
	*(int*) dst = *(int*) 0x7f4c00;
	*(int*) (dst + 4) = *(int*) 0x7f4c04;
	*(int*) (dst + 8) = *(int*) 0x7f4c08;
	*(unsigned short*) (dst + 0xc) = *(unsigned short*) 0x7f4c0c;
}
