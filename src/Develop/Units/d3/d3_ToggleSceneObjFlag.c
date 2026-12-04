extern double dbl_0_6;
extern double dbl_0_3;
extern double dbl_neg_0_3;



double __cdecl gm_RandomFloat01(void);

/* ADDRESS: GOLDDE 0x00513b20 */
char __cdecl d3_ToggleSceneObjFlag(char* e, int flag)
{
	float v;

	if (flag == 0) {
		v = (gm_RandomFloat01() * dbl_0_6 + dbl_0_3);
	} else {
		v = (dbl_neg_0_3 - gm_RandomFloat01() * dbl_0_6);
	}
	if (*(int*) (e + 0x1e8) != 0) {
		*(float*) (*(int*) (e + 0x1e8) + 0x1a4) = v;
	}
	return 1;
}
