#include "sonnenstrahlen.h"

#include "Develop/Units/d3/d3_object.h"

extern volatile int gm_GameTicks;
int SonnenstrahlenAktiv = 0;
int SonnenstrahlenStartZeit = 0xffffffff;
int SonnenstrahlenPhase = 0;
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
char* d3_CreateSceneModelObject(char*, float*, float*, char*);
/* ADDRESS: GOLDDETL 0x004164d0 */
/* ADDRESS: GOLDDE 0x00417150 */
void StopSonnenstrahlen(char* objekt, int phase)
{
	SonnenstrahlenAktiv = -1;
	SonnenstrahlenStartZeit = gm_GameTicks;
	SonnenstrahlenPhase = phase;
}

#include "../../Units/d3/d3_camera.h"
char* SonnenstrahlenObjekt = 0;

/* ADDRESS: GOLDDETL 0x004164f0 */
/* ADDRESS: GOLDDE 0x00417170 */
void StartSonnenstrahlen(char* unused)
{
	int value;
	value = gm_GameTicks;
	SonnenstrahlenAktiv = 1;
	SonnenstrahlenStartZeit = value;
	SonnenstrahlenPhase = 0;
}

/* ADDRESS: GOLDDETL 0x00416510 */
/* ADDRESS: GOLDDE 0x00417190 */
char* CreateSonnenstrahlen(void)
{
	float rotation[3];
	float position[4];
	char* licht;
	float value;

	licht = d3_FindSceneObject(0, 8, 0, "pLicht");
	rotation[0] = 0.0f;
	value = *(float*) (licht + 0x88);
	rotation[2] = 0.0f;
	rotation[1] = value;
	value = *(float*) (d3_ActiveCamera + 0x4c);
	position[0] = value;
	value = *(float*) (d3_ActiveCamera + 0x50);
	position[1] = value;
	value = *(float*) (d3_ActiveCamera + 0x54);
	position[2] = value;
	SonnenstrahlenObjekt = d3_CreateSceneModelObject(0, position, rotation, "sonnenstrahlen");
#ifdef REBREW_GOLD
	SonnenstrahlenObjekt[0x212] |= 0x0c;
	SonnenstrahlenObjekt[0x211] &= ~2;
#else
	SonnenstrahlenObjekt[0x216] |= 3;
	SonnenstrahlenObjekt[0x214] &= 0x7f;
#endif
	((D3_OBJECT*) SonnenstrahlenObjekt)->scene_kind = 5;
	((D3_OBJECT*) SonnenstrahlenObjekt)->pick_mask = 1;
#ifdef REBREW_GOLD
	SonnenstrahlenObjekt[0x213] &= ~4;
#else
	SonnenstrahlenObjekt[0x217] &= ~1;
#endif
	StartSonnenstrahlen(SonnenstrahlenObjekt);
	d3_UpdateSunRays(SonnenstrahlenObjekt);
	return SonnenstrahlenObjekt;
}
