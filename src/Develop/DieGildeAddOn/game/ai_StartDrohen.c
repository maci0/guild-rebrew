#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
int ai_SelectDrohenTarget(char* e, void* a, void* b);
float gm_RandomFloat01(void);

/* ADDRESS: GOLD 0x0049ce40 */
/* ADDRESS: GOLDTL 0x0049c880 */
/* ADDRESS: GOLDDE 0x0048b2c0 */
int ai_StartDrohen(int a0, unsigned short* a1, int a2, int* a3, int* a4)
{
	int v8[6];
	int v7[6];
	float v9;
	int method;
	char* p;
	char kind;

	(void) a0;
	if (a2 == 0) {
		p = (char*) a1;
		kind = p[2];
		if (*(char**) (p + 0x170) == 0) {
			if (kind != 3) {
				*(unsigned char*) v7 = 5;
				v7[1] = 4;
				v7[2] = 1;
				*(unsigned char*) v8 = 0;
				v8[1] = 0;
				v8[2] = 0;
				method = ai_SelectBestMethod(0x28, *a1, 1, v7, v8);
				if (method != 0) {
					memcpy(a3, v7, sizeof(v7));
					memcpy(a4, v8, sizeof(v8));
				}
				return method;
			}
			if ((p[0x1e8] & 4) == 0) {
				return 0;
			}
		} else if (kind == 3) {
			if ((p[0x1e8] & 4) == 0) {
				return 0;
			}
		} else if (gm_QueryEntities(*(int*) (*(char**) (p + 0x170) + 0x5d), 2, 6, 0, 0x15) == 0) {
			*(unsigned char*) v7 = 2;
			v7[1] = 0x15;
			v7[2] = 1;
			*(float*) &v7[5] = 0.44f;
			*(unsigned char*) v8 = 4;
			v8[1] = *(int*) (*(char**) (p + 0x170) + 1);
			v8[2] = 1;
			method = ai_SelectBestMethod(0x28, *a1, 1, v7, v8);
			if (method != 0) {
				memcpy(a3, v7, sizeof(v7));
				memcpy(a4, v8, sizeof(v8));
			}
			return method;
		}
		memset(v7, 0, sizeof(v7));
		memset(v8, 0, sizeof(v8));
		if (ai_SelectDrohenTarget(p, v7, v8) == 0) {
			return 0;
		}
		{
			char* targetEnt = (char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[v8[4]];
			v9 = gm_CalcSkillDuelScore(p, targetEnt, 4);
		}
		if (!(gm_RandomFloat01() + v9 >= 1.0f)) {
			*(unsigned char*) v7 = 4;
			v7[1] = 3;
			v7[2] = 1;
			*(float*) &v7[5] = 0.0f;
			*(unsigned char*) v8 = 0;
			v8[1] = 0;
			v8[2] = 0;
			method = ai_SelectBestMethod(0x28, *a1, 0, v7, v8);
			if (method != 0) {
				memcpy(a3, v7, sizeof(v7));
				memcpy(a4, v8, sizeof(v8));
			}
			return method;
		}
		memcpy(a3, v7, sizeof(v7));
		memcpy(a4, v8, sizeof(v8));
		return 0x28;
	}
	return 0;
}
