#include <stdio.h>
#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
extern int nt_ClientSocket;
extern int gm_NextEntityId;
extern char* lpGebaeudePROT;
extern char g_7f4ca9[];
extern int g_6798d4;
extern int vfs_RootDir;
extern int d3_CurrentContextIndex;
extern int d3_ActiveCamera;
extern int g_773dd8;
extern unsigned char d3_CurrentSeason;
extern unsigned char gm_ActiveTownIndex;
extern unsigned int d3_ActiveScene;
extern int g_774728;
extern float g_6a2bec;
extern float d3_UnitAxisVectors[3];
extern char g_67f0ac[];
extern char g_7e1ae0[];
typedef struct {
 unsigned char kind; char name; char unknown002[0x245];
 unsigned char level, max_level; char unknown249[4];
} BUILDING_UPGRADE_PROTO;

BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl ReportClientMessage(const char*);
void __cdecl gm_SetBuildingWorkerLimits(unsigned char*);
void __cdecl gm_InitBuildingStartingGoods(unsigned char*);
void __cdecl gv_UpgradeField(unsigned char*);
int __cdecl vfs_ResolvePath(char*, int, int, char*);
void __cdecl d3_SelectSceneContext(int, int);
int __cdecl d3_TransformPoint(char*, char*, int*);
int __cdecl d3_LoadObjectFile(char*, int, int);
void __cdecl d3_TransformDirection(char*, float*, float*);
float __cdecl d3_SignedPlanarAngle(float*, float*);
void __cdecl d3_SetNodePosition(char*, int*);
void __cdecl d3_SetObjectRotation(char*, int*);
void __cdecl d3_SetObjectGroundPosition(int, void*);
void __cdecl d3_RemoveSubTreeFromCellTree(int, int);
void __cdecl d3_DestroyObject(int);
char __cdecl d3_ComputeObjectBoundingSphere(char*, char*, float*, float*);
EVT_SCRIPT_RECORD* __cdecl evt_LoadGfxScript(int);
void __cdecl evt_CallScriptFunction(char*, int, ...);
void __cdecl d3_BindEntitySceneObject(int, void*, int);
void __cdecl d3_CreateEntityFlagPennant(void*);
int __cdecl gm_GetSeason(char*);
void __cdecl d3_ApplySeasonTextureSet(int);
char __cdecl d3_TraverseSceneObjects(char*, char*, unsigned int, void (__cdecl*)(char*));
void __cdecl d3_VisitSceneObjects(int, int, int, int, void*);
void* __cdecl evt_FindScriptById(int);
int __cdecl evt_RequestScriptExit(int);
void __cdecl gm_UpdateBuildingSmokeEffect(char*);
void __cdecl gm_RefreshLocalMarketStock(int);

/* Raw addresses per edition; GOLDDE values from the pushes in its native body. */
#if defined(REBREW_GOLDDE)
#define UPG_FMT_VARIANT 0x629710
#define UPG_GFX_SCRIPT 0x635878
#define UPG_GAME_TIME 0x79cca0
#define UPG_SEASON_VISIT 0x4ff7f0
#define UPG_SCENE_VISIT 0x43dab0
#else
#define UPG_FMT_VARIANT 0x67f0c0
#define UPG_GFX_SCRIPT 0x68b228
#define UPG_GAME_TIME 0x7f4c00
#define UPG_SEASON_VISIT 0x514d80
#define UPG_SCENE_VISIT 0x445d20
#endif

