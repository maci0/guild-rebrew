#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int g_7f4c06;


int sprintf(char*, const char*, ...);
void __cdecl d3_SelectSceneContext(int, int);
void __cdecl gm_LoadCityMap(char*);
void __cdecl ls_SaveGame(char*, char*, int);
#include "Develop/Units/d3/client_scene_loader.h"

/* ADDRESS: GOLDDE 0x00520aa0 */
/* ADDRESS: GOLD 0x00532770 */
void __cdecl main_LoadCitySelectionScene(char* name, int net)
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
