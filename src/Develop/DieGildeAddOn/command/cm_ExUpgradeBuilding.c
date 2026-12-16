#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/net/net.h"

#include <stdio.h>
#include <string.h>
extern int gm_NextEntityId;
extern int d3_CurrentContextIndex;
extern int d3_ActiveCamera;
extern unsigned char gm_ActiveTownIndex;
extern unsigned int d3_ActiveScene;
extern float d3_UnitAxisVectors[3];
extern char* lpGebaeudePROT;
extern char str_Effekte_geb_upgrade_esc[24];
extern char str_sgebaeude_s_c_ogr[22];
extern char str_sgebaeude_s_ogr[19];
extern int str_gb_prefix;
extern int vfs_RootDir;
extern int d3_SceneCellTree;
extern unsigned char d3_CurrentSeason;
extern int d3_DaylightPhaseIndex;
extern float d3_DaylightPhaseFraction;
extern int gm_CurrentYear;
extern unsigned char g_slot_table[];
extern char d3_GroupsPath[];
typedef struct {
	unsigned char kind;
	char name;
	char unknown002[0x245];
	unsigned char level, max_level;
	char unknown249[4];
} BUILDING_UPGRADE_PROTO;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
void ReportClientMessage(const char*);
void gm_SetBuildingWorkerLimits(unsigned char*);
void gm_InitBuildingStartingGoods(unsigned char*);
void gv_UpgradeField(unsigned char*);
int vfs_ResolvePath(char*, int, int, char*);
void d3_SelectSceneContext(int, int);
int d3_TransformPoint(char*, char*, int*);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_TransformDirection(char*, float*, float*);
float d3_SignedPlanarAngle(float*, float*);
void d3_SetNodePosition(char*, int*);
void d3_SetObjectRotation(char*, int*);
void d3_RemoveSubTreeFromCellTree(int, int);
char d3_CalcObjectBoundingSphere(char*, char*, float*, float*);
EVT_SCRIPT_RECORD* evt_LoadGfxScript(int);
void evt_CallScriptFunction(char*, int, ...);
void d3_CreateEntityFlagPennant(void*);
void gm_UpdateBuildingSmokeEffect(char*);
int gm_GetSeason(char*);
void d3_ApplySeasonTextureSet(int);
char d3_VisitSceneNodes(char*, char*, unsigned int, void (*)(char*));
char d3_VisitSceneObjectsUntilStopped(
	char* scene,
	char* node,
	unsigned int flags,
	char (*callback)(char*, void*),
	void* context
);
void* evt_FindScriptById(int);
int evt_RequestScriptExit(int);
void gm_ObjectsAvailble(int);

/* Inferred command name; Gold additionally inflates and relights the replacement object. */
void d3_InflateObject(char*);
void d3_UpdateObjectHierarchyLighting(char*);

