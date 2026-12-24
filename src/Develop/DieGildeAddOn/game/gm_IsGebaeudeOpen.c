/* clang-format off */
#include "client_game_tables.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif

/* ADDRESS: GOLDDETL 0x0058c100 */
/* ADDRESS: GOLDDE 0x0059e170 */
int gm_IsGebaeudeOpen(unsigned char* p, int* lo, int* hi)
{
	BUILDING_PROTOTYPE* t;
	int i;

	t = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*p];
	for (i = 0; gm_BuildingHoursTable[i].key != 0; i++) {
		if (t->category == gm_BuildingHoursTable[i].key) {
			if (lo != 0) {
				*lo = gm_BuildingHoursTable[i].lo;
			}
			if (hi != 0) {
				*hi = gm_BuildingHoursTable[i].hi;
			}
			if (gm_GameTimeHour >= (unsigned short) gm_BuildingHoursTable[i].lo &&
				gm_GameTimeHour < (unsigned short) gm_BuildingHoursTable[i].hi) {
				return 1;
			}
			return 0;
		}
	}
	return 1;
}

/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include <string.h>
/* clang-format on */
#pragma intrinsic(strcpy, strcat)

/* SIZE 0x21c */
typedef struct {
	char pad0[0x1b1];
	unsigned char f1b1;
	char pad1b2[0x6a];
} House5a74;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void io_FormatTextBuffer(void*, int, ...);
void d2_ShowGreenMessageBox(char*, char*, int);

/* ADDRESS: GOLDTL 0x005a74a0 */
/* ADDRESS: GOLD 0x0059e360 */
/* ADDRESS: GOLDDETL 0x0058c1a0 */
/* ADDRESS: GOLDDE 0x0059e210 */
int gm_CanEnterGebaeude(unsigned char* p)
{
	int a;
	int b;
	char line[0x80];
	char title[0x80];
	char text[0x400];
	unsigned char* tbl;
	int kind;
	int r;
	int x;
	unsigned short own;

	tbl = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p[0]];
	kind = gm_GetBuildingTypeCategory(p[0]);
	r = ((int (*)(int id, unsigned char* store, int a, int b)) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, p, 0, 0);
	if ((*(unsigned short*) (p + 0x5a) & 0x400) != 0) {
		return 0;
	}
	if (((*(signed char*) &gm_ClientModeFlags) & 0x80) == 0) {
		x = ((House5a74*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f1b1;
		if (!(x > 0 &&
			  ((((BUILDING_PROTOTYPE*) tbl)->category) == 6 || (((BUILDING_PROTOTYPE*) tbl)->category) == 4)) &&
			(r & 0x200) == 0) {
			own = *(unsigned short*) (p + 0x27);
			if (own != gm_LocalPlayerSlot) {
				if ((r & 1) == 0) {
					return 0;
				}
				if (gm_IsGebaeudeOpen(p, &a, &b) == 0) {
					strcpy(title, txt_TextEntries[8277]);
					x = a;
					if (((*(int*) &gm_GameTimeHour) & 0xffff) < x) {
						if (kind == 3 || kind == 5) {
							io_FormatTextBuffer(text, 0x2059, p);
						}
						else {
							io_FormatTextBuffer(text, 0x2056, own, p);
						}
					}
					else {
						if (kind == 3 || kind == 5) {
							io_FormatTextBuffer(text, 0x205a, p);
						}
						else {
							io_FormatTextBuffer(text, 0x2057, own, p);
						}
					}
					io_FormatTextBuffer(line, 0x2058, x, b);
					strcat(text, line);
					d2_InsideBuildingActive = 0;
					d2_ShowGreenMessageBox(title, text, 4);
					return 0;
				}
			}
		}
	}
	return 1;
}
