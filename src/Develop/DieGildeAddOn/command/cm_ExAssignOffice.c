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
/* ADDRESS: GOLDDE 0x004b9bf0 */
int cm_ExAssignOffice(char* a1, char* output)
{
	int status;

	status = amt_ValidateOfficeApplication((unsigned char*) (a1 + 0x10));
	if (output != 0) {
		((CM_COMMAND_REPLY*) output)->code = (status == 0) + 1;
		((CM_COMMAND_REPLY*) output)->subcode = 0;
		((CM_COMMAND_REPLY*) output)->result = 0;
	}
	return (status == 0);
}