/* ADDRESS: GOLDTL 0x004cb7f0 */
/* ADDRESS: GOLDDE 0x004b8fd0 */
int __cdecl cm_ExGebUpgrade(char* upgradeCmd, char* replyData)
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
	rec = &((BUILDING_UPGRADE_PROTO*)lpGebaeudePROT)[upgradeBuilding->type.u8];
	if (rec->level >= rec->max_level) {
		ReportClientMessage("cm_ExSetGebUpgrade(): already highest level");
		return 1;
	}
	upgradeBuilding->type.u8 = (unsigned char) (upgradeBuilding->type.u8 + 1);
	upgradeBuilding->f_5c.u8 = (unsigned char) ((100 - (int) (signed char) upgradeBuilding->f_5c.u8) / 2 + (signed char) upgradeBuilding->f_5c.u8);
	gm_SetBuildingWorkerLimits((unsigned char *) upgradeBuilding);
	gm_InitBuildingStartingGoods((unsigned char *) upgradeBuilding);
	if (rec->kind == 0x1d) {
		gv_UpgradeField((unsigned char *) upgradeBuilding);
	}
	*(int*)name = g_6798d4;
	strcat(name, &((BUILDING_UPGRADE_PROTO*)lpGebaeudePROT)[upgradeBuilding->type.u8].name);
	_strupr(name + 2);
	i = 0;
	for (;;) {
		if (rec->kind == 0x21) {
			if (*(char*) (g_7f4ca9 + (upgradeBuilding->slot_index.u16) * 0x21c) == 1) {
				sprintf(path, "%sgebaeude/*%s_A.ogr", g_7e1ae0, name);
			} else {
				sprintf(path, "%sgebaeude/*%s_B.ogr", g_7e1ae0, name);
			}
		} else if (i != 0) {
			sprintf(path, (char*)UPG_FMT_VARIANT, g_7e1ae0, name, (int)(char)(i + '@'));
		} else {
			sprintf(path, g_67f0ac, g_7e1ae0, name);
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
	h = upgradeBuilding->f_61.s32;
	d3_TransformPoint((char*) h, (char*) (h + 0x4c), (int*) vec);
	obj = d3_LoadObjectFile(path, 0, 0);
	if (obj == 0) {
		sprintf(name, "cm_ExGebUpgrade(): Could not load 3D-Object-Group '%s'...", path);
		ReportClientMessage(name);
		goto restore;
	} else {
		float radius;

		d3_TransformDirection((char*) upgradeBuilding->f_61.s32, d3_UnitAxisVectors, direction);
		angles[0] = 0;
		angles[1] = 0;
		angles[2] = 0;
		angles[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, direction);
		d3_SetNodePosition((char*) obj, (int*) vec);
		d3_SetObjectRotation((char*) obj, (int*) angles);
		d3_SetObjectGroundPosition(obj, vec);
		if (g_773dd8 != 0) {
			d3_RemoveSubTreeFromCellTree(upgradeBuilding->f_61.s32, g_773dd8);
		}
		d3_DestroyObject(upgradeBuilding->f_61.s32);
		if (*(int*) (obj + 0x1ec) != 0 && d3_ComputeObjectBoundingSphere((char*) obj, (char*) d3_ActiveCamera, vec, &radius)) {
			res = (int)(radius * 1.8);
			h = (int) evt_LoadGfxScript(UPG_GFX_SCRIPT);
			if (h != 0) {
				evt_CallScriptFunction((char*) h, 6, (int)vec[0], (int)vec[1], (int)vec[2],
				             (int)radius, res, obj);
				*(int*) (h + 0x104) = 0;
			}
		}
		d3_BindEntitySceneObject(obj, upgradeBuilding, 2);
		d3_CreateEntityFlagPennant(upgradeBuilding);
		h = upgradeBuilding->f_61.s32;
		if (h != 0) {
			float f;

			res = gm_GetSeason((char*) UPG_GAME_TIME);
			if (res == 1) d3_CurrentSeason = (unsigned char)res;
			else if (res == 0) d3_CurrentSeason = (unsigned char)res;
			else if (res == 2) d3_CurrentSeason = (unsigned char)res;
			else if (res == 3) d3_CurrentSeason = (unsigned char)res;
			d3_ApplySeasonTextureSet(upgradeBuilding->f_61.s32);
			d3_TraverseSceneObjects((char*) d3_ActiveScene, (char*) upgradeBuilding->f_61.s32, 0x2c0, (void (__cdecl*) (char*)) UPG_SEASON_VISIT);
			f = (float) g_774728 + g_6a2bec;
			d3_VisitSceneObjects(d3_ActiveScene, upgradeBuilding->f_61.s32, 0x21e, UPG_SCENE_VISIT, &f);
			if (upgradeBuilding->f_95 != -1) {
				obj = (int) evt_FindScriptById(upgradeBuilding->f_95);
				if (obj != 0) {
					evt_RequestScriptExit(obj);
				}
				upgradeBuilding->f_95 = -1;
				gm_UpdateBuildingSmokeEffect((char*) upgradeBuilding);
			}
		}
	}
restore:
	d3_SelectSceneContext(saved, 1);
done:
	gm_RefreshLocalMarketStock(gm_ActiveTownIndex);
	if (replyData != 0) {
		replyData[0] = 2;
		replyData[1] = 0;
		*(int*) (replyData + 6) = 0;
	}
	return 0;
}
