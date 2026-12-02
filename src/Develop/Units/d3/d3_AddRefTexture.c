

#if defined(REBREW_GOLD)
/* SIZE 0x80 */
typedef struct Tex {
	char name[0x40];
	int refs;
	int pad44[3];
	int id;
	char pad[0x2c];
} Tex;
#define TEX_FLAG_OFF 0x70
#define TEX_BYTE_OFF 0x71
#else
/* SIZE 0x70 */
typedef struct Tex {
	char name[0x40];
	int refs;
	int pad44;
	int id;
	char pad[0x24];
} Tex;
#define TEX_FLAG_OFF 0x5c
#define TEX_BYTE_OFF 0x5d
#endif

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;

/* ADDRESS: GOLDDE 0x004512c0 */
void __cdecl d3_AddRefTexture(Tex* t, char all)
{
	unsigned int i;
	Tex* list;

	if (t == 0) {
		return;
	}
	if (all != 0 && *(int*) ((char*) t + TEX_FLAG_OFF) > 0 && ((char*) t)[TEX_BYTE_OFF] == 0 && t->id != -1) {
		list = ((Tex*)d3_TextureBank);
		for (i = 0; i < d3_TextureBankCount; i++) {
			if (list[i].refs > 0 && list[i].id == t->id) {
				list[i].refs++;
			}
		}
		return;
	}
	t->refs++;
}

#if defined(REBREW_GOLD)

void* __cdecl m_alloc(int, char*);
void __cdecl m_FreeTracked(void*);
char __cdecl vfs_LoadBmpBuffer(const char* name, char* buf, char* palbuf, int flags);
unsigned int __cdecl d3_AllocateTexturePalette(unsigned char* colors, unsigned int colorCount, unsigned char* remap);

void __cdecl d3_LoadTexturePaletteBmp(const char* name, void* tex)
{
	unsigned char remap[256];
	unsigned char used[256];
	unsigned char pal[768];
	unsigned char* tempPixels;
	unsigned char* dstPixels;
	unsigned int dim;
	unsigned int totalPixels;
	unsigned int i;
	unsigned int y;
	unsigned int x;
	unsigned int compactCount;
	unsigned char* srcRgb;
	unsigned char* dstRgb;
	unsigned int* t;

	if (*(unsigned int*) 0xfb9078 == 0) {
		return;
	}
	t = (unsigned int*) tex;
	dim = t[0x1d];
	totalPixels = dim * dim;
	tempPixels = (unsigned char*) m_alloc((int) totalPixels, "d3_ts:tLoadTextureSoft");
	vfs_LoadBmpBuffer(name, (char*) tempPixels, (char*) pal, 7);
	for (i = 0; i < totalPixels; i++) {
		used[tempPixels[i]] = 1;
	}
	compactCount = 0;
	srcRgb = pal;
	dstRgb = pal;
	for (i = 0; i < 256; i++, srcRgb += 3) {
		if (used[i] != 0) {
			dstRgb[0] = srcRgb[0];
			dstRgb[1] = srcRgb[1];
			dstRgb[2] = srcRgb[2];
			remap[i] = (unsigned char) compactCount;
			compactCount++;
			dstRgb += 3;
		}
	}
	for (i = 0; i < totalPixels; i++) {
		tempPixels[i] = remap[tempPixels[i]];
	}
	t[0x12] = d3_AllocateTexturePalette(pal, compactCount, remap);
	dim = t[0x1d];
	t[0x11] = (unsigned int) m_alloc((int) (dim * dim), "d3_ts:LoadTextureSoft(data)");
	dstPixels = (unsigned char*) t[0x11];
	for (y = 0; y < t[0x1d]; y++) {
		for (x = 0; x < t[0x1d]; x++) {
			dstPixels[t[0x1d] * y + x] = remap[tempPixels[t[0x1d] * y + x]];
		}
	}
	m_FreeTracked(tempPixels);
}

#endif
