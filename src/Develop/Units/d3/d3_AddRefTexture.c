#include "Develop/Units/d3/d3_object.h"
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

/* ADDRESS: GOLDDE 0x004512c0 */
void d3_AddRefTexture(Tex* t, char all)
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

void* m_alloc(int, char*);
void m_FreeTracked(void*);
char vfs_LoadBmpBuffer(const char* name, char* buf, char* palbuf, int flags);
unsigned int d3_AllocateTexturePalette(unsigned char* colors, unsigned int colorCount, unsigned char* remap);

void d3_LoadTexturePaletteBmp(const char* name, void* tex)
{
	unsigned char remap[256];
	unsigned char used[256];
	unsigned char pal[768];
	unsigned char* tempPixels;
	unsigned int totalPixels;
	unsigned int i;
	unsigned int compactCount;
	unsigned int* t;

	if (*(unsigned int*) 0xfb9078 == 0) {
		return;
	}
	t = tex;
	tempPixels = m_alloc(t[0x1d] * t[0x1d], "d3_ts:tLoadTextureSoft");
	vfs_LoadBmpBuffer(name, (char*) tempPixels, (char*) pal, 7);
	totalPixels = t[0x1d] * t[0x1d];
	for (i = 0; i < totalPixels; i++) {
		used[tempPixels[i]] = 1;
	}
	compactCount = 0;
	for (i = 0; i < 256; i++) {
		if (used[i] != 0) {
			pal[compactCount * 3] = pal[i * 3];
			pal[compactCount * 3 + 1] = pal[i * 3 + 1];
			pal[compactCount * 3 + 2] = pal[i * 3 + 2];
			remap[i] = compactCount;
			compactCount++;
		}
	}
	for (i = 0; i < t[0x1d] * t[0x1d]; i++) {
		tempPixels[i] = remap[tempPixels[i]];
	}
	t[0x12] = d3_AllocateTexturePalette(pal, compactCount, remap);
	t[0x11] = (unsigned int) m_alloc(t[0x1d] * t[0x1d], "d3_ts:LoadTextureSoft(data)");
	for (i = 0; i < t[0x1d]; i++) {
		for (compactCount = 0; compactCount < t[0x1d]; compactCount++) {
			((unsigned char*) t[0x11])[t[0x1d] * i + compactCount] = remap[tempPixels[t[0x1d] * i + compactCount]];
		}
	}
	m_FreeTracked(tempPixels);
}

#endif
