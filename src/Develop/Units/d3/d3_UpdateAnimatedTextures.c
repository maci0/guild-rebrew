#if defined(REBREW_GOLD)
typedef struct
{
	char pad00[0x40];
	int f40;
	char pad44[0x50 - 0x44];
	int x50;
	char pad54[0x70 - 0x54];
	unsigned char frames;
	unsigned char f5d;
	unsigned char f5e;
	char pad73[0x80 - 0x73];
} D3_TEX_ANIM_SLOT;
// SIZE 0x80
#else
typedef struct
{
	char pad00[0x40];
	int f40;
	char pad44[0x5c - 0x44];
	unsigned char frames;
	unsigned char f5d;
	unsigned char f5e;
	char pad5f[0x70 - 0x5f];
} D3_TEX_ANIM_SLOT;
// SIZE 0x70
#endif

extern char* d3_TextureBank;
extern unsigned int g_662ea8[];

unsigned int __cdecl vfs_CalcCrc32(void* buf, unsigned int n);
int __cdecl d3_FindTextureVariant(int idx, int frame);

/* ADDRESS: GOLDTL 0x0045cbe0 */
/* ADDRESS: GOLDDE 0x00451b90 */
char __cdecl d3_UpdateAnimatedTextures(char* o, unsigned int t)
{
#if defined(REBREW_GOLD)
	char* m;
	D3_TEX_ANIM_SLOT** arr;
	D3_TEX_ANIM_SLOT* e;
	D3_TEX_ANIM_SLOT* res;
	D3_TEX_ANIM_SLOT** mat;
	unsigned int h;
	int i;
	int j;
	int n;
	int mat_count;
	int x50;

	m = *(char**) (o + 0x1cc);
	if (m != 0 && *(int*) (m + 0x10) != 0 && *(int*) (m + 8) > 0) {
		arr = *(D3_TEX_ANIM_SLOT***) (m + 0x14);
		h = vfs_CalcCrc32(&o, 4);
		m = *(char**) (o + 0x1cc);
		mat_count = *(int*) (m + 0xc);
		n = *(int*) (*(char**) (m + 0x10) + 0x1e0);
		for (i = 0; i < n; i++) {
			e = arr[i];
			if (e != 0 && e->frames > 0 && e->f5d == 0 && (e->f5e & 0xf) > 0 && e->f40 > 0) {
				x50 = e->x50;
				res = (D3_TEX_ANIM_SLOT*) d3_FindTextureVariant(e - ((D3_TEX_ANIM_SLOT*)d3_TextureBank), (t / ((unsigned int*) 0x5ebc60)[e->f5e & 0xf] + h) % e->frames);
				if (mat_count > 0) {
					mat = (D3_TEX_ANIM_SLOT**) (*(char**) (*(char**) (o + 0x1cc) + 4) + 0x14);
					for (j = mat_count; j != 0; j--, mat = (D3_TEX_ANIM_SLOT**) ((char*) mat + 0x28)) {
						if (*mat != 0 && (*mat)->x50 == x50) {
							*mat = res;
						}
					}
				}
			}
		}
	}
	return 1;
#else
	char* m;
	D3_TEX_ANIM_SLOT** arr;
	D3_TEX_ANIM_SLOT* e;
	unsigned int h;
	int i;
	int n;

	m = *(char**) (o + 0x1cc);
	if (m != 0 && *(int*) (m + 0x318) != 0 && *(int*) (m + 0x310) > 0) {
		arr = *(D3_TEX_ANIM_SLOT***) (m + 0x31c);
		h = vfs_CalcCrc32(&o, 4);
		n = *(int*) (*(char**) (*(char**) (o + 0x1cc) + 0x318) + 0x1e4);
		for (i = 0; i < n; i++) {
			e = arr[i];
			if (e != 0 && e->frames > 0 && e->f5d == 0 && (e->f5e & 0xf) > 0 && e->f40 > 0) {
				arr[n + i] = (D3_TEX_ANIM_SLOT*) d3_FindTextureVariant(e - ((D3_TEX_ANIM_SLOT*)d3_TextureBank), (t / g_662ea8[e->f5e & 0xf] + h) % e->frames);
			}
		}
	}
	return 1;
#endif
}
