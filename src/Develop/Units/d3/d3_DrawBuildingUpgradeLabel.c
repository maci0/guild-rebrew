#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, ...);
char __cdecl d3_GetObjectScreenRect(void*, int*);
void __cdecl d2_DrawWordWrappedText(int, int, int, int, int, char*, int);

#if defined(REBREW_GOLD)
#define ADDR_6A1F84 0x623248
#define ADDR_68B3F8 0x60c798
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x51b0d0: addresses read from its body (D18) */
#define ADDR_6A1F84 0x64c4d0
#define ADDR_68B3F8 0x635a48
#else
#define ADDR_6A1F84 0x6a1f84
#define ADDR_68B3F8 0x68b3f8
#endif
#if defined(REBREW_GOLD)
#define UPGRADE_99EC10 0x91aaf0
#define UPGRADE_14A5530 0x143a3d0
#define UPGRADE_14A552C 0x143a3cc
#else
#define UPGRADE_99EC10 0x99ec10
#define UPGRADE_14A5530 0x14a5530
#define UPGRADE_14A552C 0x14a552c
#endif
/* ADDRESS: GOLDTL 0x00532750 */
/* ADDRESS: GOLDDE 0x0051b0d0 */
void __cdecl d3_DrawBuildingUpgradeLabel(char* sceneNode)
{
	int rc[4];
	char key[0x60];
	char value[0x100];
	OBJECT_INSTANCE* item;
	OBJECT_INSTANCE* hit;
	char* ownerRec;

	if ((int) d2_InteriorBuilding != 0) {
		ownerRec = (char*) d2_InteriorBuilding;
	} else {
		if (d2_VisitedBuilding == 0) {
			return;
		}
		ownerRec = d2_VisitedBuilding;
	}
	if (strstr(sceneNode, (char*) ADDR_6A1F84) == 0) {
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
		        (char*) (*(int*) UPGRADE_99EC10 + (int) item->type.u16 * 0x40 + (int) item->type.u16 + 1)) == 0) {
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
	if (hit->type.u16 == 0xfd) {
		if ((int) sv_SelectedBuilding != 0) {
			sprintf(value, (char*) ADDR_68B3F8,
				*(char**) ((int) *(unsigned short*) (int) sv_SelectedBuilding * 8 + 0x14a79c0),
				*(char**) UPGRADE_14A5530);
		} else {
			sprintf(value, (char*) ADDR_68B3F8,
				*(char**) ((int) *(unsigned char*) ownerRec * 0x38 + 0x14a6558),
				*(char**) UPGRADE_14A5530);
		}
	} else {
		sprintf(value, (char*) ADDR_68B3F8,
			*(char**) ((int) hit->type.u16 * 8 + 0x14a79c0), *(char**) UPGRADE_14A552C);
	}
	if (d3_GetObjectScreenRect(sceneNode, rc)) {
		d2_DrawWordWrappedText((rc[2] - rc[0]) / 2 + rc[0] - 0x50, rc[1], 0xa0, 0x60,
			d2_ScreenSurface, value, 0x28);
	}
}
