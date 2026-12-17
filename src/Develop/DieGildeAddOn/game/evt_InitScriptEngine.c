#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

extern void* evt_CommandEntryTable;
extern void* evt_CommandLineArgs;
extern void* evt_ConsoleBuffer;
extern void* evt_ScriptErrorLog;
extern char* evt_ScriptSlots;
extern void* evt_GlobalVariables;
extern int evt_GlobalVariableCount;
extern unsigned int evt_GlobalVariableCapacity;
/* Operator spellings, 5-byte slots at GOLD 0x1460705. */
extern char evt_OperatorText[][5];
/* Keyword and directive spellings, 16-byte slots at GOLD 0x1460260. */
extern char evt_KeywordText[][16];
void* m_alloc(int size, const char* tag);

/* ADDRESS: GOLD 0x0042b050 */
int evt_InitScriptEngine(void)
{
	int i;

	evt_CommandEntryTable = m_alloc(0x4c00, "evt:command_entry");
	evt_CommandLineArgs = m_alloc(0x20, "evt:commandLine");
	evt_ConsoleBuffer = m_alloc(0x400, "evt:console");
	evt_ScriptErrorLog = m_alloc(0x1080, "evt:errorline");
	evt_ScriptSlots = m_alloc(0x64c00, "evt:script");
	memset(evt_ScriptSlots, 0, 0x64c00);
	for (i = 0; i < 128; i++) {
		*(int*) (evt_ScriptSlots + i * 0xc98 + 0x100) = -1;
	}
	*(int*) evt_CommandEntryTable = 0;
	strcpy(evt_OperatorText[25], " ");
	strcpy(evt_OperatorText[28], ".");
	strcpy(evt_OperatorText[5], "-");
	strcpy(evt_OperatorText[3], "+");
	strcpy(evt_OperatorText[4], "--");
	strcpy(evt_OperatorText[2], "++");
	strcpy(evt_OperatorText[1], "=");
	strcpy(evt_OperatorText[0], "==");
	strcpy(evt_OperatorText[6], "!=");
	strcpy(evt_OperatorText[7], "{");
	strcpy(evt_OperatorText[8], "}");
	strcpy(evt_OperatorText[26], "[");
	strcpy(evt_OperatorText[27], "]");
	strcpy(evt_OperatorText[11], "(");
	strcpy(evt_OperatorText[12], ")");
	strcpy(evt_OperatorText[13], "\"");
	strcpy(evt_OperatorText[9], ";");
	strcpy(evt_OperatorText[10], ",");
	strcpy(evt_OperatorText[14], "//");
	strcpy(evt_OperatorText[16], "<");
	strcpy(evt_OperatorText[23], "|");
	strcpy(evt_OperatorText[24], "&");
	strcpy(evt_OperatorText[21], "||");
	strcpy(evt_OperatorText[22], "&&");
	strcpy(evt_OperatorText[15], "<=");
	strcpy(evt_OperatorText[18], ">");
	strcpy(evt_OperatorText[17], ">=");
	strcpy(evt_OperatorText[19], "/");
	strcpy(evt_OperatorText[20], "*");
	strcpy(evt_KeywordText[1], "while");
	strcpy(evt_KeywordText[0], "do");
	strcpy(evt_KeywordText[2], "if");
	strcpy(evt_KeywordText[3], "return");
	strcpy(evt_KeywordText[4], "else");
	strcpy(evt_KeywordText[5], "#include");
	strcpy(evt_KeywordText[6], "#singlestep");
	strcpy(evt_KeywordText[7], "#normalstep");
	strcpy(evt_KeywordText[8], "#multistep");
	evt_GlobalVariables = 0;
	evt_GlobalVariableCount = 0;
	evt_GlobalVariableCapacity = 0;
	return 1;
}
