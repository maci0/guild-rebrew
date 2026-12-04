#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_gate[5];
extern char str_s_s[6];
extern char* txt_HoverEnterBuildingHint;

unsigned short* __cdecl gm_NextEntityQueryMatch(void);
void* __cdecl gm_QueryEntities(int, int, ...);
char __cdecl d3_GetObjectScreenRect(void*, int*);
void __cdecl d2_DrawWordWrappedText(int, int, int, int, int, char*, int);

#if defined(REBREW_GOLD)
#define UPGRADE_99EC10 0x91aaf0
#define UPGRADE_14A5530 0x143a3d0
#define UPGRADE_TYPE_NAMES 0x143c860
#define UPGRADE_BUILDING_NAMES 0x14a6558
#elif defined(REBREW_GOLDDE)
#define UPGRADE_99EC10 0x946cb0
#define UPGRADE_14A5530 0x144a490
#define UPGRADE_TYPE_NAMES 0x144c920
#define UPGRADE_BUILDING_NAMES 0x144b4b8
#else
#define UPGRADE_99EC10 0x99ec10
#define UPGRADE_14A5530 0x14a5530
#define UPGRADE_TYPE_NAMES 0x14a79c0
#define UPGRADE_BUILDING_NAMES 0x14a6558
#endif
/* ADDRESS: GOLDTL 0x00532750 */
/* ADDRESS: GOLDDE 0x0051b0d0 */
void __cdecl d3_DrawBuildingUpgradeLabel(char* sceneNode)
{
	int rc[4];
	char key[0x60];
	char value[0x100];
	unsigned short* item;
	unsigned short* hit;
	char* ownerRec;

	if ((int) d2_InteriorBuilding != 0) {
		ownerRec = (char*) d2_InteriorBuilding;
	} else {
		if (d2_VisitedBuilding == 0) {
			return;
		}
		ownerRec = d2_VisitedBuilding;
	}
	if (strstr(sceneNode, str_gate) == 0) {
		return;
	}
	strcpy(key, sceneNode + 0x10);
	if ((int) d2_InteriorBuilding != 0) {
		item = gm_QueryEntities(*(int*) (ownerRec + 0x5d), 1, 4, 6);
	} else {
		item = gm_QueryEntities(*(int*) (ownerRec + 0x5d), 1, 4, 2);
	}
	while (item != 0) {
		if (strcmpi(key,
		        (char*) (*(int*) UPGRADE_99EC10 + (int) *item * 0x40 + (int) *item + 1)) == 0) {
			hit = item;
			goto found;
		}
		item = gm_NextEntityQueryMatch();
	}
	if ((int) d2_InteriorBuilding == 0) {
		return;
	}
	hit = gm_QueryEntities(*(int*) (ownerRec + 0x5d), 1, 0, 0xfd);
found:
	if (hit == 0) {
		return;
	}
	if (*hit == 0xfd) {
		if ((int) sv_SelectedBuilding != 0) {
			sprintf(value, str_s_s,
				*(char**) ((int) *(unsigned short*) (int) sv_SelectedBuilding * 8 + UPGRADE_TYPE_NAMES),
				*(char**) UPGRADE_14A5530);
		} else {
			sprintf(value, str_s_s,
				*(char**) ((int) *(unsigned char*) ownerRec * 0x38 + UPGRADE_BUILDING_NAMES),
				*(char**) UPGRADE_14A5530);
		}
	} else {
		sprintf(value, str_s_s,
			*(char**) ((int) *hit * 8 + UPGRADE_TYPE_NAMES), txt_HoverEnterBuildingHint);
	}
	if (d3_GetObjectScreenRect(sceneNode, rc)) {
		d2_DrawWordWrappedText((rc[2] - rc[0]) / 2 + rc[0] - 0x50, rc[1], 0xa0, 0x60,
			d2_ScreenSurface, value, 0x28);
	}
}
