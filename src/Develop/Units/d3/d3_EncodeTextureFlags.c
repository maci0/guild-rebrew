extern char * d3_TextureBank;
extern unsigned int d3_TextureBankCount;
/* ADDRESS: GOLD 0x00460a90 */
void __cdecl d3_EncodeTextureFlags(unsigned char *s, unsigned char *p, unsigned char *q)
{
	unsigned char a;
	unsigned char c;

	if (s != 0 && p != 0 && q != 0) {
		a = s[0x68];
		c = (s[0x72] & 0x0f);
		c = (c + c);
		c = (c | (a & 0x20));
		c = (c + c);
		c = (c | ((a >> 3) & 2));
		c = (c | (a & 1));
		*p = c;
		*q = ((s[0x6a] & 0x1f) | (unsigned char)(s[0x69] << 4));
	}
}

typedef struct TexColGold {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} TexColGold;

typedef struct TexGold {
	char name[0x40];
	int refs;
	int pad44[3];
	int id;
	char pad54[0x18];
	TexColGold col;
	char pad70;
	char kind;
	char pad72[0xe];
} TexGold;

char* __cdecl d3_FindTextureFrame(int index, char frame)
{
	TexGold* p;
	int id;

	if (frame == 0) {
		return (char*) &((TexGold*) d3_TextureBank)[index];
	}
	id = ((TexGold*) d3_TextureBank)[index].id;
	if (((TexGold*) d3_TextureBank)[index].col.a >= 0xff && !((TexGold*) d3_TextureBank)[index].col.c0) {
		for (p = (TexGold*) d3_TextureBank; p <= &((TexGold*) d3_TextureBank)[d3_TextureBankCount - 1]; p++) {
			if (p->refs > 0 && p->id == id && p->kind == frame) {
				return (char*) p;
			}
		}
		return 0;
	}
	for (p = &((TexGold*) d3_TextureBank)[d3_TextureBankCount - 1]; p >= (TexGold*) d3_TextureBank; p--) {
		if (p->refs > 0 && p->id == id && p->kind == frame) {
			return (char*) p;
		}
	}
	return 0;
}
