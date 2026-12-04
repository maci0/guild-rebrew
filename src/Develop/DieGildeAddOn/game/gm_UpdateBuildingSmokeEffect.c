#include "Develop/DieGildeAddOn/game/building_record.h"
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int lpGebaeudePROT;
extern int d3_CurrentContextIndex;
extern unsigned char g_slot_table[2];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];

int __cdecl gm_GetSeason(int*);
void __cdecl d3_SelectSceneContext(int, int);
char* __cdecl d3_FindSceneObject(int, int, int, char*);
void* __cdecl evt_LoadGfxScript(char*);
void* __cdecl evt_FindScriptById(int);
char __cdecl evt_RequestScriptExit(char*);
void __cdecl d3_TransformPoint(char*, float*, float*);
int __cdecl evt_CallScriptFunction(int, int, int, int, int);

/* ADDRESS: GOLDTL 0x0052db70 */
/* ADDRESS: GOLDDE 0x00516500 */
void __cdecl gm_UpdateBuildingSmokeEffect(BUILDING_RECORD* buildingRecord)
{
	float v[4];
	char* ent;
	char* obj;
	void* found;
	int idx;
	int sel;
	int h;
	int p;
	float ft;

	sel = gm_GetSeason(&gm_GameTime);

	if (((BUILDING_PROTOTYPE *)lpGebaeudePROT)[(unsigned char) buildingRecord->type.c].category == 7 ||
	    buildingRecord->f_61.s32 == 0) {
		return;
	}
	idx = 0;
	ent = (char*) g_slot_table;
	do {
		if (*(unsigned char*) (ent + 8) > 0 && *(unsigned short*) ent != 0xffff &&
		    *(unsigned char*) (ent + 2) != 10 && *(int*) (ent + 0x16c) == (int) buildingRecord &&
		    *(unsigned char*) (ent + 0x180) == 4) {
			found = *(void**) (g_slot_table + idx * 0x21c + 0x17c);
			if (found != 0 && *(int*) ((char*) found + 0xc8) != 0) {
				break;
			}
			if (buildingRecord->f_95 != -1) {
				return;
			}
			ft = (gm_GameTimeHour & 0xffff);
			if (!(ft >= gm_BuildingOpenHours[sel])) {
				return;
			}
			if (!(ft < gm_BuildingCloseHours[sel])) {
				return;
			}
			h = d3_CurrentContextIndex; d3_SelectSceneContext(0, 1);
			obj = d3_FindSceneObject(buildingRecord->f_61.s32, 0x100, 0, "dummy_RAUCH_0");
			if (obj == 0) {
				goto unlock;
			}
			found = evt_LoadGfxScript("effekte\\Schornstein_dunkel.esc");
			if (found == 0) {
				goto unlock;
			}
			d3_TransformPoint(obj, (float*) (obj + 0x4c), v);
			if (evt_CallScriptFunction((int) found, 3, v[0], v[1], v[2]) != 0) {
				buildingRecord->f_95 = *(int*) ((char*) found + 0x100);
			}
			*(int*) ((char*) found + 0x104) = 0;
		unlock:
			d3_SelectSceneContext(h, 1);
			return;
		}
		ent += 0x21c;
		idx++;
	} while ((int) ent < (int) g_slot_table + 0x65400);
	if (buildingRecord->f_95 != -1) {
		p = evt_FindScriptById(buildingRecord->f_95);
		if (p != 0) {
			evt_RequestScriptExit((char*) p);
		}
		buildingRecord->f_95 = -1;
	}
}
