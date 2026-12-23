
double gm_RandomFloat01(void);

/* ADDRESS: GOLDDETL 0x00513b20 */
/* ADDRESS: GOLDDE 0x00525a80 */
char d3_ToggleSceneObjFlag(char* e, int flag)
{
	float v;

	if (flag == 0) {
		v = (gm_RandomFloat01() * 0.6 + 0.3);
	}
	else {
		v = (-0.3 - gm_RandomFloat01() * 0.6);
	}
	if (*(int*) (e + 0x1e8) != 0) {
		*(float*) (*(int*) (e + 0x1e8) + 0x1a4) = v;
	}
	return 1;
}
