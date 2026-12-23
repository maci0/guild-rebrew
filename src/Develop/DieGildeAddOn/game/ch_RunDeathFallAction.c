#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned int cut_RandMod(int n);
int sb_PlayVoice(int, char*, int, int, int, int, int);
int d3_CreateSceneModelObject(int, char*, float*, char*);
int d3_ApplyObjectAnimation(int, char*, int);

/* ADDRESS: GOLDTL 0x004d4700 */
/* ADDRESS: GOLDDETL 0x004c1650 */
/* ADDRESS: GOLDDE 0x004d3300 */
/* ADDRESS: GOLD 0x004d3300 */
int ch_RunDeathFallAction(char* e)
{
	float rot[3];
	int h;

	rot[0] = 0.0f;
	rot[1] = 0.0f;
	rot[2] = 0.0f;
	rot[1] = cut_RandMod(0x168) * 3.1415927f * 0.005555555555555556;
	sb_PlayVoice(0, "Koerperfaellt", 1, 63, 127, 0, 0);
	h = d3_CreateSceneModelObject(0, *(char**) (*(char**) (e + 0x14) + 0x34) + 0x4c, rot, "ub_Blutlache");
	return d3_ApplyObjectAnimation(h, "sonstiges\\ub_Blutlache.baf", 0x12);
}
