int d2_GetResourceData(int font);
int d2_GetResourceBankEntry(int font_data, unsigned short character);

/* ADDRESS: GOLD 0x00472c70 */
/* ADDRESS: GOLDDE 0x00472c80 */
void d2_GetWindowBorderSize(void* context, int* width, int* height)
{
	int font;

	if (*((unsigned char*) context + 0xc) & 4) {
		font = d2_GetResourceData(*(int*) ((char*) context + 0x278));
		*height = *(unsigned short*) (d2_GetResourceBankEntry(font, 4) + 0xa);
		*width = *(unsigned short*) (d2_GetResourceBankEntry(font, 6) + 6);
		return;
	}
	*height = 0;
	*width = 0;
}
