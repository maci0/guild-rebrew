#include "game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	short id;
	char pad2[0x16a];
	int f16c;
	int f170;
	char pad174[8];
	int f17c;
	char pad180[4];
	int f184;
	char pad188[0x21c - 0x188];
} Ent525670;
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
extern unsigned short * lpObjekteINST;
extern char gm_InWorldHud;
#endif
extern int gm_LookupEntityRecordById(int);
extern int gm_StartFilteredEntitySearch(int, int, int);
extern int gm_ResolveEntityById(int*, int, int, int);
extern int gm_FindRecordById(int);
extern int he_StartHandlungSearch(int, int, int);
extern int gm_SearchTable67(int);
extern int cut_FindCutsceneById(int);
extern void d3_SelectSceneContext(int, int);
extern void d3_UpdateBuildStageMeshes(char*);
extern char *gm_CityEntity, *gm_MarketEntity;
extern int g_773d8c;
/* Reload the whole world state after a new game starts.  Every master record
 * of the type table is released and reallocated, the entity list is relinked
 * from the owner chains of the loaded objects, every live game object runs its
 * per-kind reset handler, and the remaining reference tables are rebuilt. */
/* ADDRESS: GOLDTL 0x00525670 */
/* ADDRESS: GOLD 0x005206e0 */
/* ADDRESS: GOLDDE 0x0050e940 */
unsigned int gm_RebuildLoadedReferences(void)
{
	char* p;
	char* r;
	Ent525670* e;
	char* obj;
	char* rec;
	int* q;
	int savedContext;
	int v5;
	int outs[3];
	int v9;
	int v10;
	unsigned char kind;

	gm_CityEntity = (char*) gm_LookupEntityRecordById((int) gm_CityEntity);
	if (!gm_CityEntity) {
		return 0;
	}
	gm_MarketEntity = (char*) gm_StartFilteredEntitySearch(1, 5, 10);
	if (ls_SaveVersion >= 0x10017) {
		for (p = (char*) 0x773db4; (int) p < 0x773dd4; p += 4) {
			*(int*) p = gm_LookupEntityRecordById(*(int*) p);
		}
	}
	p = (char*) 0x7f4e10;
	do {
		e = (Ent525670*) (p - 0x170);
		if ((unsigned short) e->id != 0xffff) {
			if (e->f16c == -1) {
				e->f16c = 0;
			}
			else {
				gm_ResolveEntityById(&e->f16c, 0, 0, e->f16c);
			}
			if (e->f170 == -1) {
				e->f170 = 0;
			}
			else {
				gm_ResolveEntityById(&e->f170, 0, 0, e->f170);
			}
			v9 = e->f17c;
			if (v9 == -1) {
				e->f17c = 0;
			}
			else {
				e->f17c = he_StartHandlungSearch(1, 1, v9);
			}
			e->f184 = 0;
		}
	} while ((int) (p += 0x21c) < 0x85a210);
	v9 = 0;
	while (v9 < g_773d8c) {
		obj = (char*) (int) lpObjekteINST + v9 * 0x43;
		if (*(char*) ((int) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) ((OBJECT_INSTANCE*) obj)->type.u16]) ==
			0x1d) {
			*(unsigned int*) (obj + 0x24) = 0;
		}
		v5 = ((OBJECT_INSTANCE*) obj)->f_6.s32;
		if (v5 != -1 && gm_ResolveEntityById(&outs[0], &outs[1], &outs[2], v5)) {
			if (outs[0]) {
				v5 = ((BUILDING_RECORD*) outs[0])->f_5d.s32;
				if (!v5) {
					((BUILDING_RECORD*) outs[0])->f_5d.s32 = (int) obj;
				}
				else {
					v10 = *(int*) (v5 + 0x3f);
					while (v10) {
						v5 = v10;
						v10 = *(int*) (v5 + 0x3f);
					}
					*(int*) (v5 + 0x3f) = (int) obj;
				}
			}
			else if (outs[1]) {
				v5 = ((OBJECT_INSTANCE*) outs[1])->children;
				if (!v5) {
					((OBJECT_INSTANCE*) outs[1])->children = (int) obj;
				}
				else {
					v10 = *(int*) (v5 + 0x3f);
					while (v10) {
						v5 = v10;
						v10 = *(int*) (v5 + 0x3f);
					}
					*(int*) (v5 + 0x3f) = (int) obj;
				}
			}
			else {
				v5 = *(int*) (outs[2] + 0x178);
				if (!v5) {
					*(int*) (outs[2] + 0x178) = (int) obj;
				}
				else {
					v10 = *(int*) (v5 + 0x3f);
					while (v10) {
						v5 = v10;
						v10 = *(int*) (v5 + 0x3f);
					}
					*(int*) (v5 + 0x3f) = (int) obj;
				}
			}
		}
		v9++;
	}
	savedContext = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	for (r = (char*) 0x77e980; (int) r < 0x7d1980; r += 0x14c) {
		kind = *(unsigned char*) r;
		v5 = 0;
		if (!kind) {
			continue;
		}
		if (*(unsigned char*) r == 0x29 || *(unsigned char*) r == 0x2d || *(unsigned char*) r == 0x2f ||
			*(unsigned char*) r == 0x11 || *(unsigned char*) r == 0x25 || *(unsigned char*) r == 5 ||
			*(unsigned char*) r == 10 || *(unsigned char*) r == 0x26 || (*(unsigned char*) (r + 0x78) & 8)) {
			v9 = *(int*) (r + 0x70);
			if (v9 != v5) {
				*(int*) (r + 0x70) = v5;
				gm_InWorldHud = 2;
				if (kind == 0x11) {
					*(unsigned char*) (r + 0xf0) &= 0xef;
				}
				(*(void (**)(char*))(*(unsigned char*) r * 4 + 0x7dc440))(r);
				gm_InWorldHud = 0;
				*(int*) (r + 0x70) = v9;
			}
		}
		if (*(unsigned char*) r == 0xc) {
			continue;
		}
		if (*(unsigned char*) r == 0xd) {
			gm_ResolveEntityById(&outs[2], 0, 0, *(int*) (r + 0xb8));
			if (outs[2]) {
				d3_UpdateBuildStageMeshes(r);
			}
			continue;
		}
		if (*(unsigned char*) r == 0xf) {
			v9 = gm_FindRecordById(*(int*) (r + 0x10));
			if (v9) {
				*(char**) (v9 + 0x24) = r;
			}
			continue;
		}
		if (*(unsigned char*) r == 0x78) {
			*(int*) (r + 0xc8) = v5;
			*(int*) (r + 0xcc) = v5;
			continue;
		}
		if (*(unsigned char*) r == 0x76) {
			*(int*) (r + 0xb0) = v5;
			continue;
		}
		if (*(unsigned char*) r == 0x14) {
			gm_CountBuildingWorkers(r);
			*(unsigned char*) (r + 0xac) = *(unsigned char*) (r + 0x14) + *(unsigned char*) (r + 0x18);
		}
	}
	d3_SelectSceneContext(savedContext, 0);
	for (q = (int*) 0x7d2020; (int) q < 0x7dc420; q += 0x29) {
		v9 = *q;
		if (v9) {
			*q = he_StartHandlungSearch(1, 1, v9);
		}
	}
	for (rec = (char*) 0xfb5766; (int) rec < 0x1005766; rec += 10) {
		v9 = *(int*) rec;
		if (v9) {
			if (*(rec - 5) == 1) {
				*(int*) rec = gm_LookupEntityRecordById(v9);
			}
			if (*(rec - 5) == 3) {
				*(int*) rec = gm_FindRecordById(*(int*) rec);
			}
			if (*(rec - 5) == 2) {
				*(int*) rec = gm_SearchTable67(*(int*) rec);
			}
			if (*(rec - 5) == 9) {
				*(int*) rec = cut_FindCutsceneById(*(int*) rec);
			}
		}
	}
	gm_ResetWarehouseStock();
	return 1;
}
