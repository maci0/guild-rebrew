#if defined(REBREW_GOLD)
typedef struct {
	char pad00[0x40];
	int reference_count;
	char pad44[0x50 - 0x44];
	int animation_group_id;
	char pad54[0x70 - 0x54];
	unsigned char animation_frame_count;
	unsigned char animation_frame_index;
	unsigned char animation_rate_flags;
	char pad73[0x80 - 0x73];
} D3_TEX_ANIM_SLOT;
/* SIZE 0x80 */
#else
typedef struct {
	char pad00[0x40];
	int reference_count;
	char pad44[0x5c - 0x44];
	unsigned char animation_frame_count;
	unsigned char animation_frame_index;
	unsigned char animation_rate_flags;
	char pad5f[0x70 - 0x5f];
} D3_TEX_ANIM_SLOT;
/* SIZE 0x70 */
#endif

extern char* d3_TextureBank;
extern int d3_TextureFramePeriodByRate[];

unsigned int vfs_CalcCrc32(void* buf, unsigned int n);
int d3_FindTextureVariant(int idx, int frame);

/* ADDRESS: GOLDTL 0x0045cbe0 */
/* ADDRESS: GOLDDE 0x00451b90 */
char d3_UpdateAnimatedTextures(char* o, unsigned int t)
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
	int animation_group_id;

	m = *(char**) (o + 0x1cc);
	if (m != 0 && *(int*) (m + 0x10) != 0 && *(int*) (m + 8) > 0) {
		arr = *(D3_TEX_ANIM_SLOT***) (m + 0x14);
		h = vfs_CalcCrc32(&o, 4);
		m = *(char**) (o + 0x1cc);
		mat_count = *(int*) (m + 0xc);
		n = *(int*) (*(char**) (m + 0x10) + 0x1e0);
		for (i = 0; i < n; i++) {
			e = arr[i];
			if (e != 0 && e->animation_frame_count > 0 && e->animation_frame_index == 0 &&
				(e->animation_rate_flags & 0xf) > 0 && e->reference_count > 0) {
				animation_group_id = e->animation_group_id;
				res = (D3_TEX_ANIM_SLOT*) d3_FindTextureVariant(
					e - ((D3_TEX_ANIM_SLOT*) d3_TextureBank),
					(t / ((unsigned int*) 0x5ebc60)[e->animation_rate_flags & 0xf] + h) % e->animation_frame_count
				);
				m = *(char**) (*(char**) (o + 0x1cc) + 4);
				for (j = 0; j < mat_count; j++) {
					mat = (D3_TEX_ANIM_SLOT**) (m + j * 0x28 + 0x14);
					if (*mat != 0 && (*mat)->animation_group_id == animation_group_id) {
						*mat = res;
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
			if (e != 0 && e->animation_frame_count > 0 && e->animation_frame_index == 0 &&
				(e->animation_rate_flags & 0xf) > 0 && e->reference_count > 0) {
				arr[n + i] = (D3_TEX_ANIM_SLOT*) d3_FindTextureVariant(
					e - ((D3_TEX_ANIM_SLOT*) d3_TextureBank),
					(t / (unsigned int) d3_TextureFramePeriodByRate[e->animation_rate_flags & 0xf] + h) %
						e->animation_frame_count
				);
			}
		}
	}
	return 1;
#endif
}
