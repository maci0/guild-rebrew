#include "Develop/DieGildeAddOn/game/game_timestamp.h"

#include <math.h>
#include <string.h>

typedef struct {
	char pad0[0x164];
	unsigned char stat;
	char pad1[0x174 - 0x165];
	int day;
	char pad2[0x21c - 0x178];
} Ent;

extern Ent gm_EntitySlotTable[];

int gm_GetOppositeStatIndex(int stat);
int gm_MapEntityStatRange(int stat);
float gm_GetEntitySkill(Ent* e, int k);
int gm_CompareGameTime(GAME_TIMESTAMP* first_time, GAME_TIMESTAMP* second_time);
int gm_GetElapsedMinutes(GAME_TIMESTAMP* a, GAME_TIMESTAMP* b);
void gm_AddTime(GAME_TIMESTAMP* t, int a, int b, int c);

/* ADDRESS: GOLDTL 0x00507540 */
/* ADDRESS: GOLDDETL 0x004f26e0 */
float gm_CalcActionCompletionTime(int entity_slot_index, GAME_TIMESTAMP* completion_time)
{
	int opposite_stat_index;
	int mapped_stat_range;
	int n;
	int d;
	unsigned short current_hour;
	float skill_value;
	float f;
	float base_effort;

	opposite_stat_index = gm_GetOppositeStatIndex(gm_EntitySlotTable[entity_slot_index].stat);
	if (opposite_stat_index == 0 || opposite_stat_index >= 6) {
		return 0.0f;
	}
	mapped_stat_range = gm_MapEntityStatRange(gm_EntitySlotTable[entity_slot_index].stat);
	if (mapped_stat_range == 0xb) {
		skill_value = gm_GetEntitySkill(&gm_EntitySlotTable[entity_slot_index], 2);
	}
	else if (mapped_stat_range == 0xc) { /* NOLINT(bugprone-branch-clone): keep native branches. */
		skill_value = gm_GetEntitySkill(&gm_EntitySlotTable[entity_slot_index], 3);
	}
	else if (mapped_stat_range == 0xa) {
		skill_value = gm_GetEntitySkill(&gm_EntitySlotTable[entity_slot_index], 3);
	}
	else if (mapped_stat_range == 8) {
		skill_value = gm_GetEntitySkill(&gm_EntitySlotTable[entity_slot_index], 0);
	}
	else if (mapped_stat_range == 9) {
		skill_value = gm_GetEntitySkill(&gm_EntitySlotTable[entity_slot_index], 4);
	}
	else {
		skill_value = gm_GetEntitySkill(&gm_EntitySlotTable[entity_slot_index], 1);
	}
	if (!(skill_value > 0.25f)) {
		skill_value = 0.25f;
	}
	base_effort = (float) opposite_stat_index * 16.0f + 72.0f;
	n = (base_effort / (skill_value + 1.0f));
	{
		GAME_TIMESTAMP duration_time;
		GAME_TIMESTAMP current_time;
		GAME_TIMESTAMP zero_time;
		memset(&duration_time, 0, sizeof(duration_time));
		memset(&current_time, 0, sizeof(current_time));
		memset(&zero_time, 0, sizeof(zero_time));

		duration_time.unit_0 = ((double) n * 0.041666666666666664);
		duration_time.hour = (int) fmod(n, 24.0);
		if ((float) duration_time.hour > 21.0f) {
			duration_time.unit_0++;
			duration_time.hour = (int) ((float) duration_time.hour - 21.0f + 7.0f);
		}
		else if ((float) duration_time.hour < 7.0f) {
			duration_time.hour += 6;
		}
		d = gm_EntitySlotTable[entity_slot_index].day;
		current_hour = gm_GameTime.b;
		current_time.unit_0 = d;
		current_time.hour = current_hour;
		if (gm_CompareGameTime(&current_time, &duration_time) < 0) {
			n = gm_GetElapsedMinutes(&zero_time, &current_time);
			d = gm_GetElapsedMinutes(&zero_time, &duration_time);
			gm_AddTime(&duration_time, gm_GameTime.a * 24 + current_hour, 0, 0);
			gm_AddTime(&duration_time, -current_hour - d * 24, 0, 0);
			*completion_time = duration_time;
			return (float) n / (float) d;
		}
	}
	return 1.0f;
}
