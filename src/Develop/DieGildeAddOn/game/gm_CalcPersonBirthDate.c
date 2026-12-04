#include "Develop/DieGildeAddOn/game/entity_slot.h"
int __cdecl gm_PackGameTime(int* src, char* dst);

#pragma pack(push, 1)
typedef struct {
	int a;
	int b;
	short c;
} GM_PACKED_BIRTH_TIME;
#pragma pack(pop)

/* ADDRESS: GOLDTL 0x00509120 */
/* ADDRESS: GOLDDE 0x004f42a0 */
int __cdecl gm_CalcPersonBirthDate(ENTITY_SLOT* person, char* outDate)
{
	int gameTime[4];
	char packed[12];
	unsigned int seed;
	int age;

	if (person->health.c != 0) {
		return 0;
	}
	age = person->season_born;
	gameTime[0] = age;
	gm_PackGameTime(gameTime, packed);
	seed = *(short*) (packed + 2) ^ person->f_30;
	packed[1] = (char) ((unsigned int) ((seed >> 3) % 7 + age % 0x13) % 0xc + 1);
	packed[0] = (char) ((seed >> 5) % 0x1c + 1);
	*(GM_PACKED_BIRTH_TIME*) outDate = *(GM_PACKED_BIRTH_TIME*) packed;
	return 1;
}
