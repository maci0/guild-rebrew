#include "Develop/DieGildeAddOn/game/entity_record.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLD 0x0047daa0 */
/* ADDRESS: GOLDTL 0x0047cf60 */
/* ADDRESS: GOLDDE 0x0046bf20 */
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
	for (drive_index = 0; drive_index < 13; drive_index++) {
		if (drive_index != entity->current_drive_id) {
			if (drive_index == 1) {
				*(float*) (entity_bytes + 0x9c) = 0.0f;
			}
			else if (drive_index == 0) {
				if (*(int*) (entity_bytes + 0x194) > 6) {
					*(float*) (entity_bytes + 0x90) = 0.0f;
				}
				else {
					goto update;
				}
			}
			else if (drive_index == 2) {
				if (*(int*) (entity_bytes + 0x170) != 0 || entity_bytes[2] == 3) {
					*(float*) (entity_bytes + 0xa8) = 0.0f;
				}
				else {
					goto update;
				}
			}
			else if (drive_index == 3) {
				*(float*) (entity_bytes + 0x90 + drive_index * 12) = (float) MIN(
					MAX(0.0,
						*(float*) (entity_bytes + 0x88 + drive_index * 12) * *(float*) (entity_bytes + 0x1e4) +
							*(float*) (entity_bytes + 0x90 + drive_index * 12) -
							*(float*) (entity_bytes + 0x8c + drive_index * 12) *
								*(float*) (entity_bytes + 0x90 + drive_index * 12)),
					1000.0
				);
			}
			else {
			update:
				drive_score = (float*) (entity_bytes + 0x90 + drive_index * 12);
				*drive_score = (float) MIN(
					MAX(0.0,
						*(float*) (entity_bytes + 0x88 + drive_index * 12) + *drive_score -
							*(float*) (entity_bytes + 0x8c + drive_index * 12) * *drive_score),
					1000.0
				);
			}
		}
		if (drive_index == entity->current_drive_id) {
			weighted_score =
				(2.0 - entity->drive_focus_decay * 0.002) * *(float*) (entity_bytes + 0x90 + drive_index * 12);
			if (weighted_score >= best_score) {
				best_score = weighted_score;
				selected_drive = drive_index;
			}
		}
		else if (*(float*) (entity_bytes + 0x90 + drive_index * 12) >= best_score) {
			best_score = *(float*) (entity_bytes + 0x90 + drive_index * 12);
			selected_drive = drive_index;
		}
	}
	if (selected_drive != entity->current_drive_id) {
		drive_score = (float*) (entity_bytes + 0x90 + entity->current_drive_id * 12);
		if (*drive_score >= 1000.0f) {
			*drive_score -= 50.0f;
		}
		entity->current_drive_id = (unsigned char) selected_drive;
		entity->drive_focus_decay = 0.0f;
	}
}
