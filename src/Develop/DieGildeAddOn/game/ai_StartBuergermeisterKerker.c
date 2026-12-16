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
extern int gm_ResolveEntityById(void** dynamic, void** existing, void** static_ptr, int entity_id);
extern int gm_SumQueryEntryValues(int a0, unsigned char a1);
extern unsigned short gm_RandomMod(int a0);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building);
extern float gm_GetCityStatsSummary(float* a0);

/* ADDRESS: GOLDTL 0x0049dd90 */
/* ADDRESS: GOLDDE 0x0048c7c0 */
int ai_StartBuergermeisterKerker(
	int a0,
	unsigned short* actor,
	int unused_context,
	Msg_49dd90* primary_method_output,
	Msg_49dd90* secondary_method_output
)
{
	BUILDING_RECORD* targetEntity;
	float city_stats[10];
	Msg_49dd90 secondary_method_input;
	Msg_49dd90 primary_method_input;
	int target_entity_id;
	int upgrade_item_type;
	int upgrade_container_id;
	int result;
	int treasury_value;
	int next_building_type;
	int upgrade_random_roll;
	char* treasury;
	int next_building_value;
	int filterLo;
	int filterHi;

	gm_FindPublicTreasury(1);
	filterHi = 0;
	filterLo = 0x40;
	if (primary_method_output != 0 && *(unsigned char*) ((char*) actor + 0x166) == 0xf &&
		primary_method_output->type == 0 &&
		(a0 == 0 || (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id == 7 ||
		 (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id == 6)) {
		if (((int (*)(
				unsigned short* a0,
				int actor,
				int unused_context,
				int primary_method_output,
				int secondary_method_output,
				float a5,
				int* a6
			)) ai_FindEntityInFavorRange)(actor, 2, filterLo, filterHi, 0, 100.0f, &target_entity_id) == 0) {
			return 0;
		}
		gm_ResolveEntityById((void**) &targetEntity, 0, 0, target_entity_id);
		if (targetEntity == 0) {
			return 0;
		}
		treasury = (char*) gm_FindPublicTreasury(1);
		if (treasury == 0) {
			return 0;
		}
		treasury_value = gm_SumQueryEntryValues(((OBJECT_INSTANCE*) treasury)->children, gm_ActiveTownIndex);
		if ((targetEntity->state_flags.c[0] & 4) == 0) {
			if ((int) targetEntity->condition_percent.c < (gm_RandomMod(0x40) + 0x25)) {
				primary_method_input.b = 1;
				primary_method_input.a = targetEntity->entity_id.s32;
				primary_method_input.type = 4;
				if (targetEntity->condition_percent.c < '!') {
					primary_method_input.d = 0x32;
				}
				else {
					primary_method_input.d = ((targetEntity->condition_percent.c >= 'B') - 1 & 0x14) + 10;
				}
				secondary_method_input.type = 1;
				secondary_method_input.a = ((OBJECT_INSTANCE*) treasury)->entity_id.s32;
				secondary_method_input.b = treasury_value;
				secondary_method_input.d = 1;
				result = ai_SelectBestMethod(
					0xf,
					(unsigned short) *actor,
					0,
					&primary_method_input,
					&secondary_method_input
				);
				if (result != 0) {
					goto copy_selected_methods;
				}
			}
		}
		result = ((
			int (*)(void* a0, void* actor, char* unused_context, int primary_method_output)
		) ai_FindMissingBuildingUpgrade)(&upgrade_item_type, &upgrade_container_id, (char*) targetEntity, 0);
		if (result != 0) {
			primary_method_input.type = 2;
			primary_method_input.a = upgrade_item_type;
			primary_method_input.b = 1;
			if (upgrade_container_id != -1) {
				secondary_method_input.type = 1;
				secondary_method_input.a = upgrade_container_id;
			}
			else {
				secondary_method_input.type = 4;
				secondary_method_input.a = targetEntity->entity_id.s32;
			}
			secondary_method_input.b = 1;
			secondary_method_input.value = 0.44f;
			result =
				ai_SelectBestMethod(0x15, (unsigned short) *actor, 1, &primary_method_input, &secondary_method_input);
		}
		if (result != 0) {
		copy_selected_methods:
			memcpy(primary_method_output, &primary_method_input, sizeof(primary_method_input));
			memcpy(secondary_method_output, &secondary_method_input, sizeof(secondary_method_input));
			return result;
		}
		if ((targetEntity->state_flags.c[0] & 0x41) == 0) {
			gm_GetCityStatsSummary(city_stats);
			if (targetEntity->type.c != 0x11) {
				if (targetEntity->type.c != 0x12) {
					return 0;
				}
				next_building_type = 0x13;
				upgrade_random_roll = gm_RandomMod(0x400);
				if ((float) upgrade_random_roll + city_stats[6] < 5000.0f) {
					return 0;
				}
			}
			else {
				next_building_type = 0x12;
				upgrade_random_roll = gm_RandomMod(0x200);
				if ((float) upgrade_random_roll + city_stats[6] < 1250.0f) {
					return 0;
				}
			}
			next_building_value = gm_GetTypeProductValue(next_building_type);
			if ((float) next_building_value * 0.4f > (float) treasury_value) {
				return 0;
			}
			primary_method_output->type = 4;
			primary_method_output->a = next_building_type;
			primary_method_output->b = 1;
			primary_method_output->d = 0;
			secondary_method_output->type = 4;
			secondary_method_output->a = targetEntity->entity_id.s32;
			secondary_method_output->b = 1;
			secondary_method_output->d = 0;
			return 0x3c;
		}
	}
	return 0;
}
