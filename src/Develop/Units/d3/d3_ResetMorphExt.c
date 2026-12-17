typedef struct D3_MORPH_SLOT_STATE {
	int f0;
	int f4;
	char pad8[0x5c];
	int f64;
	int f68;
	int f6c;
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	char pad71[0xb];
} D3_MORPH_SLOT_STATE;
/* SIZE 0x7c */

/* ADDRESS: GOLDTL 0x00439e10 */
/* ADDRESS: GOLDDETL 0x00432d20 */
void d3_ResetMorphExt(char* a, int v)
{
	int i;
	D3_MORPH_SLOT_STATE* e;

	*(int*) (a + 0x49c) = 0;
	a[0x49c] = 0xff;
	*(int*) (a + 0x324) = 0;
	*(int*) (a + 0x310) = 0;
	*(int*) (a + 0x314) = 0;
	*(int*) (a + 0x318) = 0;
	*(int*) (a + 0x320) = v;
	e = (D3_MORPH_SLOT_STATE*) (a + 0x32c);
	for (i = 3; i != 0; i--) {
		e->b1 = 0;
		e->f64 = 0;
		e->f0 = 0;
		e->f4 = 0;
		((int*) e)[-1] = 0;
		e->f68 = 0;
		e++;
	}
}
