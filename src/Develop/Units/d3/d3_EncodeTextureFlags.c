extern char * d3_TextureBank;
extern unsigned int d3_TextureBankCount;
/* ADDRESS: GOLD 0x00460a90 */
void __cdecl d3_EncodeTextureFlags(unsigned char *s, unsigned char *p, unsigned char *q)
{
	unsigned char a;
	unsigned char c;

	if (s != 0 && p != 0 && q != 0) {
		a = s[0x68];
		c = (unsigned char)(s[0x72] & 0x0f);
		c = (unsigned char)(c + c);
		c = (unsigned char)(c | (a & 0x20));
		c = (unsigned char)(c + c);
		c = (unsigned char)(c | ((a >> 3) & 2));
		c = (unsigned char)(c | (a & 1));
		*p = c;
		*q = (unsigned char)((s[0x6a] & 0x1f) | (unsigned char)(s[0x69] << 4));
	}
}

char* __cdecl d3_FindTextureFrame(int index, char frame)
{
	char* bank;
	unsigned int count;
	char* base;
	char* end;
	char* cur;

	bank = d3_TextureBank;
	base = bank + index * 0x80;
	if (frame == 0) {
		return base;
	}
	count = d3_TextureBankCount;
	if (base[0x6c] == (char) 0xff && (((unsigned char) base[0x6e]) & 1) == 0) {
		end = bank + (count - 1) * 0x80;
		for (cur = bank; cur <= end; cur += 0x80) {
			if (*(int*) (cur + 0x40) > 0 && *(int*) (cur + 0x50) == *(int*) (base + 0x50) && cur[0x71] == frame) {
				return cur;
			}
		}
		return 0;
	}
	for (cur = bank + count * 0x80 - 0x80; cur >= bank; cur -= 0x80) {
		if (*(int*) (cur + 0x40) > 0 && *(int*) (cur + 0x50) == *(int*) (base + 0x50) && cur[0x71] == frame) {
			return cur;
		}
	}
	return 0;
}
