#include "Develop/DieGildeAddOn/command/cm_assign_office_body.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* Command reply: status bytes at +0/+1, result word at +6 (zeroed here). */
#pragma pack(push, 1)
typedef struct {
	char code;
	char subcode;
	char pad_2[4];
	int result;
} CM_COMMAND_REPLY;
#pragma pack(pop)

/* ADDRESS: GOLD 0x004cb890 */
/* ADDRESS: GOLDTL 0x004cc410 */
/* ADDRESS: GOLDDETL 0x004b9bf0 */
/* ADDRESS: GOLDDE 0x004cb890 */
int cm_ExAssignOffice(char* command, char* result)
{
	CM_ASSIGN_OFFICE_BODY* body;
	int validation_result;

	body = (CM_ASSIGN_OFFICE_BODY*) (command + 0x10);
	validation_result = amt_ValidateOfficeApplication((unsigned char*) body);
	if (result != 0) {
		((CM_COMMAND_REPLY*) result)->code = (validation_result == 0) + 1;
		((CM_COMMAND_REPLY*) result)->subcode = 0;
		((CM_COMMAND_REPLY*) result)->result = 0;
	}
	return (validation_result == 0);
}
