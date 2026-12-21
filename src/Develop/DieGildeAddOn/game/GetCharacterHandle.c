#include "Develop/DieGildeAddOn/game/ch_script.h"
extern char str_GetCharacterHandle_not_found[];

int ch_FindCharacterByName(int);
int sprintf(char*, char*, ...);
extern char* evt_CurrentScript;
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDETL 0x0040c060 */
/* ADDRESS: GOLDDE 0x0040c330 */
int GetCharacterHandle(int* character_name)
{
	char error_message[0x80];
	int character_handle;

	character_handle = ch_FindCharacterByName(*character_name);
	if (character_handle == 0) {
		sprintf(error_message, str_GetCharacterHandle_not_found, *character_name);
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), error_message);
	}
	return character_handle;
}
