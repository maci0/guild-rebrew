#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"

#include <stdlib.h>
#include <string.h>
void cm_SendCopyEntityData(void*);

/* HE_MESSAGE_HEADER (0x58) plus the church-debug tail written below. */
#pragma pack(push, 1)
typedef struct {
	HE_MESSAGE_HEADER header;
	int count;
	int batch;
	int faith;
} CHURCH_DEBUG_MSG;
#pragma pack(pop)

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLD 0x004b0d40 */
/* ADDRESS: GOLDTL 0x004b0e80 */
/* ADDRESS: GOLDDETL 0x0049f1a0 */
/* ADDRESS: GOLDDE 0x004b0d40 */
int cm_ParseChurchDebugArgument(int unused_arg1, int unused_arg2, char* argumentText)
{
	char message_bytes[0xf8];
	char denomination_names[2][16] = {"KATHOLISCH", "EVANGELISCH"};
	int population_percent;
	char batch_digits[4];
	char percent_digits[4];
	int matching_population;
	int faith;
	int scan_index;
	int digit_count;
	int batch_size;
	int affected_count;

	if (*argumentText != '-') {
		return 0;
	}
	argumentText++;
	for (scan_index = 0; scan_index < 2; scan_index++) {
		if (memcmp(argumentText, denomination_names[scan_index], strlen(denomination_names[scan_index])) == 0) {
			break;
		}
	}
	if (scan_index == 0) {
		faith = 1;
	}
	else if (scan_index == 1) {
		faith = 0;
	}
	else {
		return 0;
	}
	argumentText += strlen(denomination_names[scan_index]);
	if (*argumentText != '_') {
		return 0;
	}
	digit_count = 0;
	argumentText++;
	*(int*) percent_digits = 0;
	*(int*) batch_digits = 0;
	while (*argumentText != 0 && *argumentText != '_' && digit_count < 3) {
		if (*argumentText < '0' || *argumentText > '9') {
			return 0;
		}
		percent_digits[digit_count] = *argumentText;
		digit_count++;
		argumentText++;
	}
	if (*argumentText == 0 || digit_count == 0) {
		return 0;
	}
	digit_count = 0;
	argumentText++;
	while (*argumentText != 0 && digit_count < 3) {
		if (*argumentText < '0' || *argumentText > '9') {
			return 0;
		}
		batch_digits[digit_count] = *argumentText;
		digit_count++;
		argumentText++;
	}
	if (digit_count == 0) {
		return 0;
	}
	population_percent = atoi(percent_digits);
	batch_size = atoi(batch_digits);
	if (population_percent < 1 || population_percent > 0x50 || batch_size < 1 || batch_size > 8) {
		return 0;
	}
	matching_population = 0;
	for (scan_index = 0; scan_index < 0x300; scan_index++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[scan_index].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[scan_index].entity_type <= 4 &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[scan_index].side == faith) {
			matching_population++;
		}
	}
	affected_count = ((float) matching_population * population_percent * 0.01f);
	if (affected_count == 0) {
		return 1;
	}
	batch_size = MAX(MIN(batch_size, affected_count / 3), 1);
	memset(message_bytes, 0, sizeof(message_bytes));
	message_bytes[4] = 0x81;
	((HE_MESSAGE_HEADER*) message_bytes)->f_8.s32 = ((ENTITY_RECORD*) gm_CityEntity)->entity_id;
	((CHURCH_DEBUG_MSG*) message_bytes)->faith = faith;
	((HE_MESSAGE_HEADER*) message_bytes)->f_c.s32 = -1;
	message_bytes[0x36] = 2;
	((CHURCH_DEBUG_MSG*) message_bytes)->count = affected_count;
	((CHURCH_DEBUG_MSG*) message_bytes)->batch = batch_size;
	*(pos14_7f4c00*) (message_bytes + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) message_bytes)->game_time_hour.s16 = 8;
	*(int*) (message_bytes + 0x2e) = 0;
	cm_SendCopyEntityData(message_bytes);
	return 1;
}
