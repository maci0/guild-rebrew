#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>

/* SIZE 0x18 */
typedef struct {
	unsigned char type;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float value;
} Msg_49dd90;

extern int gm_FindPublicTreasury(int a0);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
extern int gm_ResolveEntityById(void** a0, void** a1, void** a2, int a3);
extern int gm_SumQueryEntryValues(int a0, unsigned char a1);
extern unsigned short gm_RandomMod(int a0);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building);
extern float gm_GetCityStatsSummary(float* a0);

/* ADDRESS: GOLDTL 0x0049dd90 */
/* ADDRESS: GOLDDE 0x0048c7c0 */
int ai_StartBuergermeisterKerker(int a0, unsigned short* a1, int a2, Msg_49dd90* a3, Msg_49dd90* a4)
{
	BUILDING_RECORD* targetEntity;
	float v15[10];
	Msg_49dd90 v11;
	Msg_49dd90 v12;
	int v9;
	int v14;
	int v13;
	int v6;
	int v7;
	int v19;
	int rv;
	char* v6p;
	int v20;
	int filterLo;
	int filterHi;

	gm_FindPublicTreasury(1);
	filterHi = 0;
	filterLo = 0x40;
	if (a3 != 0 && *(unsigned char*) ((char*) a1 + 0x166) == 0xf && a3->type == 0 &&
		(a0 == 0 || (char) ((const ENTITY_RECORD_VIEW*) a1)->current_drive_id == 7 ||
		 (char) ((const ENTITY_RECORD_VIEW*) a1)->current_drive_id == 6)) {
		if (((int (*)(unsigned short* a0, int a1, int a2, int a3, int a4, float a5, int* a6))
				 ai_FindEntityInFavorRange)(a1, 2, filterLo, filterHi, 0, 100.0f, &v9) == 0) {
			return 0;
		}
		gm_ResolveEntityById((void**) &targetEntity, 0, 0, v9);
		if (targetEntity == 0) {
			return 0;
		}
		v6p = (char*) gm_FindPublicTreasury(1);
		if (v6p == 0) {
			return 0;
		}
		v7 = gm_SumQueryEntryValues(((OBJECT_INSTANCE*) v6p)->children, gm_ActiveTownIndex);
		if ((targetEntity->state_flags.c[0] & 4) == 0) {
			if ((int) targetEntity->condition_percent.c < (gm_RandomMod(0x40) + 0x25)) {
				v12.b = 1;
				v12.a = targetEntity->entity_id.s32;
				v12.type = 4;
				if (targetEntity->condition_percent.c < '!') {
					v12.d = 0x32;
				}
				else {
					v12.d = ((targetEntity->condition_percent.c >= 'B') - 1 & 0x14) + 10;
				}
				v11.type = 1;
				v11.a = ((OBJECT_INSTANCE*) v6p)->entity_id.s32;
				v11.b = v7;
				v11.d = 1;
				v6 = ai_SelectBestMethod(0xf, (unsigned short) *a1, 0, &v12, &v11);
				if (v6 != 0) {
					goto label_49df97;
				}
			}
		}
		v6 = ((int (*)(void* a0, void* a1, char* a2, int a3))
				  ai_FindMissingBuildingUpgrade)(&v14, &v13, (char*) targetEntity, 0);
		if (v6 != 0) {
			v12.type = 2;
			v12.a = v14;
			v12.b = 1;
			if (v13 != -1) {
				v11.type = 1;
				v11.a = v13;
			}
			else {
				v11.type = 4;
				v11.a = targetEntity->entity_id.s32;
			}
			v11.b = 1;
			v11.value = 0.44f;
			v6 = ai_SelectBestMethod(0x15, (unsigned short) *a1, 1, &v12, &v11);
		}
		if (v6 != 0) {
		label_49df97:
			memcpy(a3, &v12, sizeof(v12));
			memcpy(a4, &v11, sizeof(v11));
			return v6;
		}
		if ((targetEntity->state_flags.c[0] & 0x41) == 0) {
			gm_GetCityStatsSummary(v15);
			if (targetEntity->type.c != 0x11) {
				if (targetEntity->type.c != 0x12) {
					return 0;
				}
				v19 = 0x13;
				rv = gm_RandomMod(0x400);
				if ((float) rv + v15[6] < 5000.0f) {
					return 0;
				}
			}
			else {
				v19 = 0x12;
				rv = gm_RandomMod(0x200);
				if ((float) rv + v15[6] < 1250.0f) {
					return 0;
				}
			}
			v20 = gm_GetTypeProductValue(v19);
			if ((float) v20 * 0.4f > (float) v7) {
				return 0;
			}
			a3->type = 4;
			a3->a = v19;
			a3->b = 1;
			a3->d = 0;
			a4->type = 4;
			a4->a = targetEntity->entity_id.s32;
			a4->b = 1;
			a4->d = 0;
			return 0x3c;
		}
	}
	return 0;
}
