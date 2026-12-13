#include <string.h>
#include "Develop/DieGildeAddOn/game/object_instance.h"
#pragma pack(push, 1)
typedef struct {
    unsigned char kind, unknown001[0x22];
    short entries[0x40]; unsigned char unknown0a3[0x1aa];
} GROUNDPLAN_BLD_PROTO;
#pragma pack(pop)
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} Rect47bf;

typedef struct {
	char pad0[0x18];
	int* items;
} D2_SPRITE_SET;

extern int d3_CurrentContextIndex;
extern int d2_GroundplanCachedContextIdx;
extern char* lpGebaeudePROT;
extern char* lpObjektePROT;
extern unsigned char gm_ActiveTownIndex;
extern char gm_TownTable[];
extern char* sv_SelectedBuilding;
extern char* d2_VisitedBuilding;
extern char* d2_InteriorBuilding;
extern char* d2_GroundplanCachedVisitedBldg;
extern char* d2_GroundplanCachedSelectedBldg;
extern int d2_GroundplanDirtyFlag;
extern char* tp_d2_GroundplanSurface;
extern char* d2_GroundplanMaskSurface;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int io_LeftButtonPressed;
extern short io_ActiveCursorX;
extern int d2_GroundplanElements[15];
extern char str_empty[];

extern char* d2_ObjektNameTable[];

int d2_FindResourceByName(const char* name);
int d2_DrawSpriteFromSet(int x, int y, int a3, D2_SPRITE_SET* s,
	int idx);
void* d2_QueueTexturedQuad(int x, int y, int w, int h, int tex,
	Rect47bf* src);
