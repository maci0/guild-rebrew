#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
int ai_SelectDrohenTarget(char* e, void* a, void* b);
float gm_RandomFloat01(void);

/* ADDRESS: GOLD 0x0049ce40 */
/* ADDRESS: GOLDTL 0x0049c880 */
/* ADDRESS: GOLDDETL 0x0048b2c0 */
/* ADDRESS: GOLDDE 0x0049ce50 */
int ai_StartDrohen(int a0, unsigned short* a1, int a2, int* a3, int* a4)
{
	int secondary_command[6];
	int primary_command[6];
	float duel_score;
	int method;
	char* p;
	char kind;

	(void) a0;
	if (a2 == 0) {
		p = (char*) a1;
		kind = p[2];
		if (*(char**) (p + 0x170) == 0) {
			if (kind != 3) {
				*(unsigned char*) primary_command = 5;
				primary_command[1] = 4;
				primary_command[2] = 1;
				*(unsigned char*) secondary_command = 0;
				secondary_command[1] = 0;
				secondary_command[2] = 0;
				method = ai_SelectBestMethod(0x28, *a1, 1, primary_command, secondary_command);
				if (method != 0) {
					memcpy(a3, primary_command, sizeof(primary_command));
					memcpy(a4, secondary_command, sizeof(secondary_command));
				}
				return method;
			}
			if ((p[0x1e8] & 4) == 0) {
				return 0;
			}
		}
		else if (kind == 3) {
			if ((p[0x1e8] & 4) == 0) {
				return 0;
			}
		}
		else if (gm_QueryEntities(*(int*) (*(char**) (p + 0x170) + 0x5d), 2, 6, 0, 0x15) == 0) {
			*(unsigned char*) primary_command = 2;
			primary_command[1] = 0x15;
			primary_command[2] = 1;
			*(float*) &primary_command[5] = 0.44f;
			*(unsigned char*) secondary_command = 4;
			secondary_command[1] = *(int*) (*(char**) (p + 0x170) + 1);
			secondary_command[2] = 1;
			method = ai_SelectBestMethod(0x28, *a1, 1, primary_command, secondary_command);
			if (method != 0) {
				memcpy(a3, primary_command, sizeof(primary_command));
				memcpy(a4, secondary_command, sizeof(secondary_command));
			}
			return method;
		}
		memset(primary_command, 0, sizeof(primary_command));
		memset(secondary_command, 0, sizeof(secondary_command));
		if (ai_SelectDrohenTarget(p, primary_command, secondary_command) == 0) {
			return 0;
		}
		{
			char* targetEnt = (char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[secondary_command[4]];
			duel_score = gm_CalcSkillDuelScore(p, targetEnt, 4);
		}
		if (!(gm_RandomFloat01() + duel_score >= 1.0f)) {
			*(unsigned char*) primary_command = 4;
			primary_command[1] = 3;
			primary_command[2] = 1;
			*(float*) &primary_command[5] = 0.0f;
			*(unsigned char*) secondary_command = 0;
			secondary_command[1] = 0;
			secondary_command[2] = 0;
			method = ai_SelectBestMethod(0x28, *a1, 0, primary_command, secondary_command);
			if (method != 0) {
				memcpy(a3, primary_command, sizeof(primary_command));
				memcpy(a4, secondary_command, sizeof(secondary_command));
			}
			return method;
		}
		memcpy(a3, primary_command, sizeof(primary_command));
		memcpy(a4, secondary_command, sizeof(secondary_command));
		return 0x28;
	}
	return 0;
}
