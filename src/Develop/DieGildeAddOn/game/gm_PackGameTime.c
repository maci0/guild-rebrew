#include "Develop/DieGildeAddOn/game/entity_slot.h"

/* ADDRESS: GOLDTL 0x00500d60 */
/* ADDRESS: GOLDDETL 0x004ec4a0 */
/* ADDRESS: GOLDDE 0x004fe2c0 */
void gm_PackGameTime(int* src, char* dst)
{
	*(short*) (dst + 2) = (short) *src + 0x578;
	dst[1] = (char) (*src % 4) * 3 + 1;
	dst[0] = 1;
	dst[4] = ((char*) src)[4];
	dst[5] = ((char*) src)[6];
	*(int*) (dst + 6) = *(int*) ((char*) src + 0xa);
}

#pragma pack(push, 1)
typedef struct {
	int a;
	int b;
	short c;
} GM_PACKED_BIRTH_TIME;
#pragma pack(pop)

/* ADDRESS: GOLDTL 0x00509120 */
/* ADDRESS: GOLDDETL 0x004f42a0 */
/* ADDRESS: GOLDDE 0x005060d0 */
int gm_CalcPersonBirthDate(ENTITY_SLOT* person, char* outDate)
{
	int gameTime[4];
	char packed[12];
	unsigned int seed;
	int age;

	if (person->health.c != 0) {
		return 0;
	}
	gameTime[0] = person->season_born;
	age = gameTime[0];
	gm_PackGameTime(gameTime, packed);
	seed = *(short*) (packed + 2) ^ person->f_30;
	packed[1] = (((seed >> 3) % 7 + age % 0x13) % 0xc + 1);
	packed[0] = ((seed >> 5) % 0x1c + 1);
	*(GM_PACKED_BIRTH_TIME*) outDate = *(GM_PACKED_BIRTH_TIME*) packed;
	return 1;
}