int d2_LockSurface(void* s);
void d2_ReadSurfacePixel(int x, int y, void* s, unsigned char* dst);
int d2_UnlockSurface(void* o);
OBJECT_INSTANCE* gm_QueryEntities(int container_id, int arg_count, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void gm_ChangeBuildingRoom(int n, int v);
void d2_SetMouseTooltip(char* a);
void d2_EnterBuildingObjekt(int a, int b, int c);
int sprintf(char*, const char*, ...);
char* strupr(char*);

#if defined(REBREW_GOLD)
#define ADDR_6A24EC 0x62379c
#define ADDR_6A2519 0x6237c9
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x510c00: addresses read from its body (D18) */
#define ADDR_6A24EC 0x64ca24
#define ADDR_6A2519 0x64ca51
#else
#define ADDR_6A24EC 0x6a24ec
#define ADDR_6A2519 0x6a2519
#endif
/* ADDRESS: GOLDTL 0x005279f0 */
/* ADDRESS: GOLDDE 0x00510c00 */
void d2_UpdateBuildingGroundplan(unsigned int inputFlags)
{
	int v9;
	int v6;
	int v7;
	int x;
	int y;
	int id;
	char key[4];
	Rect47bf r;
	char name[128];
	char path[128];
	OBJECT_INSTANCE* v8;
	BUILDING_PROTOTYPE* bp;
	OBJECT_PROTOTYPE* op;
	short* e;
	char* p;
	char* q;
	char* s;
	char* d;
	char c;

	if (d3_CurrentContextIndex != d2_GroundplanCachedContextIdx ||
		sv_SelectedBuilding != d2_GroundplanCachedSelectedBldg ||
		d2_VisitedBuilding != d2_GroundplanCachedVisitedBldg || d2_GroundplanDirtyFlag != 0) {
		d2_GroundplanCachedVisitedBldg = d2_VisitedBuilding;
		d2_GroundplanCachedSelectedBldg = sv_SelectedBuilding;
		p = (char*) d2_GroundplanElements;
		do {
			if (*(int*) p != -1) {
				d2_DestroyElement(*(int*) p);
				*(int*) p = -1;
			}
			p += 4;
		} while ((int) p < (int) (d2_GroundplanElements + 15));
		if (d2_VisitedBuilding || d2_InteriorBuilding) {
			d2_LoadBuildingGroundplan();
		}
		d2_GroundplanCachedContextIdx = d3_CurrentContextIndex;
	}
	if (!d2_VisitedBuilding && !d2_InteriorBuilding) {
		s = &gm_TownTable[(unsigned int) gm_ActiveTownIndex * 0x2f4];
		d = name;
		do {
			c = *s;
			*d = c;
			s++;
			d++;
		} while (c);
		strupr(name);
		sprintf(path, "_STADTWAPPEN_%s", name);
		v6 = d2_FindResourceByName(path);
		if (v6 == -1) {
			v6 = d2_FindResourceByName("_STADTWAPPEN_BERLIN");
		}
		v7 = (int) d2_GetResourceData(v6);
		d2_DrawSpriteFromSet(
			d2_ViewportWidth - 0x6e,
			0x5b,
			d2_ScreenSurface,
			(D2_SPRITE_SET*) v7,
			d2_ResourceOffset + 1
		);
	}
	else {
		if (tp_d2_GroundplanSurface) {
			r.left = 0;
			r.top = 0;
			r.right = *(int*) (tp_d2_GroundplanSurface + 0x54);
			r.bottom = *(int*) (tp_d2_GroundplanSurface + 0x58);
			d2_QueueTexturedQuad(
				d2_ViewportWidth - 0x6e,
				0x5b,
				0x68,
				0x6e,
				*(int*) (tp_d2_GroundplanSurface + 0x20),
				&r
			);
		}
		if (inputFlags & 0x2000) {
			x = (io_ActiveCursorX - d2_ViewportWidth) + 0x72;
			y = io_ActiveCursorY - 0x59;
			if (d2_GroundplanMaskSurface && x >= 0 && x < *(int*) (d2_GroundplanMaskSurface + 4) && y >= 0 &&
				y < *(int*) (d2_GroundplanMaskSurface + 8)) {
				d2_LockSurface(d2_GroundplanMaskSurface);
				d2_ReadSurfacePixel(x, y, d2_GroundplanMaskSurface, (unsigned char*) key);
				v6 = 0;
				q = (char*) ADDR_6A24EC;
				do {
					if (!d2_CompareRgb(key, q)) {
						break;
					}
					q += 3;
					v6++;
				} while ((int) q < ADDR_6A2519);
				d2_UnlockSurface(d2_GroundplanMaskSurface);
				if (v6 < 0xf) {
					if (d2_VisitedBuilding) {
						v8 = 0;
						bp = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *d2_VisitedBuilding];
						v9 = 0;
						if (bp->category == 2) {
							v8 = gm_QueryEntities(*(int*) (d2_VisitedBuilding + 0x5d), 1, 4, 2);
							while (v8) {
								if (v8->type.u16 != 0xfd) {
									if (v9 == v6) {
										break;
									}
									v9++;
								}
								v8 = gm_NextEntityQueryMatch();
							}
						}
						else {
							for (v7 = 0; v7 < 0x40; v7++) {
								if (bp->components[v7] != 0xffff) {
									id = bp->components[v7] & 0x7fff;
									if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind == 2 ||
										 ((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind == 6) &&
										id != 0xfd) {
										if (v9 == v6) {
											v8 = gm_QueryEntities(*(int*) (d2_VisitedBuilding + 0x5d), 1, 0, id);
											break;
										}
										v9++;
									}
								}
							}
						}
						if (io_LeftButtonPressed) {
							if (!v8) {
								goto label_527db2;
							}
							if (v8->type.u16 != *(unsigned short*) sv_SelectedBuilding &&
								d2_DispatchTutorialEvent(0x19, (int) d2_VisitedBuilding, 0, v8->type.u16) == 1 &&
								gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0) {
								if (((int (*)(int a, int b, void* c, int d)
									) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, (int) d2_VisitedBuilding, v8, 0) &
									0x4000) {
									gm_ChangeBuildingRoom(-1, v8->type.u16);
								}
								goto label_527db2;
							}
						}
						if (v8) {
							d2_SetMouseTooltip(d2_ObjektNameTable[v8->type.u16 * 2]);
						}
					}
				label_527db2:
					if (d2_InteriorBuilding) {
						v7 = 0;
						v8 = 0;
						v9 = 0;
						bp = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *d2_InteriorBuilding];
						v8 = 0;
						v9 = 0;
						for (v7 = 0; v7 < 0x40; v7++) {
							if (bp->components[v7] != 0xffff) {
								id = bp->components[v7] & 0x7fff;
								if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind == 2 ||
									 ((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind == 6) &&
									id != 0xfd) {
									if (v9 == v6) {
										v8 = gm_QueryEntities(*(int*) (d2_InteriorBuilding + 0x5d), 1, 0, id);
										break;
									}
									v9++;
								}
							}
						}
						if (io_LeftButtonPressed) {
							if (!v8) {
								goto done;
							}
							if ((!sv_SelectedBuilding ||
								 (v8->type.u16 != *(unsigned short*) sv_SelectedBuilding &&
								  d2_DispatchTutorialEvent(0x19, (int) d2_InteriorBuilding, 0, v8->type.u16) == 1)) &&
								gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0) {
								if (!(((int (*)(int a, int b, void* c, int d)
									  ) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, (int) d2_InteriorBuilding, v8, 0) &
									  0x4000)) {
									goto done;
								}
								d2_EnterBuildingObjekt((int) d2_InteriorBuilding, v8->entity_id.s32, (int) str_empty);
								goto done;
							}
						}
						if (v8) {
							d2_SetMouseTooltip(d2_ObjektNameTable[v8->type.u16 * 2]);
						}
					}
				}
			}
		}
	}
done:
	d2_GroundplanDirtyFlag = 0;
}
unsigned char _dpad_773de8[2156];
unsigned char _dpad_7f4cc0[401] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
unsigned char _dpad_14a579c[8740];
unsigned char _dpad_14a79c0[17000];
