#include <string.h>

extern char* cut_CutsceneSpectators[];

char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
void d3_TransformPoint(char*, char*, float*);
char* gm_SelectEntityHeadSet(int);
int cut_RandMod(int);
#include "Develop/DieGildeAddOn/game/ch_motion.h"
void ch_SetToDummy(char*, char*);

/* ADDRESS: GOLDTL 0x004da2b0 */
char* cut_SpawnCutsceneSpectator(unsigned short* entity, char* prefix, int idx)
{
	float pos[4];
	char name[0x80];
	char* w;
	char* r;
	char* o;
	int k;

	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	pos[3] = 0.0f;
	sprintf(name, "%s_%02i", prefix, idx + 1);
	w = d3_FindSceneObject(0, 0x100, 0, name);
	if (w == 0) {
		goto fail;
	}
	d3_TransformPoint(w, w + 0x4c, pos);
	r = gm_SelectEntityHeadSet(*entity);
	if (r == 0) {
		k = cut_RandMod(3);
		if (k == 1) {
			strcpy(name, "buerger_MANN");
		}
		else if (k == 2) {
			strcpy(name, "buerger2_MANN");
		}
		else {
			strcpy(name, "handwerker3_MANN");
		}
	}
	else {
		strcpy(name, r + 4);
	}
	o = cut_CreateCharacterAtPosition(name, pos);
	cut_CutsceneSpectators[idx] = o;
	if (o != 0) {
		ch_SetToDummy(o, w);
		sprintf(name, "sp_%i", *(int*) (entity + 2));
		strcpy(*(char**) (o + 0x34), name);
		strcpy(o + 8, name);
		return o;
	}
fail:
	return 0;
}
