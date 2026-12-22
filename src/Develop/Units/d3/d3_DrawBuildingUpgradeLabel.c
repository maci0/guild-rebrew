/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
extern char* txt_TextEntries[];
/* clang-format on */
extern char str_gate[5];
extern char str_s_s[6];

unsigned short* gm_NextEntityQueryMatch(void);
void* gm_QueryEntities(int, int, ...);
char d3_GetObjectScreenRect(void*, int*);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);

#if defined(REBREW_GOLD)
extern int d2_ObjektNameTable[];
extern char* lpObjektePROT;
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
void d2_AddDirtyRect(int x, int y, int w, int h);
#define UPGRADE_14A5530 ((int) txt_TextEntries + 0x210)
#define UPGRADE_TYPE_NAMES ((int) txt_TextEntries + 0x26a0)
#define UPGRADE_BUILDING_NAMES ((char*) d2_ObjektNameTable - 0x1468)
#elif defined(REBREW_GOLDDETL)
#define UPGRADE_14A5530 ((int) txt_TextEntries + 0x210)
#define UPGRADE_TYPE_NAMES ((int) txt_TextEntries + 0x26a0)
#define UPGRADE_BUILDING_NAMES ((int) txt_TextEntries + 0x1238)
#else
#define UPGRADE_14A5530 ((int) txt_TextEntries + 0x210)
#define UPGRADE_TYPE_NAMES ((int) txt_TextEntries + 0x26a0)
#define UPGRADE_BUILDING_NAMES ((int) txt_TextEntries + 0x1238)
#endif

typedef struct UpgradeWareRecord {
	unsigned char kind;
	char name[0x40];
} UpgradeWareRecord;
/* ADDRESS: GOLDTL 0x00532750 */
/* ADDRESS: GOLDDETL 0x0051b0d0 */
/* ADDRESS: GOLDDE 0x0052d010 */
void d3_DrawBuildingUpgradeLabel(char* sceneNode)
{
	int rc[4];
	char key[0x60];
	char value[0x100];
	unsigned short* item;
	unsigned short* hit;
	char* ownerRec;
	UpgradeWareRecord* ware;

	if ((int) d2_InteriorBuilding != 0) {
		ownerRec = (char*) d2_InteriorBuilding;
	}
	else {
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
	}
	else {
		item = gm_QueryEntities(*(int*) (ownerRec + 0x5d), 1, 4, 2);
	}
	while (item != 0) {
		ware = (UpgradeWareRecord*) lpObjektePROT + *item;
		if (strcmpi(key, (char*) ware + 1) == 0) {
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
			sprintf(
				value,
				str_s_s,
				*(char**) ((int) *(unsigned short*) (int) sv_SelectedBuilding * 8 + UPGRADE_TYPE_NAMES),
				*(char**) UPGRADE_14A5530
			);
		}
		else {
			sprintf(
				value,
				str_s_s,
				*(char**) (UPGRADE_BUILDING_NAMES + *(unsigned char*) ownerRec * 0x38),
				*(char**) UPGRADE_14A5530
			);
		}
	}
	else {
		sprintf(value, str_s_s, *(char**) ((int) *hit * 8 + UPGRADE_TYPE_NAMES), txt_HoverEnterBuildingHint);
	}
	if (d3_GetObjectScreenRect(sceneNode, rc)) {
#if defined(REBREW_GOLD)
		int y = rc[1];
		int x = (rc[2] - rc[0]) / 2 + rc[0] - 0x50;
		d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, value, 0x28);
		d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
#else
		d2_DrawWordWrappedText((rc[2] - rc[0]) / 2 + rc[0] - 0x50, rc[1], 0xa0, 0x60, d2_ScreenSurface, value, 0x28);
#endif
	}
}
