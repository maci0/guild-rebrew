#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"
/* SIZE 0x3cc */
#include "Develop/Units/d2.v1/d2_window_view.h"

#ifdef REBREW_GOLD
/* SIZE 0x2ec */
typedef struct {
	char pad0[0x4c];
	int shown;
	char pad50[0x2e8 - 0x50];
	void* link;
} D2_CTRL_VIEW;
#else
/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int shown;
	char pad60[0x2f0 - 0x60];
	void* link;
} D2_CTRL_VIEW;
#endif

/* SIZE 0x21c */
typedef struct {
	char pad0[0x21c];
} ENTITY_REC_VIEW;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x2f4];
} DYNASTY_REC_VIEW;

extern int d2_InfoPanelFormId;
extern int d2_InfoPanelBuildingIconId;
extern int d2_CurrentValueBar;
extern int d2_InfoPanelSlotIconIds[4];
extern int d2_InfoPanelInventoryBtnId;
extern int d2_InfoPanelTopButtonId;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
extern char str_panel_infopanel_gebaeude[];
extern char str_Z_s_A_s_A_s[];
extern char str_Z_s_A_s[];
extern char str_Transport[];
extern int d2_CurrentWindowId;
#include "Develop/DieGildeAddOn/game/building_prototype.h"

extern ENTITY_REC_VIEW gm_EntitySlotTable[];
extern DYNASTY_REC_VIEW gm_TownTable[];
extern char* gm_CityEntity;
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned char* d2_InteriorBuilding;
extern int g_14ad0cc;
extern int g_14ad0d4;

int gm_GetEntityMood(unsigned char* s);
#ifdef REBREW_GOLD
int d2_LoadForm(short a, int b, char* s);
#else
int d2_LoadForm(int a, int b, char* s);
#endif
void d2_SetForm(int h, int mode);
void io_FormatEntityNameMarkup(int entityIndex, int name_variant, int format, char* out);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(int x, int y, int kind, int owner);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} D2_WIN;
#define INFOPANEL_SCREEN_W d2_ViewportWidth
#define INFOPANEL_WINDOWS d2_Windows
#define INFOPANEL_CONTROLS d2_Controls
#else
#define INFOPANEL_SCREEN_W d2_ViewportWidth
#define INFOPANEL_WINDOWS d2_Windows
#define INFOPANEL_CONTROLS d2_Controls
#endif
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);

/* ADDRESS: GOLDTL 0x0052df40 */
/* ADDRESS: GOLDDETL 0x005168d0 */
void d2_ShowBuildingInfoPanel(unsigned char* building)
{
	int _dummy_98;
	unsigned char _mk_73 = -1;
	int _t7;
	char name[128];
	int pct;
	register int kind;
	unsigned char* t;
	char r;

	pct = gm_GetEntityMood(building);
	if (d2_InfoPanelFormId == -1) {
		d2_InfoPanelFormId = d2_LoadForm(INFOPANEL_SCREEN_W - 0x68, 0x106, str_panel_infopanel_gebaeude);
		d2_SetForm(d2_InfoPanelFormId, 1);
		if (*building != 0x47) {
			io_FormatEntityNameMarkup(*(unsigned short*) (building + 0x27), 2, 1, name);
			if (building[5] != 0) {
				_t7 = *building * 14 + 0x48e;
				io_AppendText(str_Z_s_A_s_A_s, name, _t7, building + 5);
			}
			else {
				io_AppendText(str_Z_s_A_s, name, *building * 14 + 0x48e);
			}
		}
		else {
			io_AppendText(str_Z_s_A_s, 0x870, &gm_TownTable[*(int*) (building + 0x65)]);
		}
		d2_SetForm(d2_InfoPanelFormId, 0);
		d2_InfoPanelBuildingIconId = d2_AddElementToWindow(
			(((D2_WIN*) INFOPANEL_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1,
			0x48,
			*building + 0x427,
			d2_CurrentWindowId
		);
		((D2_CTRL_VIEW*) INFOPANEL_CONTROLS)[d2_InfoPanelBuildingIconId].shown = 1;
		if (*(unsigned short*) (0x27 + building) != 0xffff &&
			*(unsigned short*) (building + 0x27) != *(unsigned short*) gm_CityEntity) {
			((D2_CTRL_VIEW*) INFOPANEL_CONTROLS)[d2_InfoPanelBuildingIconId].link =
				&gm_EntitySlotTable[*(unsigned short*) (building + 0x27)];
		}
		if (*building == 0x57 || (*building == 0x1d || (*building == 0x47))) {
			d2_CurrentValueBar = -1;
		}
		else {
			d2_CurrentValueBar = d2_AddWindowValueGauge(0x15, 0x7b, 0x38, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
			d2_SetElementValue(d2_CurrentValueBar, 0, 0x64, pct);
		}
		if ((building[0x5a] & 1) != 0 || *building == 0x47 || *building == 0x1d || *building == 0x57) {
			d2_InfoPanelTopButtonId = -1;
			d2_InfoPanelInventoryBtnId = -1;
		}
		else {
			kind = gm_GetBuildingTypeCategory(*building);
			t = (unsigned char*) &*(((BUILDING_PROTOTYPE*) lpGebaeudePROT) + (*building));
			r = ((unsigned char (*)(int, unsigned char*, int, int))
					 gm_GetEntityUiFlags)(gm_LocalPlayerSlot, building, 0, 0);
			if (*(unsigned short*) (building + 0x27) == gm_LocalPlayerSlot ||
				*(unsigned short*) (building + 0x25) == gm_LocalPlayerSlot || (r & 0x10) != 0) {
				d2_InfoPanelTopButtonId = d2_CreateWindowTextButton(0, 0x8c, g_14ad0cc);
			}
			else {
				d2_InfoPanelTopButtonId = d2_CreateWindowTextButton(0, 0x8c, g_14ad0d4);
			}
			if ((kind == 1 || kind == 2 || kind == 4 || kind == 7 || kind == 8 || *t == 0x10 || *t == 0x1e ||
				 *t == 0x1f || *t == 0x1d) &&
				*t != 5) {
				if (d2_InteriorBuilding == 0) {
					if (0) {
					}
					d2_InfoPanelInventoryBtnId = d2_CreateWindowTextButton(0, 0xa6, (int) str_Transport);
				}
			}
			else {
				d2_InfoPanelInventoryBtnId = 1;
			}
		}
		d2_InfoPanelSlotIconIds[0] = -1;
	}
}
