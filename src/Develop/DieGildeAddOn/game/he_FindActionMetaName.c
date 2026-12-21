/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x20 */
typedef struct {
	int kind;
	char name[16];
	int timed;
	char pad18[8];
} Job;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern s_7e2ac0 he_ActionJobNames[48];
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];

int gm_GetSeason(int* stamp);

/* ADDRESS: GOLDDETL 0x005194a0 */
/* ADDRESS: GOLDDE 0x0052b3c0 */
int he_FindActionMetaName(char* ent, int owner, char* out)
{
	int hour;
	int i;
	float t;

	hour = gm_GetSeason(&(*(int*) &gm_GameTime));
	for (i = 0; ((Job*) he_ActionJobNames)[i].kind != 0; i++) {
		if (((Job*) he_ActionJobNames)[i].kind == *(unsigned char*) (ent + 0x180)) {
			if ((*(unsigned int*) (ent + 0x1cc) & 0x1000000) != 0) {
				break;
			}
			if (*(int*) (ent + 0x16c) != owner) {
				break;
			}
			if (((Job*) he_ActionJobNames)[i].timed != 0) {
				t = ((*(int*) &gm_GameTimeHour) & 0xffff);
				if (!(t < gm_BuildingCloseHours[hour])) {
					break;
				}
				if (!(t >= gm_BuildingOpenHours[hour])) {
					break;
				}
			}
			strcpy(out, ((Job*) he_ActionJobNames)[i].name);
			return 1;
		}
	}
	return 0;
}
