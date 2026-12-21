/* SIZE 0x4 */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} V43a3f0;

typedef struct Tex Tex;
void* d3_DetachAndReleaseTexture(Tex* t, char all);
int d3_CloneTextureWithColorKey(int h, V43a3f0 c, int flag);

void* m_alloc(unsigned int size, const char* file_and_line);
void m_FreeTracked(void*);
void d3_ApplyMaterialVertexColors();
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043d430 */
/* ADDRESS: GOLDDE 0x0043d430 */
void d3_ChangeObjectTransparency(char* a, char* b, V43a3f0 c)
{
	int* tbl;
	int n;
	int i;
	int j;
	int tex;

	if (a == 0 || b == 0) {
		return;
	}
	if (*(int*) (*(char**) (b + 0x10) + 0x1e0) < 0) {
		return;
	}
	if (c.r >= 0xff && !c.f0) {
		tbl = (int*) m_alloc(*(int*) (*(char**) (b + 0x10) + 0x1e0) * 8, "!d3:ChangeObjectTransparency()");
		a[0x211] &= 0x7f;
		*(int*) (b + 0x190) = 0;
		((V43a3f0*) (b + 0x190))->r = 0xff;
		((V43a3f0*) (b + 0x190))->f0 = 0;
		n = 0;
		for (i = 0; i < *(int*) (b + 0xc); i++) {
			tex = *(int*) (*(char**) (b + 4) + i * 0x28 + 0x14);
			if (tex != 0) {
				for (j = 0; j < n; j++) {
					if (tbl[j * 2] == tex) {
						break;
					}
				}
				if (j == n) {
					tbl[j * 2] = tex;
					tbl[j * 2 + 1] = (int) d3_DetachAndReleaseTexture((Tex*) tex, 1);
					n++;
				}
				*(int*) (*(char**) (b + 4) + i * 0x28 + 0x14) = tbl[j * 2 + 1];
			}
		}
		m_FreeTracked(tbl);
		d3_ApplyMaterialVertexColors(a, b, 0, c);
		return;
	}
	if (((V43a3f0*) (b + 0x190))->r == 0xff && !((V43a3f0*) (b + 0x190))->f0) {
		a[0x211] |= 0x80;
		tbl = (int*) m_alloc(*(int*) (*(char**) (b + 0x10) + 0x1e0) << 3, "!d3:ChangeObjectTransparency()");
		n = 0;
		for (i = 0; i < *(int*) (b + 0xc); i++) {
			tex = *(int*) (*(char**) (b + 4) + i * 0x28 + 0x14);
			if (tex != 0) {
				for (j = 0; j < n; j++) {
					if (tbl[j * 2] == tex) {
						break;
					}
				}
				if (j == n) {
					tbl[j * 2] = tex;
					tbl[j * 2 + 1] = d3_CloneTextureWithColorKey(tex, c, 1);
					n++;
				}
				*(int*) (*(char**) (b + 4) + i * 0x28 + 0x14) = tbl[j * 2 + 1];
			}
		}
		m_FreeTracked(tbl);
	}
	*(V43a3f0*) (b + 0x190) = c;
	d3_ApplyMaterialVertexColors(a, b, 1, c);
}
#else
/* ADDRESS: GOLDTL 0x0043a3f0 */
/* ADDRESS: GOLDDETL 0x00433300 */
void d3_ChangeObjectTransparency(char* a, char* b, V43a3f0 c)
{
	int i;
	int x;
	V43a3f0* v;
	int* h;

	if (a == 0 || b == 0 || *(int*) (*(char**) (b + 0x318) + 0x1e4) < 0) {
		return;
	}
	v = (V43a3f0*) (b + 0x49c);
	if (c.r >= 0xff && !c.f0) {
		a[0x215] &= ~0x20;
		*(int*) v = 0;
		v->f0 = 0;
		v->r = 0xff;
		for (i = 0; i < *(int*) (*(char**) (b + 0x318) + 0x1e4); i++) {
			h = *(int**) (b + 0x31c);
			x = (int) d3_DetachAndReleaseTexture((Tex*) h[i], 1);
			(*(int**) (b + 0x31c))[*(int*) (*(char**) (b + 0x318) + 0x1e4) + i] = x;
			(*(int**) (b + 0x31c))[i] = x;
		}
		return;
	}
	if (v->r == 0xff && !v->f0) {
		a[0x215] |= 0x20;
		for (i = 0; i < *(int*) (*(char**) (b + 0x318) + 0x1e4); i++) {
			x = d3_CloneTextureWithColorKey((*(int**) (b + 0x31c))[i], c, 1);
			(*(int**) (b + 0x31c))[*(int*) (*(char**) (b + 0x318) + 0x1e4) + i] = x;
			(*(int**) (b + 0x31c))[i] = x;
		}
	}
	*v = c;
}
#endif
