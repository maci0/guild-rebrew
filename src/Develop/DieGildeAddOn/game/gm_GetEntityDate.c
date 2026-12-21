/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

#pragma pack(push, 2)
struct blk14_509050 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
	unsigned char day;
	unsigned char month;
	short year;
	int time;
	short rest;
} PACKED_TIME509050;
#pragma pack(pop)

void gm_PackGameTime(int* src, char* dst);

/* ADDRESS: GOLD 0x506000 */
/* ADDRESS: GOLDTL 0x00509050 */
/* ADDRESS: GOLDDETL 0x004f41d0 */
/* ADDRESS: GOLDDE 0x00506000 */
void gm_GetEntityDate(ENTITY_SLOT* entity, PACKED_TIME509050* out)
{
	struct blk14_509050 time;
	PACKED_TIME509050 packed;
	unsigned int seed;
	int year;

	time = *(struct blk14_509050*) &gm_GameTime;
	year = time.a;
	if (entity->health.c == 0) {
		year = entity->season_born;
	}
	year -= entity->profession_type;
	time.a = year;
	gm_PackGameTime(&time.a, (char*) &packed);
	seed = entity->f_30 ^ packed.year;
	packed.month = (((seed >> 3) % 13 + year % 11) % 12 + 1);
	packed.day = ((seed >> 5) % 28 + 1);
	*out = packed;
}
