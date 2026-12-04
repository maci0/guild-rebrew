#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int g_7f4c06;



int sprintf(char*, const char*, ...);
void d3_SelectSceneContext(int, int);
void d3_ClearSceneState(void);
void gm_LoadCityMap(char*);
void ls_SaveGame(char*, char*, int);
void gm_KillAllSpieler(void);
void gm_ResetAllEntities(void);
void gm_CleanupObjectEntities(void);
void d3_ClearAllSceneContexts(void);
int main_GetLanguage(void);
#include "Develop/Units/d3/client_scene_loader.h"

/* ADDRESS: GOLDDE 0x00520aa0 */
/* ADDRESS: GOLD 0x00532770 */
void main_LoadCitySelectionScene(char* name, int net)
{
	char path[0x104];

	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	gm_LoadCityMap(name);
	if (net != 0) {
		sprintf(path, "%s/%s.NET", "gamedata/cities", name);
	} else {
		sprintf(path, "%s/%s.CTY", "gamedata/cities", name);
	}
	(*(int*)&gm_GameTime) = 0;
	(*(short*)&gm_GameTimeHour) = 6;
	g_7f4c06 = 0;
	ls_SaveGame(path, "city", 2);
	gm_KillAllSpieler();
	gm_ResetAllEntities();
	gm_CleanupObjectEntities();
	d3_ClearAllSceneContexts();
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	if (main_GetLanguage() == 0) {
		d3_LoadScene("scenes/*ChooseCity.ed3", 0, 0);
	} else {
		d3_LoadScene("scenes/*ChooseCity_Europa.ed3", 0, 0);
	}
}
