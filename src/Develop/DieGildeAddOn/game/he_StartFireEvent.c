/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

char* gm_StartFilteredEntitySearch(int, ...);
char* gm_AddObjekt(void);
int gm_CheckEntityType(char*);
int gm_IsWarehouse(char*);
unsigned short gm_RandomMod(unsigned short);
void d3_TransformPoint(char*, char*, float*);
/* clang-format off */
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x005528f0 */
/* ADDRESS: GOLDDE 0x005642e0 */
void he_StartFireEvent(char* u)
{
	unsigned short n;
	unsigned short m;
	float targetPos[4];
	float sourcePos[4];
	char* list[0x100];
	char* e;
	char* t;
	char* pick;
	int i;

	n = 0;
	m = 1;
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		t = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) e];
		if (gm_CheckEntityType(e) == 0 && gm_IsWarehouse(e) == 0 && *(char**) (e + 0x61) != 0 &&
			((char) (((BUILDING_PROTOTYPE*) t)->category)) != 3) {
			list[n++] = e;
		}
	}
	for (i = 0; i < 15; i++) {
		((int*) (u + 0xb0))[i] = -1;
	}
	if (*(int*) (u + 0xac) == -1) {
		pick = list[gm_RandomMod(n)];
		*(int*) (u + 0xac) = *(int*) (pick + 1);
	}
	else {
		pick = gm_StartFilteredEntitySearch(1, 1, *(int*) (u + 0xac));
	}
	for (i = 0; i < n && m < 0x10; i++) {
		e = list[i];
		d3_TransformPoint(*(char**) (e + 0x61), *(char**) (e + 0x61) + 0x4c, sourcePos);
		d3_TransformPoint(*(char**) (pick + 0x61), *(char**) (pick + 0x61) + 0x4c, targetPos);
		if (e != pick && CompareVector3WithinTolerance(sourcePos, targetPos, *(int*) (u + 0xf0)) != 0) {
			((int*) (u + 0xac))[m++] = *(int*) (e + 1);
		}
	}
	*(int*) (u + 0xec) = *(int*) (pick + 1);
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	if (*(unsigned short*) (u + 0x56) > 0x14) {
		*(unsigned short*) (u + 0x56) = gm_RandomMod(10) + 8;
		(*(int*) (u + 0x52))++;
	}
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	if (*(unsigned short*) (u + 0x56) < 7) {
		*(unsigned short*) (u + 0x56) = gm_RandomMod(10) + 8;
	}
}
