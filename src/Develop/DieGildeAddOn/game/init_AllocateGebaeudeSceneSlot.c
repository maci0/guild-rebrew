#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d3/d3_object.h"


#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
extern signed char d3_BuildingCategorySceneIndices[];
extern unsigned char* d2_InteriorBuilding;

/* SIZE 0x3e0 */
struct s_fd7ba0 {
	char name[0x3d5];
	char used;
	char pad[0xa];
};

extern struct s_fd7ba0 d3_Universes[];

void __cdecl init_LoadBuildingScene(int);

/* Twin of GOLDTL 0x5155e0; the GOLD slot records are 0x3e0 bytes, not 0x3dc. */
/* ADDRESS: GOLD 0x00511e90 */
int __cdecl init_AllocateGebaeudeSceneSlot(unsigned char* e)
{
	int k;
	int r;

	k = ((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*e].category;
	if ((d3_BuildingCategorySceneIndices)[k] == -1) {
		if (e == d2_InteriorBuilding || *e == 0x1e) {
			init_LoadBuildingScene(*e);
		} else {
			r = d3_FindFreeSceneContext();
			if (r == -1) {
				return r;
			}
			(d3_BuildingCategorySceneIndices)[k] = r;
			d3_Universes[r].used = 1;
			strcpy((char*)&d3_Universes[r],
				(char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*e] + 1);
		}
	}
	return (d3_BuildingCategorySceneIndices)[k];
}
#else
typedef struct D3_UNIVERSE_VIEW {
	char name[0x3d5];
	unsigned char verwendet;
	char unbekannt_3d6[6];
} D3_UNIVERSE_VIEW;

extern unsigned char* lpGebaeudePROT;
extern signed char d3_BuildingCategorySceneIndices[];
extern unsigned char* d2_InteriorBuilding;
extern char d3_Universes[];

void __cdecl init_LoadGebaeudeScene(int);

/* ADDRESS: GOLDTL 0x005155e0 */
/* ADDRESS: GOLDDE 0x00500050 */
int __cdecl init_AllocateGebaeudeSceneSlot(unsigned char* e)
{
	int k;
	int r;

	k = ((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*e].category;
	if ((d3_BuildingCategorySceneIndices)[k] == -1) {
		if (e == d2_InteriorBuilding || *e == 0x1e) {
			init_LoadGebaeudeScene(*e);
		} else {
			r = d3_FindFreeSceneContext();
			if (r == -1) {
				return r;
			}
			(d3_BuildingCategorySceneIndices)[k] = r;
			((D3_UNIVERSE_VIEW*)d3_Universes)[r].verwendet = 1;
			strcpy((char*)&((D3_UNIVERSE_VIEW*)d3_Universes)[r],
				(char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*e] + 1);
		}
	}
	return (d3_BuildingCategorySceneIndices)[k];
}
#endif
