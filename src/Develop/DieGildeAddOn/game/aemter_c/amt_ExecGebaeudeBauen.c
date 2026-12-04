#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_message_0d.h"
extern unsigned char* lpGebaeudePROT;
extern int vfs_RootDir;




int vfs_ResolvePath(char* a, int b, int c, char* out);
int gm_CalcBuildingCost(int a, int b);
char* _strupr(char* s);
void d3_GetObjectWorldPosition(char* a, int b);
void d3_ComputeObjectYawToTarget(float* out, int obj);
void cm_SendCopyEntityData(int a1);

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_sgebaeude_s_c_ogr[22];
extern char str_sgebaeude_s_ogr[19];
extern char str_amt_ExecGebaeudeBauen_Keine_Group_fuer_s_gefunde[53];
extern char* gm_CityEntity;
extern char str_sgebaeude_s_ogr[]; 
extern char str_amt_calc_zuenfte_could_not_find_a_free_place[]; 
extern char d3_GroupsPath[256];

void ReportClientMessage(const char*);
int gm_RandomMod(int);
int d3_SelectSceneContext(int, int);
int d3_TransformPoint(char*, char*, int*);
void cm_SendCopyEntityData(int a1);
int amt_SendOfficeCommand(unsigned char, char*, char*, int, int);
void amt_NotifyOfficeAppointed(void*, unsigned int);
void amt_NotifyOfficeLost(void*, unsigned int);
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_FindNextFilteredEntity(void);
char* gm_LookupEntityRecordById(int);
int gm_CalcPersonWealth(unsigned short);
void lc_GetBauplatzPrefix(int, char*);
int d3_CollectUnusedSceneObjects(char*, int*);
void d3_ComputeObjectYawToTarget(float* out, int obj);
int sprintf(char*, const char*, ...);
char* strupr(char*);

/* ADDRESS: GOLDTL 0x004a4d90 */
/* ADDRESS: GOLDDE 0x00493790 */
int amt_ExecGebaeudeBauen(int a0, char* a1, char* a2)
{
	char buildingName[260];
	char path[260];
	char resolvedPath[256];
	char event[0xf8];














	int v3;
	int v4;
	int v6;

	if (*a1 != 5) {
		return 0;
	}
	if (*a2 != 12) {
		return 0;
	}
	v3 = *(unsigned int*) (a2 + 4);
	*(int*) buildingName = str_gb_prefix;
	strcat(buildingName, ((char *)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*(int*) (a1 + 4)] + 1));
	_strupr(buildingName + 2);
	v4 = 0;
	for (;;) {
		if (v4) {
			sprintf(path, str_sgebaeude_s_c_ogr, d3_GroupsPath, buildingName,
				(char) (v4 + '@'));
		}
		else {
			sprintf(path, str_sgebaeude_s_ogr, d3_GroupsPath, buildingName);
		}
		v6 = vfs_ResolvePath(path, vfs_RootDir, vfs_RootDir, resolvedPath);
		if (v6) {
			break;
		}
		if (v4) {
			sprintf(buildingName, str_amt_ExecGebaeudeBauen_Keine_Group_fuer_s_gefunde,
				((char *)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*(int*) (a1 + 4)] + 1));
			return 0;
		}
		v4 = 1;
	}
	sprintf(event + 0x9c, str_fmt_s, path);
	*(pos14_7f4c00*) (event + 0x28) = gm_GameTime;
	v6 = *(unsigned int*) (a0 + 4);

	((HE_MESSAGE_HEADER*) event)->f_c.s32 = ((HE_MESSAGE_HEADER*) event)->f_8.s32 = v6;
	((HE_MESSAGE_0D*) event)->f_58 = v6;

	v4 = *(unsigned int*) (a1 + 4);
	event[4] = 13;

	event[0x36] = 2;
	((HE_MESSAGE_0D*) event)->f_5c = v4; ((HE_MESSAGE_0D*) event)->f_60 = gm_CalcBuildingCost(a0, v4);
	d3_GetObjectWorldPosition(event + 0x80, v3);
	d3_ComputeObjectYawToTarget((float*) (event + 0x90), v3);
	cm_SendCopyEntityData((int) event);
	return 1;
}
