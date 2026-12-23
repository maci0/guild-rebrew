#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_message_0d.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <stdio.h>
#include <string.h>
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
extern char str_sgebaeude_s_ogr[];

void ReportMessage(const char*);
int gm_RandomMod(int);
int d3_SelectSceneContext(int, int);
int d3_TransformPoint(char*, char*, int*);
int amt_SendOfficeCommand(unsigned char, char*, char*, int, int);
void amt_NotifyOfficeAppointed(void*, unsigned int);
void amt_NotifyOfficeLost(void*, unsigned int);
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_FindNextFilteredEntity(void);
char* gm_LookupEntityRecordById(int);
int gm_CalcPersonWealth(unsigned short);
void lc_GetBauplatzPrefix(int, char*);
int d3_CollectUnusedSceneObjects(char*, int*);
int sprintf(char*, const char*, ...);
char* strupr(char*);

/* ADDRESS: GOLDTL 0x004a4d90 */
/* ADDRESS: GOLDDETL 0x00493790 */
/* ADDRESS: GOLD 0x004a5320 */
/* ADDRESS: GOLDDE 0x004a5320 */
int amt_ExecGebaeudeBauen(int actor, char* building_spec, char* site_spec)
{
	char buildingName[260];
	char path[260];
	char resolvedPath[256];
	char event[0xf8];

	int site_object;
	int group_variant;
	int path_found;
	int building_index;
	char* prototype_name;
	int actor_id;
	int building_type;

	if (*building_spec == 5) {
		if (*site_spec == 12) {
			site_object = *(unsigned int*) (site_spec + 4);
			*(int*) buildingName = str_gb_prefix;
			strcat(buildingName, ((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(int*) (building_spec + 4)] + 1));
			_strupr(buildingName + 2);
			group_variant = 0;
			for (;;) {
				if (group_variant) {
					sprintf(path, str_sgebaeude_s_c_ogr, d3_GroupsPath, buildingName, (char) (group_variant + '@'));
				}
				else {
					sprintf(path, str_sgebaeude_s_ogr, d3_GroupsPath, buildingName);
				}
				path_found = vfs_ResolvePath(path, vfs_RootDir, vfs_RootDir, resolvedPath);
				if (path_found) {
					break;
				}
				if (group_variant) {
					building_index = *(int*) (building_spec + 4);
					prototype_name = (char*) lpGebaeudePROT + building_index;
					prototype_name += building_index * 588 + 1;
					sprintf(buildingName, str_amt_ExecGebaeudeBauen_Keine_Group_fuer_s_gefunde, prototype_name);
					return 0;
				}
				group_variant = 1;
			}
			sprintf(event + 0x9c, str_fmt_s, path);
			actor_id = *(unsigned int*) (actor + 4);
			((HE_MESSAGE_HEADER*) event)->f_c.s32 = ((HE_MESSAGE_HEADER*) event)->f_8.s32 = actor_id;
			*(pos14_7f4c00*) (event + 0x28) = gm_GameTime;
			((HE_MESSAGE_0D*) event)->f_58 = actor_id;
			building_type = *(unsigned int*) (building_spec + 4);
			((HE_MESSAGE_0D*) event)->f_5c = building_type;
			event[0x36] = 2;
			event[4] = 13;
			((HE_MESSAGE_0D*) event)->f_60 = gm_CalcBuildingCost(actor, building_type);
			d3_GetObjectWorldPosition(event + 0x80, site_object);
			d3_ComputeObjectYawToTarget((float*) (event + 0x90), site_object);
			cm_SendCopyEntityData((int) event);
			return 1;
		}
	}
	return 0;
}
