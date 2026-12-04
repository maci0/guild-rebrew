


extern float flt_0_003;
extern float flt_0_03;
extern float flt_0_004;
extern float flt_0_04;

int __cdecl gm_QueryEntities(int a, int b, int c, int d, int e);

/* ADDRESS: GOLDDE 0x004dd430 */
void __cdecl gm_CalcArtillerySpread(char* p, float* o1, float* o2)
{
	float x;
	float y;

	x = 0.02f;
	y = 0.2f;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25c)) {
		x = 0.02f - 0.003f;
		y = 0.17f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25f)) {
		x -= flt_0_003;
		y -= flt_0_03;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x260)) {
		x -= flt_0_004;
		y -= flt_0_04;
	}
	*o1 = x;
	*o2 = y;
}
