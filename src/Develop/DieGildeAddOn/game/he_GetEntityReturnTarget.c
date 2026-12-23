/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"

#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
int gm_GetSeason(int*);
void sim_SetSyncParams(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDTL 0x00566fa0 */
/* Timed action 0x3a (HE_SIM_PERSONAL) START: start = now, due = today 06:15:00. */
/* ADDRESS: GOLDDETL 0x0054cfe0 */
/* ADDRESS: GOLDDE 0x0055e9d0 */
/* ADDRESS: GOLD 0x0055ecc0 */
void he_StartSimPersonal(char* h)
{
	*(int*) (h + 0xb0) = 3;
	*(int*) (h + 0xac) = 0;
	gm_GetSeason((int*) &gm_GameTime);
	*(pos14_7f4c00*) (h + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (h + 0x44) = gm_GameTime;
	sim_SetSyncParams((pos14_7f4c00*) (h + 0x52), 6, 0xf, 0);
}

int gm_CheckEntityType(char*);
char* gm_FindBuildingPrimarySlot(char*);
char* gm_QueryEntities(int, int, int, int);

/* ADDRESS: GOLDDETL 0x0054d070 */
/* ADDRESS: GOLDDE 0x0055ea60 */
int he_GetEntityReturnTarget(char* h, int* out1, int* out2)
{
	int id;
	char* q;
	unsigned char k;

	id = -1;
	if (h == 0 || h[2] == 0xd || h[2] == 0xe || *(char**) (h + 0x16c) == 0 || *(char**) (h + 0x184) == 0) {
		return 0;
	}
	k = h[0x180];
	if (k == 0x3f || k == 0x40 || k == 0x48 || k == 0x3c || k == 0x49 || k == 0x44 || k == 0x62 || k == 0x61 ||
		k == 0x65 || k == 0x64 || k == 0x14 || k == 0x75 || k == 0x1a || k == 0x18 || k == 0xa1) {
		return 0;
	}
	if (h[0x1b1] != 0) {
		return 0;
	}
	if (gm_CheckEntityType(*(char**) (h + 0x16c)) == 0) {
		if (*(int*) (*(char**) (h + 0x184) + 0x2c) == *(int*) (*(char**) (h + 0x16c) + 1) ||
			(q = gm_FindBuildingPrimarySlot(*(char**) (h + 0x16c))) == 0) {
			return 0;
		}
	}
	else {
		if (h[0x180] == 3 || h[0x180] == 8 || h[0x180] == 9) {
			q = gm_QueryEntities(*(int*) (*(char**) (h + 0x16c) + 0x5d), 1, 0, 0x37);
		}
		else {
			q = gm_QueryEntities(*(int*) (*(char**) (h + 0x16c) + 0x5d), 1, 0, 0xfd);
		}
		if (q == 0) {
			goto out;
		}
		if (((OBJECT_INSTANCE*) q)->entity_id.s32 == *(int*) (*(char**) (h + 0x184) + 0x30)) {
			return 0;
		}
		if (((OBJECT_INSTANCE*) q)->type.s16 == 0xfd) {
			goto out;
		}
	}
	id = ((OBJECT_INSTANCE*) q)->entity_id.s32;
out:
	*out1 = *(int*) (*(char**) (h + 0x16c) + 1);
	*out2 = id;
	return 1;
}
