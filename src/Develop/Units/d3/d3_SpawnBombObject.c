typedef struct {
	int p;
	int t;
} rec8;
/* SIZE 0x8 */

extern char d3_ActiveBombs[];
extern char str_ob_BOMBE[];
extern volatile int gm_GameTicks;

int d3_CreateSceneModelObject(int, int, float*, char*);

/* ADDRESS: GOLDDETL 0x004bc5f0 */
/* ADDRESS: GOLDDE 0x004ce290 */
rec8* d3_SpawnBombObject(int pos)
{
	float v[3];
	int i;

	v[0] = 0;
	v[1] = 0;
	v[2] = 0;
	for (i = 0; i < 32; i++) {
		if (((rec8*) d3_ActiveBombs)[i].p == 0) {
			((rec8*) d3_ActiveBombs)[i].p = d3_CreateSceneModelObject(0, pos, v, str_ob_BOMBE);
			((rec8*) d3_ActiveBombs)[i].t = gm_GameTicks;
			return &((rec8*) d3_ActiveBombs)[i];
		}
	}
	return 0;
}
