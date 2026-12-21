#include "Develop/DieGildeAddOn/game/entity_record.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLD 0x0047daa0 */
/* ADDRESS: GOLDTL 0x0047cf60 */
/* ADDRESS: GOLDDETL 0x0046bf20 */
/* ADDRESS: GOLDDE 0x0047dab0 */
void ai_UpdateEntityDrives(char* entity_bytes)
{
	double weighted_score;
	float best_score;
	float* drive_score;
	int selected_drive;
	int drive_index;
	ENTITY_RECORD* entity = (ENTITY_RECORD*) entity_bytes;

	entity->drive_focus_decay = (float) MIN(
		MAX(0.0,
			entity->drive_focus_decay_increment + entity->drive_focus_decay -
				entity->drive_focus_decay_damping * entity->drive_focus_decay),
		1000.0
	);
	best_score = 0.0f;
	selected_drive = *(int*) &best_score;
	for (drive_index = 0; drive_index < ENTITY_DRIVE_COUNT; drive_index++) {
		if (drive_index != entity->current_drive_id) {
			if (drive_index == 1) {
				entity->drives[1].score = 0.0f;
			}
			else if (drive_index == 0) {
				if (*(int*) (entity_bytes + 0x194) > 6) {
					entity->drives[0].score = 0.0f;
				}
				else {
					goto update;
				}
			}
			else if (drive_index == 2) {
				if (*(int*) (entity_bytes + 0x170) != 0 || entity_bytes[2] == 3) {
					entity->drives[2].score = 0.0f;
				}
				else {
					goto update;
				}
			}
			else if (drive_index == 3) {
				entity->drives[drive_index].score = (float) MIN(
					MAX(0.0,
						entity->drives[drive_index].increment * *(float*) (entity_bytes + 0x1e4) +
							entity->drives[drive_index].score -
							entity->drives[drive_index].damping * entity->drives[drive_index].score),
					1000.0
				);
			}
			else {
			update:
				drive_score = &entity->drives[drive_index].score;
				*drive_score = (float) MIN(
					MAX(0.0,
						entity->drives[drive_index].increment + *drive_score -
							entity->drives[drive_index].damping * *drive_score),
					1000.0
				);
			}
		}
		if (drive_index == entity->current_drive_id) {
			weighted_score = (2.0 - entity->drive_focus_decay * 0.002) * entity->drives[drive_index].score;
			if (weighted_score >= best_score) {
				best_score = weighted_score;
				selected_drive = drive_index;
			}
		}
		else if (entity->drives[drive_index].score >= best_score) {
			best_score = entity->drives[drive_index].score;
			selected_drive = drive_index;
		}
	}
	if (selected_drive != entity->current_drive_id) {
		drive_score = &entity->drives[entity->current_drive_id].score;
		if (*drive_score >= 1000.0f) {
			*drive_score -= 50.0f;
		}
		entity->current_drive_id = (unsigned char) selected_drive;
		entity->drive_focus_decay = 0.0f;
	}
}
