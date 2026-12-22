int gm_DispatchDisasterCommand(void*);

/* Command reply: status bytes at +0/+1, result word at +6 (zeroed here). */
#pragma pack(push, 1)
typedef struct {
	char code;
	char subcode;
	char pad_2[4];
	int result;
} CM_COMMAND_REPLY;
#pragma pack(pop)

/* ADDRESS: GOLD 0x004cc8e0 */
/* ADDRESS: GOLDTL 0x004cd460 */
/* ADDRESS: GOLDDETL 0x004bac40 */
/* ADDRESS: GOLDDE 0x004cc8e0 */
int cm_ExDisasterCommand(void* command, char* result)
{
	if (result != 0) {
		((CM_COMMAND_REPLY*) result)->code = 2;
		((CM_COMMAND_REPLY*) result)->subcode = 0;
		((CM_COMMAND_REPLY*) result)->result = 0;
	}
	if (gm_DispatchDisasterCommand(((char*) command + 0x10)) == 0) {
		return 1;
	}
	if (result != 0) {
		((CM_COMMAND_REPLY*) result)->code = 1;
	}
	return 0;
}
