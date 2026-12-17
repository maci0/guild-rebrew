/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#pragma pack(push, 1)

/* SIZE 0x2d */
#pragma pack(pop)

int gm_FindStraftatId(unsigned int key, int start, int* out)
{
	int i;

	i = gm_FindStraftatIndex(key, start);
	if (i >= 0) {
		*out = cm_CrimeRecords[i].id;
	}
	return i;
}
