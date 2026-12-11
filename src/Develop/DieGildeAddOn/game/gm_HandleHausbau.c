#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "game_data.h"
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
extern char d3_CurrentSeason;
extern char* d3snd_SystemSampleBank;
#pragma pack(push, 1)
typedef struct {
	unsigned char unknown00[0x243];
	unsigned int period;
	unsigned char unknown247[6];
} Building5744c0;
#pragma pack(pop)
extern char* gm_CityEntity;
char d3_ComputeObjectBoundingSphere(int, int, void*, void*);
int d3_ObjectNoopStub(int);
int sb_PlayVoice(int, int, int, int, int, int, int);
int evt_FindScriptById(int);
int evt_LoadGfxScript(char*);
void evt_CallScriptFunction(int, int, ...);
int evt_RequestScriptExit(int);
void evt_RunGfxScript(int);
void d3_VisitSceneObjects(int, int, int, int, void*);
char d3_DestroyObject(int);
void d3_SetSubtreeVisible(int, int);
void d3_SelectSceneContext(int, int);
void d3_RemoveSubTreeFromCellTree(int, int);
void d3_PopulateQuadtreeNode(int, int);
void d3_TransformPoint(char*, char*, float*);
void rd_ConnectBuildingToSupermap(int, int);
int cm_GetCommandStatus(int);
int cm_GetCommandResult(int);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
int cm_RequestAllocRaum(unsigned char, int, int, int);
int cm_RequestMoveCredits(int, int, char, int);
void cm_RequestChangeAttribute();
void cm_RequestChangeBits(int, int, int, int, int);
int cm_SendSetHE(int, char*);
void cm_RequestSysMessage(int, void*);
void cm_RequestDestroyBuilding(int);
void sim_PriorityUpdate(void*, int);
void gm_AddTime(void*, int, int, int);
int gm_CompareGameTime(int*, int*);
int gm_GetSeason(int);
void gm_ResolveEntityById(void*, int, int, int);
int gm_GetEntityTableEntry(int);
int gm_DebitCityTreasury(int);
int d3_BindEntitySceneObject(int, void*, int);
void d3_ApplySeasonTextureSet(int);
void d3_CreateEntityFlagPennant(void*);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void he_FreeAction(int);
void d3_UpdateBuildStageMeshes(int);
int d3_CountBuildStageMeshes();
int he_CreateGebaeudeSceneModel(void*, void*, void*, void*, void*);
void d3_ReleaseUnusedSceneObjects();
int lc_GetGebaeudeBauplatz(void*, int);
int gm_LookupEntityRecordById(int);
int io_FormatTextBuffer(char*, int, ...);
int __ftol(void);
int sprintf(char*, char*, ...);
#include "Develop/DieGildeAddOn/game/entity_record.h"
double sqrt(double);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x55a440: addresses read from its body (D18) */
#define ADDR_68149C 0x685500
#elif defined(REBREW_GOLD)
#define ADDR_68149C 0x602834
extern unsigned char* lpGebaeudeINST;
#else
#define ADDR_68149C 0x68149c
#endif
#if defined(REBREW_GOLDDE)
#define HAUSBAU_VISITOR 0x57da80
#define HAUSBAU_SCRIPT_A 0x6a7dd4
#define HAUSBAU_CALLBACK 0x559d10
#define HAUSBAU_FORMAT 0x6a7d60
#define HAUSBAU_SCRIPT_B 0x6a7db8
#define HAUSBAU_SCRIPT_C 0x6a7da0
#define HAUSBAU_MESSAGE 0x6a7d8c
#define HAUSBAU_VOICE 0x6a7d7c
#define HAUSBAU_FINAL 0x6a7d68
#elif defined(REBREW_GOLD)
#define HAUSBAU_VISITOR 0x58fa00
#define HAUSBAU_SCRIPT_A 0x628d84
#define HAUSBAU_CALLBACK 0x56b9a0
#define HAUSBAU_FORMAT 0x628d10
#define HAUSBAU_SCRIPT_B 0x628d68
#define HAUSBAU_SCRIPT_C 0x628d50
#define HAUSBAU_MESSAGE 0x628d3c
#define HAUSBAU_VOICE 0x628d2c
#define HAUSBAU_FINAL 0x628d18
#else
#define HAUSBAU_VISITOR 0x5982d0
#define HAUSBAU_SCRIPT_A 0x6a7dd4
#define HAUSBAU_CALLBACK 0x573d90
#define HAUSBAU_FORMAT 0x6a7d60
#define HAUSBAU_SCRIPT_B 0x6a7db8
#define HAUSBAU_SCRIPT_C 0x6a7da0
#define HAUSBAU_MESSAGE 0x6a7d8c
#define HAUSBAU_VOICE 0x6a7d7c
#define HAUSBAU_FINAL 0x6a7d68
#endif
/* ADDRESS: GOLDTL 0x005744c0 */
/* ADDRESS: GOLDDE 0x0055a440 */
void gm_HandleHausbau(char* a0)
{
	int buildAction;
	int v8;
	unsigned char v9;
	int v11;
	int v13;
	int v24;
	int v31;
	int v27;
	unsigned char* v14;
	int savedContext;
	float v29;
	float v21;
	unsigned char* v15;
	float v17[4];
	char v20[14];
	int v36;
	char v16[0x54];
	int v18[33];
	char v19[128];
	char messageText[0x200];

	buildAction = (int) a0;
	savedContext = d3_CurrentContextIndex;
	v15 = 0;
	if (((HE_ACTION_RECORD*) buildAction)->f_84 != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_84)) {
		return;
	}
	((HE_ACTION_RECORD*) buildAction)->f_84 = -1;
	v8 = ((HE_ACTION_RECORD*) buildAction)->f_70 + 2;
	switch (v8) {
	case 2:
		if (gm_CompareGameTime((void*) (buildAction + 0x52), (void*) &gm_GameTime) > 0 ||
			!(((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2)) {
			break;
		}
		if (((HE_ACTION_RECORD*) buildAction)->f_ac.s32 != *(int*) ((int) gm_CityEntity + 4)) {
			v8 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) buildAction)->f_ac.s32);
			if (v8) {
				((HE_ACTION_RECORD*) buildAction)->f_cc.s32 = cm_RequestMoveCredits(
					-1,
					((HE_ACTION_RECORD*) buildAction)->f_ac.s32,
					(v8 & 0xffffff00) | gm_ActiveTownIndex,
					((HE_ACTION_RECORD*) buildAction)->f_b4.s32
				);
				v8 = gm_GetEntityTableEntry(v8);
				if (v8) {
					*(int*) (v8 + 0x54) = *(int*) (v8 + 0x54) + ((HE_ACTION_RECORD*) buildAction)->f_b4.s32;
				}
			}
			else {
			LfailB:
				((HE_ACTION_RECORD*) buildAction)->f_84 = cm_SendSetHE(-1, (void*) buildAction);
				return;
			}
		}
		else {
			((HE_ACTION_RECORD*) buildAction)->f_cc.s32 =
				gm_DebitCityTreasury(((HE_ACTION_RECORD*) buildAction)->f_b4.s32);
		}
		((HE_ACTION_RECORD*) buildAction)->f_84 =
			cm_SendSetHE(((HE_ACTION_RECORD*) buildAction)->f_70 + 1, (void*) buildAction);
		return;

	case 3:
		((HE_ACTION_RECORD*) buildAction)->f_84 = -1;
		if (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 4) {
			break;
		}
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32)) {
			break;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32) == 2) {
			((HE_ACTION_RECORD*) buildAction)->f_84 = cm_SendSetHE(-1, (void*) buildAction);
			return;
		}
		((HE_ACTION_RECORD*) buildAction)->f_84 =
			cm_SendSetHE(((HE_ACTION_RECORD*) buildAction)->f_70 + 1, (void*) buildAction);
		return;

	case 4:
		if (!(((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2)) {
			break;
		}
		v13 = cm_RequestAllocRaum(
			(v8 & 0xffffff00) | *(unsigned char*) (buildAction + 0xb0),
			((HE_ACTION_RECORD*) buildAction)->f_ac.s32,
			0,
			1
		);
		((HE_ACTION_RECORD*) buildAction)->f_cc.s32 = v13;
		((HE_ACTION_RECORD*) buildAction)->f_84 =
			cm_SendSetHE(((HE_ACTION_RECORD*) buildAction)->f_70 + 1, (void*) buildAction);
		return;

	case 5:
		((HE_ACTION_RECORD*) buildAction)->f_84 = -1;
		if (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 4) {
			break;
		}
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32)) {
			break;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32) == 2) {
			goto LfailB;
		}
		v15 = (unsigned char*) cm_GetCommandResult(((HE_ACTION_RECORD*) buildAction)->f_cc.s32);
		if (v15) {
			((HE_ACTION_RECORD*) buildAction)->f_b8 = ((BUILDING_RECORD*) v15)->entity_id.s32;
			((HE_ACTION_RECORD*) buildAction)->f_10 = ((BUILDING_RECORD*) v15)->entity_id.s32;
		}
		else {
			((HE_ACTION_RECORD*) buildAction)->f_84 = cm_SendSetHE(-1, (void*) buildAction);
			return;
		}
		((HE_ACTION_RECORD*) buildAction)->f_84 =
			cm_SendSetHE(((HE_ACTION_RECORD*) buildAction)->f_70 + 1, (void*) buildAction);
		return;

	case 6:
		((HE_ACTION_RECORD*) buildAction)->f_84 = -1;
		gm_ResolveEntityById(&v15, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		if (!v15) {
			((HE_ACTION_RECORD*) buildAction)->f_70 = -1;
			return;
		}
		v8 = he_CreateGebaeudeSceneModel(
			(void*) (buildAction + 0xe4),
			(void*) (buildAction + 0xd4),
			v15,
			(void*) (buildAction + 0xf0),
			(void*) buildAction
		);
		if (!v8) {
			((HE_ACTION_RECORD*) buildAction)->f_84 = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		d3_BindEntitySceneObject(((BUILDING_RECORD*) v15)->f_61.s32, v15, 2);
		v8 = *v15;
		v27 = (int) &((Building5744c0*) lpGebaeudePROT)[v8];
		if (gm_AllEntitiesControllable) {
			((HE_ACTION_RECORD*) buildAction)->f_c4.s32 = d3_CountBuildStageMeshes(buildAction);
			((HE_ACTION_RECORD*) buildAction)->f_c0 = 10;
		}
		else {
			v11 = d3_CountBuildStageMeshes(buildAction);
			((HE_ACTION_RECORD*) buildAction)->f_c4.s32 = v11;
			((HE_ACTION_RECORD*) buildAction)->f_c0 = ((Building5744c0*) v27)->period * 0x3fc / v11;
		}
		((HE_ACTION_RECORD*) buildAction)->f_c8.s32 = 0;
		gm_AddTime((void*) (buildAction + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) buildAction)->f_70 = ((HE_ACTION_RECORD*) buildAction)->f_70 + 1;
		return;

	case 7:
		((HE_ACTION_RECORD*) buildAction)->f_84 = -1;
		d3_SelectSceneContext(0, 1);
		gm_ResolveEntityById(&v15, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		if (!v15 || !lc_GetGebaeudeBauplatz(v16, (int) v15)) {
			((HE_ACTION_RECORD*) buildAction)->f_84 = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		v13 = 0;
		v21 = 1e+35f;
		v29 = 0.0f;
		v11 = 0;
		do {
			v14 = (unsigned char*) (v11 + (int) lpGebaeudeINST);
			if (v14 != v15 && *v14 && (v24 = *(int*) (v14 + 0x61)) != 0) {
				d3_TransformPoint((char*) v24, (char*) (v24 + 0x4c), v17);
				v17[0] = v17[0] - *(float*) (v16 + 0x40);
				v17[1] = v17[1] - *(float*) (v16 + 0x44);
				v17[2] = v17[2] - *(float*) (v16 + 0x48);
				v29 = sqrt(v17[2] * v17[2] + v17[1] * v17[1] + v17[0] * v17[0]);
				if (v29 < v21 &&
					d3_FindSceneObject(*(int*) (v11 + (int) lpGebaeudeINST + 0x61), 0x100, 0, ADDR_68149C)) {
					v13 = v11 + (int) lpGebaeudeINST;
					v21 = v29;
				}
			}
			v11 += 0xa9;
		} while (v11 < 0xa900);
		if (!v13) {
			((HE_ACTION_RECORD*) buildAction)->f_84 = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		for (v11 = 0; v11 < 33; v11++) {
			v18[v11] = 0;
		}
		d3_VisitSceneObjects(d3_ActiveScene, *(int*) (v16 + 0x50), 0x2c0, HAUSBAU_VISITOR, v18);
		((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0] = 0;
		v21 = 0.0f;
		if (v18[32] > 0) {
			v11 = 0;
			do {
				v8 = v18[v11];
				v14 = (unsigned char*) d3_FindSceneObject(*(int*) (v13 + 0x61), 0x100, 0, ADDR_68149C);
				if (v8 && *(int*) (v8 + 0x218) != 1 && v14) {
					v24 = evt_LoadGfxScript((char*) HAUSBAU_SCRIPT_A);
					if (v24) {
						evt_CallScriptFunction(v24, 4, v14, v8, HAUSBAU_CALLBACK, buildAction);
						*(int*) (v24 + 0x104) = 0;
						*(int*) (v24 + 0xc8c) = 1;
						evt_RunGfxScript(v24);
					}
					((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0] = ((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0] + 1;
				}
				v11 += 1;
			} while (v11 < v18[32]);
		}
		*(pos14_7f4c00*) (buildAction + 0x52) = gm_GameTime;
		gm_AddTime((void*) (buildAction + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) buildAction)->f_70 = ((HE_ACTION_RECORD*) buildAction)->f_70 + 1;
		d3_SelectSceneContext(savedContext, 1);
		return;

	case 8:
		((HE_ACTION_RECORD*) buildAction)->f_84 = -1;
		gm_AddTime((void*) (buildAction + 0x52), 0, 0x14, 0);
		if (((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0]) {
			break;
		}
		d3_SelectSceneContext(0, 1);
		gm_ResolveEntityById(&v15, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		if (!lc_GetGebaeudeBauplatz(v16, (int) v15)) {
			((HE_ACTION_RECORD*) buildAction)->f_84 = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		for (v11 = 0; v11 < 33; v11++) {
			v18[v11] = 0;
		}
		d3_VisitSceneObjects(d3_ActiveScene, *(int*) (v16 + 0x50), 0x2c0, HAUSBAU_VISITOR, v18);
		for (v11 = 0; v11 < v18[32]; v11++) {
			if (d3_SceneCellTree) {
				d3_RemoveSubTreeFromCellTree(v18[v11], d3_SceneCellTree);
			}
			d3_DestroyObject(v18[v11]);
		}
		((HE_ACTION_RECORD*) buildAction)->f_60 = gm_GameTime.a;
		*(int*) (buildAction + 0x64) = gm_GameTime.b;
		*(int*) (buildAction + 0x68) = gm_GameTime.c;
		((HE_ACTION_RECORD*) buildAction)->f_6c = gm_GameTime.d;
		((HE_ACTION_RECORD*) buildAction)->f_52 = gm_GameTime.a;
		*(int*) (buildAction + 0x56) = gm_GameTime.b;
		*(int*) (buildAction + 0x5a) = gm_GameTime.c;
		((HE_ACTION_RECORD*) buildAction)->f_5e.u16 = gm_GameTime.d;
		gm_AddTime((void*) (buildAction + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) buildAction)->f_70 = ((HE_ACTION_RECORD*) buildAction)->f_70 + 1;
		((HE_ACTION_RECORD*) buildAction)->f_b4.s32 = 0;
		d3_SelectSceneContext(savedContext, 1);
		return;

	case 9:
		v8 = gm_CalcWorkMinutesBetween((void*) (buildAction + 0x60), (void*) &gm_GameTime);
		v36 = v8 + ((HE_ACTION_RECORD*) buildAction)->f_b4.s32;
		if (v36 < ((HE_ACTION_RECORD*) buildAction)->f_c0) {
			gm_AddTime((void*) (buildAction + 0x52), 0, 0x1e, 0);
			return;
		}
		((HE_ACTION_RECORD*) buildAction)->f_60 = ((HE_ACTION_RECORD*) buildAction)->f_52;
		*(int*) (buildAction + 0x64) = *(int*) (buildAction + 0x56);
		*(int*) (buildAction + 0x68) = *(int*) (buildAction + 0x5a);
		((HE_ACTION_RECORD*) buildAction)->f_6c = ((HE_ACTION_RECORD*) buildAction)->f_5e.u16;
		if (!v15) {
			gm_ResolveEntityById(&v15, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		}
		if (((HE_ACTION_RECORD*) buildAction)->f_bc == -1 && ((HE_ACTION_RECORD*) buildAction)->f_c8.s32 >= 2) {
			d3_SelectSceneContext(0, 1);
			sprintf(v19, (char*) HAUSBAU_FORMAT, ((HE_ACTION_RECORD*) buildAction)->serial);
			v8 = d3_FindSceneObject(0, 0x1c0, 0, v19);
			d3_TransformPoint((char*) v8, (char*) (v8 + 0x4c), (float*) v20);
			v21 = 1e+35f;
			v13 = 0;
			v11 = 0;
			do {
				v14 = (unsigned char*) (v11 + (int) lpGebaeudeINST);
				if (v14 != v15 && *v14 && (v24 = *(int*) (v14 + 0x61)) != 0) {
					d3_TransformPoint((char*) v24, (char*) (v24 + 0x4c), v17);
					v17[0] = v17[0] - *(float*) (v20 + 0);
					v17[1] = v17[1] - *(float*) (v20 + 4);
					v17[2] = v17[2] - *(float*) (v20 + 8);
					v29 = sqrt(v17[2] * v17[2] + v17[1] * v17[1] + v17[0] * v17[0]);
					if (v29 < v21 &&
						(v24 = d3_FindSceneObject(*(int*) (v11 + (int) lpGebaeudeINST + 0x61), 0x100, 0, ADDR_68149C)
						) != 0) {
						v21 = v29;
						v13 = v24;
					}
				}
				v11 += 0xa9;
			} while (v11 < 0xa900);
			if (v13 && v8 && (v24 = evt_LoadGfxScript((char*) HAUSBAU_SCRIPT_B)) != 0) {
				evt_CallScriptFunction(v24, 3, v8, v13, 2);
				*(int*) (v24 + 0xc8c) = 1;
				*(int*) (v24 + 0x104) = 0;
				((HE_ACTION_RECORD*) buildAction)->f_bc = *(int*) (v24 + 0x100);
				evt_RunGfxScript(v24);
			}
			d3_SelectSceneContext(savedContext, 1);
		}
		v11 = ((HE_ACTION_RECORD*) buildAction)->f_c0;
		((HE_ACTION_RECORD*) buildAction)->f_c8.s32 = ((HE_ACTION_RECORD*) buildAction)->f_c8.s32 + v36 / v11;
		((HE_ACTION_RECORD*) buildAction)->f_b4.s32 = v36 % v11;
		gm_AddTime((void*) (buildAction + 0x52), 0, v11, 0);
		if (d3_CurrentContextIndex == 0) {
			if (((HE_ACTION_RECORD*) buildAction)->f_c8.s32 <= ((HE_ACTION_RECORD*) buildAction)->f_c4.s32) {
				d3_UpdateBuildStageMeshes(buildAction);
			}
			if (((HE_ACTION_RECORD*) buildAction)->f_c8.s32 == 2 && (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2)) {
				for (v11 = 0; v11 < 31; v11++) {
					((int*) v19)[v11] = 0;
				}
				cm_RequestSysMessage(0xc, v19);
			}
		}
		if (((HE_ACTION_RECORD*) buildAction)->f_c8.s32 > ((HE_ACTION_RECORD*) buildAction)->f_c4.s32) {
			d3_SelectSceneContext(0, 1);
			if (((HE_ACTION_RECORD*) buildAction)->f_bc != -1) {
				v8 = evt_FindScriptById(((HE_ACTION_RECORD*) buildAction)->f_bc);
				if (v8) {
					evt_RequestScriptExit(v8);
				}
				((HE_ACTION_RECORD*) buildAction)->f_bc = -1;
			}
			if (savedContext) {
				d3_ObjectNoopStub(((BUILDING_RECORD*) v15)->f_61.s32);
				*(unsigned char*) (((BUILDING_RECORD*) v15)->f_61.s32 + 0x217) |= 1;
			}
			d3_UpdateBuildStageMeshes(buildAction);
			if (((BUILDING_RECORD*) v15)->f_61.s32) {
				v8 = gm_GetSeason((int) &gm_GameTime);
				if (v8 == 1) {
					d3_CurrentSeason = (char) v8;
				}
				else if (v8 == 0) {
					d3_CurrentSeason = 0;
				}
				else if (v8 == 2) {
					d3_CurrentSeason = (char) v8;
				}
				else if (v8 == 3) {
					d3_CurrentSeason = (char) v8;
				}
				d3_ApplySeasonTextureSet(((BUILDING_RECORD*) v15)->f_61.s32);
			}
			if (d3_SceneCellTree) {
				d3_PopulateQuadtreeNode(((BUILDING_RECORD*) v15)->f_61.s32, d3_SceneCellTree);
			}
			v8 = ((BUILDING_RECORD*) v15)->f_61.s32;
			if (v8 && *(int*) (v8 + 0x218) == 1) {
				d3_SetSubtreeVisible(v8, 1);
			}
			v9 = gm_SlotTableKindView[((BUILDING_RECORD*) v15)->slot_index.u16].kind;
			if (v9 == 6 || v9 == 5 || v9 == 7) {
				d3_CreateEntityFlagPennant(v15);
			}
			d3_ReleaseUnusedSceneObjects();
			if (*(int*) (((BUILDING_RECORD*) v15)->f_61.s32 + 0x1ec)) {
				if (d3_ComputeObjectBoundingSphere(
						((BUILDING_RECORD*) v15)->f_61.s32,
						(int) d3_ActiveCamera,
						v17,
						&v21
					)) {
					v31 = (v21 * 1.8);
					v8 = evt_LoadGfxScript((char*) HAUSBAU_SCRIPT_C);
					if (v8) {
						evt_CallScriptFunction(
							v8,
							6,
							(int) v17[0],
							(int) v17[1],
							(int) v17[2],
							(int) v21,
							v31,
							((BUILDING_RECORD*) v15)->f_61.s32
						);
						*(int*) (v8 + 0x104) = 0;
					}
				}
			}
			rd_ConnectBuildingToSupermap(((BUILDING_RECORD*) v15)->f_61.s32, *v15);
			if (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2) {
				cm_RequestChangeBits(((BUILDING_RECORD*) v15)->entity_id.s32, 0x5a, 2, 0, 1);
				if (*v15 >= 4 && *v15 <= 7) {
					*(int*) v20 = gm_GameTime.a;
					*(int*) (v20 + 4) = gm_GameTime.b;
					*(int*) (v20 + 8) = gm_GameTime.c;
					*(unsigned short*) (v20 + 12) = gm_GameTime.d;
					cm_BeginPacketFieldDelta(v15, ((BUILDING_RECORD*) v15)->entity_id.s32);
					cm_AppendPacketFieldDelta(1, 0xe, 0x69, v20);
					cm_RequestChangeAttribute();
				}
				if (gm_SlotTableKindView[((BUILDING_RECORD*) v15)->slot_index.u16].kind == 6) {
					if (*v15 >= 4 && *v15 <= 7) {
						io_FormatTextBuffer(messageText, 0x1c2f, v15);
						he_MessageBoxQuickjump(
							((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) v15)->slot_index.u16].entity_id,
							((HE_ACTION_RECORD*) buildAction)->f_10,
							messageText,
							1,
							0x5f6,
							((BUILDING_RECORD*) v15)->entity_id.s32,
							-1,
							0,
							(char*) HAUSBAU_MESSAGE
						);
					}
					else {
						io_FormatTextBuffer(messageText, 0x1c27, v15);
						he_MessageBoxQuickjump(
							((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) v15)->slot_index.u16].entity_id,
							((HE_ACTION_RECORD*) buildAction)->f_10,
							messageText,
							0,
							0x5f6,
							((BUILDING_RECORD*) v15)->entity_id.s32,
							-1,
							0,
							(char*) HAUSBAU_MESSAGE
						);
					}
					sb_PlayVoice((int) d3snd_SystemSampleBank, HAUSBAU_VOICE, 1, 0x3f, 0x7f, 0, 0);
				}
				v9 = gm_SlotTableKindView[((BUILDING_RECORD*) v15)->slot_index.u16].kind;
				if (v9 == 6 || v9 == 5) {
					v27 = (int) (gm_EntitySlotTable + 4);
					do {
						if ((*(char*) (v27 - 2) == 6 || *(char*) (v27 - 2) == 7) &&
							*(int*) v27 !=
								((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) v15)->slot_index.u16]
									.entity_id) {
							io_FormatTextBuffer(
								messageText,
								0x1c30,
								((BUILDING_RECORD*) v15)->slot_index.u16,
								(void*) (*v15 * 0xe + 0x48e)
							);
							he_MessageBoxQuickjump(
								*(int*) v27,
								-1,
								messageText,
								0,
								0x607,
								((BUILDING_RECORD*) v15)->entity_id.s32,
								-1,
								0,
								(char*) HAUSBAU_FINAL
							);
						}
						v27 += sizeof(ENTITY_RECORD);
					} while (v27 < (int) (gm_EntitySlotTable + 0x65404));
				}
				for (v11 = 0; v11 < 31; v11++) {
					((int*) v19)[v11] = 0;
				}
				cm_RequestSysMessage(0xc, v19);
			}
			v9 = *v15;
			if (v9 >= 4 && v9 <= 7) {
				v27 = (int) &((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) v15)->slot_index.u16].unk_170;
				v8 = *(int*) v27;
				if (!v8 || *(unsigned char*) v8 > v9) {
					*(int*) v27 = (int) v15;
				}
			}
			sim_PriorityUpdate(
				(void*) ((int) &((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) v15)->slot_index.u16]),
				(int) v15
			);
			d3_SelectSceneContext(savedContext, 1);
			*(int*) (buildAction + 0x7c) = 0;
			he_FreeAction(buildAction);
			return;
		}
		break;

	case 0:
	case 1:
		gm_ResolveEntityById(&v15, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		d3_SelectSceneContext(0, 1);
		if (((HE_ACTION_RECORD*) buildAction)->f_bc != -1) {
			v8 = evt_FindScriptById(((HE_ACTION_RECORD*) buildAction)->f_bc);
			if (v8) {
				evt_RequestScriptExit(v8);
			}
			((HE_ACTION_RECORD*) buildAction)->f_bc = -1;
		}
		((HE_ACTION_RECORD*) buildAction)->f_c8.s32 = ((HE_ACTION_RECORD*) buildAction)->f_c4.s32 + 1;
		d3_UpdateBuildStageMeshes(buildAction);
		if ((((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2) && v15) {
			cm_RequestDestroyBuilding(((BUILDING_RECORD*) v15)->entity_id.s32);
			for (v11 = 0; v11 < 31; v11++) {
				((int*) v19)[v11] = 0;
			}
			cm_RequestSysMessage(0xc, v19);
		}
		d3_SelectSceneContext(savedContext, 1);
		he_FreeAction(buildAction);
		return;
	}
	return;
}
