#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct Blk24 {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Blk24;
/* SIZE 0x18 */

typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int gm_ResolveEntityById(void** out, int existing, int static_ptr, int entity_id);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
int gm_SumQueryEntryValues(int a, unsigned char b);
unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
float gm_GetCityStatsSummary(char* p);
unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLDTL 0x0049d930 */
/* ADDRESS: GOLD 0x0049def0 */
/* ADDRESS: GOLDDETL 0x0048c360 */
/* ADDRESS: GOLDDE 0x0049def0 */
int ai_StartBuergermeisterRathaus(
	int method_or_building_id,
	char* actor,
	char* q,
	Blk24* primary_method_output,
	Blk24* secondary_method_output
)
{
	int upgrade_item_type;
	int upgrade_container_id;
	int query_value;
	Blk24 secondary_method_input;
	Blk24 primary_method_input;
	float city_stats[10];
	OBJECT_INSTANCE* query_result;
	int next_building_type;
	int selected_method;
	F8 building_filter = {0x8000, 0};

	if (q != 0 || actor[0x166] != 0xf || primary_method_output->kind != 0) {
		return 0;
	}
	if (method_or_building_id != 0 && (char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id != 7 &&
		(char) ((const ENTITY_RECORD_VIEW*) actor)->current_drive_id != 6) {
		return 0;
	}
	if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(actor, 2, building_filter, 0, 100.0f, &method_or_building_id) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) &q, 0, 0, method_or_building_id);
	if (q == 0) {
		return 0;
	}
	query_result = gm_QueryEntities(*(int*) (q + 0x5d), 2, 6, 0, 0x115);
	query_value = gm_SumQueryEntryValues(query_result->children, gm_ActiveTownIndex);
	if (!(*(unsigned char*) (q + 0x5a) & 4)) {
		if (q[0x5c] < gm_RandomMod(0x40) + 0x25) {
			primary_method_input.kind = 4;
			primary_method_input.a = *(int*) (q + 1);
			primary_method_input.b = 1;
			if (q[0x5c] < 0x21) {
				primary_method_input.d = 50;
			}
			else {
				primary_method_input.d = q[0x5c] < 0x42 ? 30 : 10;
			}
			secondary_method_input.kind = 1;
			secondary_method_input.a = query_result->entity_id.s32;
			secondary_method_input.b = query_value;
			secondary_method_input.d = 1;
			selected_method =
				ai_SelectBestMethod(0xf, *(unsigned short*) actor, 0, &primary_method_input, &secondary_method_input);
			if (selected_method != 0) {
				*primary_method_output = primary_method_input;
				*secondary_method_output = secondary_method_input;
				return selected_method;
			}
		}
	}
	if (((int (*)(int* a, int* b, char* q, int c))
			 ai_FindMissingBuildingUpgrade)(&upgrade_item_type, &upgrade_container_id, q, 0) != 0) {
		primary_method_input.kind = 2;
		primary_method_input.a = upgrade_item_type;
		primary_method_input.b = 1;
		if (upgrade_container_id != -1) {
			secondary_method_input.kind = 1;
			secondary_method_input.a = upgrade_container_id;
		}
		else {
			secondary_method_input.kind = 4;
			secondary_method_input.a = *(int*) (q + 1);
		}
		secondary_method_input.b = 1;
		secondary_method_input.f = 0.44f;
		selected_method =
			ai_SelectBestMethod(0x15, *(unsigned short*) actor, 1, &primary_method_input, &secondary_method_input);
		if (selected_method != 0) {
			*primary_method_output = primary_method_input;
			*secondary_method_output = secondary_method_input;
			return selected_method;
		}
	}
	if (!(*(unsigned char*) (q + 0x5a) & 0x41)) {
		gm_GetCityStatsSummary((char*) city_stats);
		if (*(unsigned char*) q == 0x24) {
			next_building_type = 0x25;
			if (gm_RandomMod(0x200) + city_stats[6] < 1250.0f) {
				return 0;
			}
		}
		else if (*(unsigned char*) q == 0x25) {
			next_building_type = 0x26;
			if (gm_RandomMod(0x400) + city_stats[6] < 5000.0f) {
				return 0;
			}
		}
		else {
			return 0;
		}
		if (!((float) gm_GetTypeProductValue(next_building_type) * 0.4f > (float) query_value)) {
			primary_method_output->kind = 4;
			primary_method_output->a = next_building_type;
			primary_method_output->b = 1;
			primary_method_output->d = 0;
			secondary_method_output->kind = 4;
			secondary_method_output->a = *(int*) (q + 1);
			secondary_method_output->b = 1;
			secondary_method_output->d = 0;
			return 0x31;
		}
	}
	return 0;
}
