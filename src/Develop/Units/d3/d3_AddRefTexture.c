#include "Develop/Units/d3/d3_object.h"
#if defined(REBREW_GOLD)
/* SIZE 0x80 */
typedef struct D3_TEXTURE_REFERENCE_RECORD {
	char name[0x40];
	int reference_count;
	int pad44[3];
	int animation_group_id;
	char pad54[0x1c];
	unsigned char animation_frame_count;
	unsigned char animation_frame_index;
	char pad72[0xe];
} D3_TEXTURE_REFERENCE_RECORD;
#else
/* SIZE 0x70 */
typedef struct D3_TEXTURE_REFERENCE_RECORD {
	char name[0x40];
	int reference_count;
	int pad44;
	int animation_group_id;
	char pad4c[0x10];
	unsigned char animation_frame_count;
	unsigned char animation_frame_index;
	char pad5e[0x12];
} D3_TEXTURE_REFERENCE_RECORD;
#endif

extern char* d3_TextureBank;

/* ADDRESS: GOLDDETL 0x004512c0 */
void d3_AddRefTexture(D3_TEXTURE_REFERENCE_RECORD* texture, char include_animation_frames)
{
	unsigned int texture_index;
	D3_TEXTURE_REFERENCE_RECORD* texture_bank;

	if (texture == 0) {
		return;
	}
	if (include_animation_frames != 0 && *(int*) &texture->animation_frame_count > 0 &&
		texture->animation_frame_index == 0 && texture->animation_group_id != -1) {
		texture_bank = ((D3_TEXTURE_REFERENCE_RECORD*) d3_TextureBank);
		for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++) {
			if (texture_bank[texture_index].reference_count > 0 &&
				texture_bank[texture_index].animation_group_id == texture->animation_group_id) {
				texture_bank[texture_index].reference_count++;
			}
		}
		return;
	}
	texture->reference_count++;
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
