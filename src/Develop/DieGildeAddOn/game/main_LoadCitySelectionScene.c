/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

int sprintf(char*, const char*, ...);
void d3_SelectSceneContext(int, int);
void gm_LoadCityMap(char*);
void ls_SaveGame(char*, char*, int);
/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00520aa0 */
/* ADDRESS: GOLD 0x00532770 */
/* ADDRESS: GOLDDE 0x00532700 */
void main_LoadCitySelectionScene(char* name, int net)
{
	char path[0x104];

	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	gm_LoadCityMap(name);
	if (net != 0) {
		sprintf(path, "%s/%s.NET", main_CitiesDataPath, name);
	}
	else {
		sprintf(path, "%s/%s.CTY", main_CitiesDataPath, name);
	}
	(*(int*) &gm_GameTime) = 0;
	(*(short*) &gm_GameTimeHour) = 6;
	gm_GameTimeMinute = 0;
	ls_SaveGame(path, "city", 2);
	gm_KillAllSpieler();
	gm_ResetAllEntities();
	gm_CleanupObjectEntities();
	d3_ClearAllSceneContexts();
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	if (main_GetLanguage() == 0) {
		d3_LoadScene("scenes/*ChooseCity.ed3", 0, 0);
	}
	else {
		d3_LoadScene("scenes/*ChooseCity_Europa.ed3", 0, 0);
	}
}
