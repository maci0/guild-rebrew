/* clang-format off */
#include <string.h>

#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

char* gm_StartFilteredEntitySearch(int, int, ...);
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
int gm_CheckEntityType(char*);
int gm_IsWarehouse(char*);
unsigned short gm_RandomMod(unsigned short);
/* clang-format off */
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x005538c0 */
/* ADDRESS: GOLDDE 0x005652b0 */
void he_StartWeatherStorm(char* u)
{
	int i;
	unsigned short k;
	char* list[0x100];
	char* e;
	char* p;
	unsigned short n;

	n = 0;
	k = 1;
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(e) == 0 && gm_IsWarehouse(e) == 0 && *(char**) (e + 0x61) != 0) {
			list[n++] = e;
		}
	}
	memset(u + 0xb0, 0xff, 0x3c);
	if (*(int*) (u + 0xac) == -1) {
		p = list[gm_RandomMod(n)];
		*(int*) (u + 0xac) = *(int*) (p + 1);
	}
	else {
		p = gm_StartFilteredEntitySearch(1, 1, *(int*) (u + 0xac));
	}
	for (i = 0; i < n; i++) {
		if (k >= 0x10) {
			break;
		}
		e = list[i];
		if (e != p && CompareVector3WithinTolerance(
						  (float*) (*(char**) (e + 0x61) + 0x4c),
						  (float*) (*(char**) (p + 0x61) + 0x4c),
						  *(int*) (u + 0xf0)
					  ) != 0) {
			*(int*) (u + 0xac + k++ * 4) = *(int*) (e + 1);
		}
	}
	*(int*) (u + 0x100) = 0;
	*(int*) (u + 0x104) = 0;
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
}