/* ADDRESS: GOLD 0x004cac40 */
int cm_ExUpgradeBuilding(char* upgradeCmd, char* replyData)
{
	BUILDING_RECORD* upgradeBuilding;
	BUILDING_UPGRADE_PROTO* rec;
	char name[0x80];
	char path[0x104];
	char tmp[256];
	float vec[4];
	float direction[3];
	float angles[3];
	int saved;
	int h;
	int obj;
	int i;
	int res;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (upgradeCmd + 0x14);
	}
	upgradeBuilding = gm_StartFilteredEntitySearch(1, 1, *(int*) (upgradeCmd + 0x10));
	if (upgradeBuilding == 0) {
		return 1;
	}
	rec = &((BUILDING_UPGRADE_PROTO*) lpGebaeudePROT)[upgradeBuilding->type.u8];
	if (rec->level >= rec->max_level) {
		ReportClientMessage("cm_ExSetGebUpgrade(): already highest level");
		return 1;
	}
	upgradeBuilding->type.u8 = (upgradeBuilding->type.u8 + 1);
	upgradeBuilding->condition_percent.u8 =
		((100 - (int) (signed char) upgradeBuilding->condition_percent.u8) / 2 +
		 (signed char) upgradeBuilding->condition_percent.u8);
	gm_SetBuildingWorkerLimits((unsigned char*) upgradeBuilding);
	gm_InitBuildingStartingGoods((unsigned char*) upgradeBuilding);
	if (rec->kind == 0x1d) {
		gv_UpgradeField((unsigned char*) upgradeBuilding);
	}
	*(int*) name = str_gb_prefix;
	strcat(name, &((BUILDING_UPGRADE_PROTO*) lpGebaeudePROT)[upgradeBuilding->type.u8].name);
	_strupr(name + 2);
	i = 0;
	for (;;) {
		if (rec->kind == 0x21) {
			if (*(g_slot_table + 9 + (upgradeBuilding->slot_index.u16) * 0x21c) == 1) {
				sprintf(path, "%sgebaeude/*%s_A.ogr", d3_GroupsPath, name);
			}
			else {
				sprintf(path, "%sgebaeude/*%s_B.ogr", d3_GroupsPath, name);
			}
		}
		else if (i != 0) {
			sprintf(path, str_sgebaeude_s_c_ogr, d3_GroupsPath, name, (int) (char) (i + '@'));
		}
		else {
			sprintf(path, str_sgebaeude_s_ogr, d3_GroupsPath, name);
		}
		if (vfs_ResolvePath(path, vfs_RootDir, vfs_RootDir, tmp) != 0) {
			break;
		}
		i++;
		if (i >= 4) {
			goto done;
		}
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	h = upgradeBuilding->scene_object.s32;
	d3_TransformPoint((char*) h, (char*) (h + 0x4c), (int*) vec);
	obj = ((int (*)(char*, int, int)) d3_LoadObjectFile)(path, 0, 0);
	if (obj == 0) {
		sprintf(name, "cm_ExGebUpgrade(): Could not load 3D-Object-Group '%s'...", path);
		ReportClientMessage(name);
		goto restore;
	}
	else {
		float radius;

		d3_TransformDirection((char*) upgradeBuilding->scene_object.s32, d3_UnitAxisVectors, direction);
		angles[0] = 0;
		angles[1] = 0;
		angles[2] = 0;
		angles[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, direction);
		d3_SetNodePosition((char*) obj, (int*) vec);
		d3_SetObjectRotation((char*) obj, (int*) angles);
		d3_SetObjectGroundPosition((char*) obj, vec);
		if (d3_SceneCellTree != 0) {
			d3_RemoveSubTreeFromCellTree(upgradeBuilding->scene_object.s32, d3_SceneCellTree);
		}
		d3_DestroyObject((D3_OBJECT*) upgradeBuilding->scene_object.p);
		if (*(int*) (obj + 0x1cc) == 0) {
			d3_InflateObject((char*) obj);
		}
		if (*(int*) (obj + 0x1ec) != 0 &&
			d3_CalcObjectBoundingSphere((char*) obj, (char*) d3_ActiveCamera, vec, &radius)) {
			res = (radius * 1.8);
			h = (int) evt_LoadGfxScript((int) str_Effekte_geb_upgrade_esc);
			if (h != 0) {
				evt_CallScriptFunction((char*) h, 6, (int) vec[0], (int) vec[1], (int) vec[2], (int) radius, res, obj);
				*(int*) (h + 0x104) = 0;
			}
		}
		d3_BindEntitySceneObject((char*) obj, (unsigned char*) upgradeBuilding, 2);
		d3_CreateEntityFlagPennant(upgradeBuilding);
		h = upgradeBuilding->scene_object.s32;
		if (h != 0) {
			float f;

			res = gm_GetSeason((char*) &gm_CurrentYear);
			if (res ==
				1) { /* NOLINT(bugprone-branch-clone): The native comparison chain preserves the measured extent. */
				d3_CurrentSeason = res;
			}
			else if (res == 0) {
				d3_CurrentSeason = res;
			}
			else if (res == 2) {
				d3_CurrentSeason = res;
			}
			else if (res == 3) {
				d3_CurrentSeason = res;
			}
			d3_ApplySeasonTextureSet(upgradeBuilding->scene_object.s32);
			d3_VisitSceneNodes(
				(char*) d3_ActiveScene,
				(char*) upgradeBuilding->scene_object.s32,
				0x2c0,
				(void (*)(char*)) d3_ReparentFackelLights
			);
			f = (float) d3_DaylightPhaseIndex + d3_DaylightPhaseFraction;
			d3_VisitSceneObjectsUntilStopped(
				(char*) d3_ActiveScene,
				upgradeBuilding->scene_object.p,
				0x21e,
				(char (*)(char*, void*)) d3_InterpolateObjectSlotCallback,
				&f
			);
			d3_UpdateObjectHierarchyLighting((char*) upgradeBuilding->scene_object.s32);
			if (upgradeBuilding->smoke_script_id != -1) {
				obj = (int) evt_FindScriptById(upgradeBuilding->smoke_script_id);
				if (obj != 0) {
					evt_RequestScriptExit(obj);
				}
				upgradeBuilding->smoke_script_id = -1;
				gm_UpdateBuildingSmokeEffect((char*) upgradeBuilding);
			}
		}
	}
restore:
	d3_SelectSceneContext(saved, 1);
done:
	gm_ObjectsAvailble(gm_ActiveTownIndex);
	if (replyData != 0) {
		replyData[0] = 2;
		replyData[1] = 0;
		*(int*) (replyData + 6) = 0;
	}
	return 0;
}
