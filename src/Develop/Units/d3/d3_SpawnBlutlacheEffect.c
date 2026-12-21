#include "Develop/DieGildeAddOn/game/game_data.h"
extern double dbl_inv_180;
extern char str_ub_Blutlache[];
extern char str_sonstiges_ub_Blutlache_baf[];

unsigned int cut_RandMod(int n);
int d3_CreateSceneModelObject(int a, char* pos, float* rot, char* name);
int d3_ApplyObjectAnimation(int h, char* name, int k);

/* ADDRESS: GOLD 0x004de4b0 */
/* ADDRESS: GOLDTL 0x004dfd10 */
/* ADDRESS: GOLDDETL 0x004cc7e0 */
/* ADDRESS: GOLDDE 0x004de4b0 */
int d3_SpawnBlutlacheEffect(char* e)
{
	float rot[3];
	int h;

	rot[0] = 0.0f;
	rot[1] = 0.0f;
	rot[2] = 0.0f;
	rot[1] = cut_RandMod(0x168) * flt_pi * dbl_inv_180;
	h = d3_CreateSceneModelObject(0, *(char**) (*(char**) (e + 0x14) + 0x34) + 0x4c, rot, str_ub_Blutlache);
	return d3_ApplyObjectAnimation(h, str_sonstiges_ub_Blutlache_baf, 0x12);
}
