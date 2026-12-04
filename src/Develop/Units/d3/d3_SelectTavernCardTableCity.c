#include "Develop/Units/d3/d3_object.h"



extern char g_868354[][0x2f4];
extern int sv_ClickedObjekt;
extern char* d2_HoveredSceneObject;
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char s_6a41a4[];

int sprintf(char*, const char*, ...);
char* d3_SpawnCityMarkerObject(char*);
char* RegisterStatusText(char*, char*, int);
void d2_SetOverlayAnimation(int, int);
void d2_ClearStatusTextSlots(void);
int main_RunFrameLoop(void*, int);
char* d3_FindSceneObjectAtScreenPoint(float, float, int, int);
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);

void d3_ClearSceneObjectCache(void);
void d3_EndCameraAndUiMode(void);

/* ADDRESS: GOLDDE 0x00588400 */
void d3_SelectTavernCardTableCity(void)
{
	char* items[4];
	int i;
	char* city;

	items[0] = 0;
	items[1] = 0;
	items[2] = 0;
	items[3] = 0;
	for (i = 0; i < 3; i++) {
		items[i] = d3_SpawnCityMarkerObject(g_868354[i]);
		sprintf(items[i], s_6a41a4, g_868354[i]);
		RegisterStatusText(items[i], g_868354[i], 0);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d3_SelectTavernCardTableCity, 0x677d7) != 0) {
		do {
			(*(char**)&sv_ClickedObjekt) = 0;
			for (i = 0; i < 3; i++) {
				RegisterStatusText(items[i], g_868354[i], 0);
			}
			d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(io_ActiveCursorX, io_ActiveCursorY, 0x60, 1);
			if (g_14ce8cc != 0 && d2_HoveredSceneObject != 0) {
				(*(char**)&sv_ClickedObjekt) = d2_HoveredSceneObject;
				for (i = 0; i < 3; i++) {
					if ((*(char**)&sv_ClickedObjekt) == items[i]) {
						for (city = gm_StartFilteredEntitySearch(1, 0, 0x47); city != 0; city = gm_FindNextFilteredEntity()) {
							if (*(int*) (city + 0x65) == i + 1) {
								d2_ShowCityTradeInfoDialog(city, 1);
								break;
							}
						}
					}
				}
			}
			else if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d3_SelectTavernCardTableCity, 0x677d7) != 0);
	}
	d2_ClearStatusTextSlots();
	for (i = 0; i < 3; i++) {
		if (items[i] != 0) {
			d3_DestroyObject((D3_OBJECT*) (items[i]));
		}
	}
	d3_ClearSceneObjectCache();
	d3_EndCameraAndUiMode();
}
