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

/* SIZE 0x8 */
typedef struct F8_49dd90 {
	int filterLo;
	int filterHi;
} F8_49dd90;

extern int gm_FindPublicTreasury(int building_slot);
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
extern unsigned short gm_RandomMod(int modulus);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building);
extern float gm_GetCityStatsSummary(float* city_stats_out);

/* ADDRESS: GOLDTL 0x0049dd90 */
/* ADDRESS: GOLDDETL 0x0048c7c0 */
/* ADDRESS: GOLD 0x0049e350 */
/* ADDRESS: GOLDDE 0x0049e350 */
int ai_StartBuergermeisterKerker(
	int a0,
	unsigned short* actor,
	int unused_context,
	Msg_49dd90* primary_method_output,
	Msg_49dd90* secondary_method_output
)
{
	BUILDING_RECORD* targetEntity;
	int target_entity_id;
	int upgrade_item_type;
	int upgrade_container_id;
	int treasury_value;
	Msg_49dd90 secondary_method_input;
	Msg_49dd90 primary_method_input;
	float city_stats[10];
	OBJECT_INSTANCE* treasury;
	int next_building_type;
	int selected_method;
	F8_49dd90 building_filter;

	gm_FindPublicTreasury(1);
	building_filter.filterLo = 0x40;
	building_filter.filterHi = 0;
	if (unused_context != 0 || *((unsigned char*) actor + 0x166) != 0xf || primary_method_output->type != 0) {
		return 0;
	}
	if (a0 != 0 && (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id != 7 &&
		(char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id != 6) {
		return 0;
	}
	if (((int (*)(unsigned short* p, int kind, F8_49dd90 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(actor, 2, building_filter, 0, 100.0f, &target_entity_id) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) &targetEntity, 0, 0, target_entity_id);
	if (targetEntity == 0) {
		return 0;
	}
	treasury = (OBJECT_INSTANCE*) gm_FindPublicTreasury(1);
	if (treasury == 0) {
		return 0;
	}
	treasury_value = gm_SumQueryEntryValues(treasury->children, gm_ActiveTownIndex);
	if (!(targetEntity->state_flags.c[0] & 4)) {
		if (targetEntity->condition_percent.c < gm_RandomMod(0x40) + 0x25) {
			primary_method_input.type = 4;
			primary_method_input.a = targetEntity->entity_id.s32;
			primary_method_input.b = 1;
			if (targetEntity->condition_percent.c < 0x21) {
				primary_method_input.d = 50;
			}
			else {
				primary_method_input.d = targetEntity->condition_percent.c < 0x42 ? 30 : 10;
			}
			secondary_method_input.type = 1;
			secondary_method_input.a = treasury->entity_id.s32;
			secondary_method_input.b = treasury_value;
			secondary_method_input.d = 1;
			selected_method = ai_SelectBestMethod(0xf, *actor, 0, &primary_method_input, &secondary_method_input);
			if (selected_method != 0) {
				*primary_method_output = primary_method_input;
				*secondary_method_output = secondary_method_input;
				return selected_method;
			}
		}
	}
	if (((int (*)(int* out_item, int* out_container, char* building, int flags))
			 ai_FindMissingBuildingUpgrade)(&upgrade_item_type, &upgrade_container_id, (char*) targetEntity, 0) != 0) {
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
		selected_method = ai_SelectBestMethod(0x15, *actor, 1, &primary_method_input, &secondary_method_input);
		if (selected_method != 0) {
			*primary_method_output = primary_method_input;
			*secondary_method_output = secondary_method_input;
			return selected_method;
		}
	}
	if (!(targetEntity->state_flags.c[0] & 0x41)) {
		gm_GetCityStatsSummary(city_stats);
		if ((unsigned char) targetEntity->type.c == 0x11) {
			next_building_type = 0x12;
			if (gm_RandomMod(0x200) + city_stats[6] < 1250.0f) {
				return 0;
			}
		}
		else if ((unsigned char) targetEntity->type.c == 0x12) {
			next_building_type = 0x13;
			if (gm_RandomMod(0x400) + city_stats[6] < 5000.0f) {
				return 0;
			}
		}
		else {
			return 0;
		}
		if (!((float) gm_GetTypeProductValue(next_building_type) * 0.4f > (float) treasury_value)) {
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
