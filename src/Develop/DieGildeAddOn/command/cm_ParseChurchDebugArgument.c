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
/* ADDRESS: GOLDDE 0x0049f1a0 */
int cm_ParseChurchDebugArgument(int a1, int a2, char* argumentText)
{
	char m[0xf8];
	char names[2][16] = {"KATHOLISCH", "EVANGELISCH"};
	int per;
	char lo[4];
	char hi[4];
	int cnt;
	int faith;
	int i;
	int n;
	int num;
	int k;

	if (*argumentText != '-') {
		return 0;
	}
	argumentText++;
	for (i = 0; i < 2; i++) {
		if (memcmp(argumentText, names[i], strlen(names[i])) == 0) {
			break;
		}
	}
	if (i == 0) {
		faith = 1;
	}
	else if (i == 1) {
		faith = 0;
	}
	else {
		return 0;
	}
	argumentText += strlen(names[i]);
	if (*argumentText != '_') {
		return 0;
	}
	n = 0;
	argumentText++;
	*(int*) hi = 0;
	*(int*) lo = 0;
	while (*argumentText != 0 && *argumentText != '_' && n < 3) {
		if (*argumentText < '0' || *argumentText > '9') {
			return 0;
		}
		hi[n] = *argumentText;
		n++;
		argumentText++;
	}
	if (*argumentText == 0 || n == 0) {
		return 0;
	}
	n = 0;
	argumentText++;
	while (*argumentText != 0 && n < 3) {
		if (*argumentText < '0' || *argumentText > '9') {
			return 0;
		}
		lo[n] = *argumentText;
		n++;
		argumentText++;
	}
	if (n == 0) {
		return 0;
	}
	per = atoi(hi);
	num = atoi(lo);
	if (per < 1 || per > 0x50 || num < 1 || num > 8) {
		return 0;
	}
	cnt = 0;
	for (i = 0; i < 0x300; i++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type <= 4 &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].side == faith) {
			cnt++;
		}
	}
	k = ((float) cnt * per * 0.01f);
	if (k == 0) {
		return 1;
	}
	num = MAX(MIN(num, k / 3), 1);
	memset(m, 0, sizeof(m));
	m[4] = 0x81;
	((HE_MESSAGE_HEADER*) m)->f_8.s32 = ((ENTITY_RECORD*) gm_CityEntity)->entity_id;
	((CHURCH_DEBUG_MSG*) m)->faith = faith;
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	m[0x36] = 2;
	((CHURCH_DEBUG_MSG*) m)->count = k;
	((CHURCH_DEBUG_MSG*) m)->batch = num;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 8;
	*(int*) (m + 0x2e) = 0;
	cm_SendCopyEntityData(m);
	return 1;
}
