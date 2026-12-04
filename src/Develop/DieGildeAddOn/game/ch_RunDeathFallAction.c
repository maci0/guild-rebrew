#include "Develop/DieGildeAddOn/game/game_data.h"
extern double dbl_inv_180;
extern char str_ub_Blutlache[];
extern char str_sonstiges_ub_Blutlache_baf[];
extern char str_Koerperfaellt[];

unsigned int __cdecl cut_RandMod(int n);
int __cdecl sb_PlayVoice(int, char*, int, int, int, int, int);
int __cdecl d3_CreateSceneModelObject(int, char*, float*, char*);
int __cdecl d3_ApplyObjectAnimation(int, char*, int);

/* ADDRESS: GOLDTL 0x004d4700 */
/* ADDRESS: GOLDDE 0x004c1650 */
int __cdecl ch_RunDeathFallAction(char* e)
{
	float rot[3];
	int h;

	rot[0] = 0.0f;
	rot[1] = 0.0f;
	rot[2] = 0.0f;
	rot[1] = cut_RandMod(0x168) * flt_pi * dbl_inv_180;
	sb_PlayVoice(0, str_Koerperfaellt, 1, 63, 127, 0, 0);
	h = d3_CreateSceneModelObject(0, *(char**) (*(char**) (e + 0x14) + 0x34) + 0x4c, rot, str_ub_Blutlache);
	return d3_ApplyObjectAnimation(h, str_sonstiges_ub_Blutlache_baf, 0x12);
}
