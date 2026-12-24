/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* clang-format on */

#pragma pack(push, 1)
/* SIZE 0x61 */
typedef struct {
	char pad0[0x5d];
	int home;
} Player;

/* SIZE 0x41 */
typedef struct {
	unsigned char type;
	char pad1[0x40];
} Ware;
#pragma pack(pop)

/* SIZE 0x18 */
typedef struct {
	char pad0[0x14];
	int home;
} Estate;

/* SIZE 0x1c */
typedef struct {
	unsigned short slot;
	char pad2[0x16];
	void* model;
} Unit;

/* SIZE 0x8 */
typedef struct {
	char* name;
	int pad4;
} WareName;

/* clang-format off */
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_LastTextHeight;
extern int d2_LastTextWidth;
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

void* gm_QueryEntities(int, int, int, ...);
void d2_SelectFont(int);
char d3_GetObjectScreenRect(void*, int*);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);
#ifdef REBREW_GOLD
void d2_AddDirtyRect(int, int, int, int);
#endif
Unit* gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDDETL 0x0051b320 */
/* ADDRESS: GOLDDE 0x0052d2a0 */
void d2_DrawBuildingItemLabels(void)
{
	int r[4];
	int home;
	Unit* u;
	Estate* e;
	OBJECT_PROTOTYPE* w;
#ifdef REBREW_GOLD
	int x;
	int y;
#endif

	if (((Estate*) sv_SelectedBuilding) != 0) {
		home = ((Estate*) sv_SelectedBuilding)->home;
	}
	else {
		if (((Player*) d2_InteriorBuilding) == 0) {
			return;
		}
		e = gm_QueryEntities(((Player*) d2_InteriorBuilding)->home, 1, 0, 0xfd);
		if (e != 0) {
			home = e->home;
		}
		else {
			home = ((Player*) d2_InteriorBuilding)->home;
		}
	}
	d2_SelectFont(0x54);
	for (u = gm_QueryEntities(home, 1, 5); u != 0; u = gm_NextEntityQueryMatch()) {
		w = &((OBJECT_PROTOTYPE*) lpObjektePROT)[u->slot];
		if (u->model != 0 && w->kind != 6 && w->kind != 2 && d3_GetObjectScreenRect(u->model, r)) {
#ifdef REBREW_GOLD
			y = r[1];
			x = (r[2] - r[0]) / 2 + r[0] - 0x50;
			d2_DrawWordWrappedText(
				x,
				y,
				0xa0,
				0x60,
				d2_ScreenSurface,
				((WareName*) &txt_TextEntries[TXT_OBJEKT_NAMES])[u->slot].name,
				0x28
			);
			d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
#else
			d2_DrawWordWrappedText(
				(r[2] - r[0]) / 2 + r[0] - 0x50,
				r[1],
				0xa0,
				0x60,
				d2_ScreenSurface,
				((WareName*) &txt_TextEntries[TXT_OBJEKT_NAMES])[u->slot].name,
				0x28
			);
#endif
		}
	}
	if (((Estate*) sv_SelectedBuilding) != 0) {
		home = ((Estate*) sv_SelectedBuilding)->home;
	}
	else if (((Player*) d2_InteriorBuilding) != 0) {
		home = ((Player*) d2_InteriorBuilding)->home;
	}
	for (u = gm_QueryEntities(home, 2, 5, 6); u != 0; u = gm_NextEntityQueryMatch()) {
		w = &((OBJECT_PROTOTYPE*) lpObjektePROT)[u->slot];
		if (u->model != 0 && (w->kind == 6 || w->kind == 2) && d3_GetObjectScreenRect(u->model, r)) {
#ifdef REBREW_GOLD
			y = r[1];
			x = (r[2] - r[0]) / 2 + r[0] - 0x50;
			d2_DrawWordWrappedText(
				x,
				y,
				0xa0,
				0x60,
				d2_ScreenSurface,
				((WareName*) &txt_TextEntries[TXT_OBJEKT_NAMES])[u->slot].name,
				0x28
			);
			d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
#else
			d2_DrawWordWrappedText(
				(r[2] - r[0]) / 2 + r[0] - 0x50,
				r[1],
				0xa0,
				0x60,
				d2_ScreenSurface,
				((WareName*) &txt_TextEntries[TXT_OBJEKT_NAMES])[u->slot].name,
				0x28
			);
#endif
		}
	}
}
