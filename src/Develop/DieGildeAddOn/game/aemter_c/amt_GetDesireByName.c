#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdio.h>
#include <string.h>

extern int str_gb_prefix;
extern unsigned char* lpGebaeudePROT;
extern int vfs_RootDir;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

int vfs_ResolvePath(char* a, int b, int c, char* out);
int gm_CalcBuildingCost(int a, int b);
char* _strupr(char* s);
void d3_GetObjectWorldPosition(char* a, int b);
void d3_ComputeObjectYawToTarget(float* out, int obj);
void cm_SendCopyEntityData(int a1);

extern int d3_CurrentContextIndex;
extern char* gm_CityEntity;
extern int str_gb_prefix;    
extern char d3_GroupsPath[]; 
extern char str_sgebaeude_s_ogr[]; 
extern char str_amt_calc_zuenfte_could_not_find_a_free_place[]; 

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

/* ADDRESS: GOLD 0x004a47c0 */
/* ADDRESS: GOLDTL 0x004a4200 */
/* ADDRESS: GOLDDE 0x00492c30 */
int amt_GetDesireByName(char* name)
{
	char buf[0x80];

	if (_strcmpi(name, "APS") == 0) {
		return 0;
	}
	if (_strcmpi(name, "UNVERSEHRTHEIT") == 0) {
		return 1;
	}
	if (_strcmpi(name, "WOHNUNG") == 0) {
		return 2;
	}
	if (_strcmpi(name, "GELD") == 0) {
		return 3;
	}
	if (_strcmpi(name, "BERUF") == 0) {
		return 4;
	}
	if (_strcmpi(name, "VERGNUEGEN") == 0) {
		return 5;
	}
	if (_strcmpi(name, "ANSEHEN") == 0) {
		return 6;
	}
	if (_strcmpi(name, "AMT") == 0) {
		return 7;
	}
	if (_strcmpi(name, "BILDUNG") == 0) {
		return 8;
	}
	if (_strcmpi(name, "RECHTSCHAFFENHEIT") == 0) {
		return 9;
	}
	if (_strcmpi(name, "GEMEINHEIT") == 0) {
		return 10;
	}
	if (_strcmpi(name, "SICHERHEIT") == 0) {
		return 11;
	}
	if (_strcmpi(name, "FORTPFLANZUNG") == 0) {
		return 12;
	}
	if (_strcmpi(name, "TRAEGHEIT") == 0) {
		return 13;
	}
	sprintf(buf, "amt_GetDesireByName(): Unbekanntes Bed\xfcrfnis: %s", name);
	return -1;
}
