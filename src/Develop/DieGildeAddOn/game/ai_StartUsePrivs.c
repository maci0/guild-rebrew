#include <string.h>

typedef struct PRIVILEGE_SELECTION_REQUEST {
	unsigned char request_type;
	char pad1[3];
	int privilege_id;
	int privilege_check_kind;
	char unknown_0c[0xc];
} PRIVILEGE_SELECTION_REQUEST;
/* SIZE 0x18 */

typedef struct PRIVILEGE_TARGET_RESULT {
	unsigned char result_type;
	char pad1[3];
	int target_entity_id;
	char unknown_08[0x10];
} PRIVILEGE_TARGET_RESULT;
/* SIZE 0x18 */

int ai_SelectPrivTarget(int, int, int, void*, void*);

/* ADDRESS: GOLD 0x0049d740 */
/* ADDRESS: GOLDTL 0x0049d180 */
/* ADDRESS: GOLDDETL 0x0048bbc0 */
/* ADDRESS: GOLDDE 0x0049d750 */
int ai_StartUsePrivs(int action_kind, int entity, int busy, void* firstOut, void* secondOut)
{
	PRIVILEGE_SELECTION_REQUEST selection_request;
	PRIVILEGE_TARGET_RESULT target_result;

	if (action_kind != 0) {
		return 0;
	}
	if (busy != 0) {
		return 0;
	}
	selection_request.request_type = 0;
	selection_request.privilege_id = 0;
	selection_request.privilege_check_kind = 0;
	if (ai_SelectPrivTarget(0, entity, 0, &selection_request, &target_result) == 0) {
		return 0;
	}
	memcpy(firstOut, &selection_request, 0x18);
	memcpy(secondOut, &target_result, 0x18);
	return 0x2d;
}
