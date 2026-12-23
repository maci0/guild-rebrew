#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern char evt_Delimiters[29][5];
extern char evt_Keywords[];
extern char str_space_lit[2];
extern char g_014cb3a0[];
extern char g_014cb3d0[];
extern char g_014cb3e0[];
extern char g_014cb3f0[];
extern char g_014cb400[];
extern char g_014cb410[];
extern char g_014cb420[];

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x424340: addresses read from its body (D18) */
#define EVT_COMMAND_LINE_ARGS_ADDRESS ((int) &evt_CommandLineArgs)
#else
#define EVT_COMMAND_LINE_ARGS_ADDRESS ((int) &evt_CommandLineArgs)
#endif
/* ADDRESS: GOLDTL 0x00429920 */
/* ADDRESS: GOLDDETL 0x00424340 */
int evt_AllocScriptEngineBuffers(void)
{
	unsigned long* p;
	int i;
	int n;

	evt_CommandEntryTable = m_alloc(0x4c00, "evt:command_entry");
	*(void**) EVT_COMMAND_LINE_ARGS_ADDRESS = m_alloc(0x20, "evt:commandLine");
	evt_ConsoleBuffer = m_alloc(0x400, "evt:console");
	evt_ScriptErrorLog = m_alloc(0x1080, "evt:errorline");
	*(void**) &evt_ScriptSlots = m_alloc(0x64c00, "evt:script");
	p = *(unsigned long**) &evt_ScriptSlots;
	memset(p, 0, 0x19300 * 4);
	n = 0xffffffff;
	for (i = 0; i < 0x80; i++) {
		*(int*) (evt_ScriptSlots + i * 0xc98 + 0x100) = n;
	}
	*(unsigned long*) evt_CommandEntryTable = 0;
	strcpy(evt_KeywordWhile + 0x490 + 26 * 5, " ");
	strcpy(evt_KeywordWhile + 0x490 + 29 * 5, ".");
	strcpy(evt_KeywordWhile + 0x490 + 6 * 5, "-");
	strcpy(evt_KeywordWhile + 0x490 + 4 * 5, "+");
	strcpy(evt_KeywordWhile + 0x490 + 5 * 5, "--");
	strcpy(evt_KeywordWhile + 0x490 + 3 * 5, "++");
	strcpy(evt_KeywordWhile + 0x490 + 2 * 5, "=");
	strcpy(evt_KeywordWhile + 0x490 + 1 * 5, "==");
	strcpy(evt_KeywordWhile + 0x490 + 7 * 5, "!=");
	strcpy(evt_KeywordWhile + 0x490 + 8 * 5, "{");
	strcpy(evt_KeywordWhile + 0x490 + 9 * 5, "}");
	strcpy(evt_KeywordWhile + 0x490 + 27 * 5, "[");
	strcpy(evt_KeywordWhile + 0x490 + 28 * 5, "]");
	strcpy(evt_KeywordWhile + 0x490 + 12 * 5, "(");
	strcpy(evt_KeywordWhile + 0x490 + 13 * 5, ")");
	strcpy(evt_KeywordWhile + 0x490 + 14 * 5, "\"");
	strcpy(evt_KeywordWhile + 0x490 + 10 * 5, ";");
	strcpy(evt_KeywordWhile + 0x490 + 11 * 5, ",");
	strcpy(evt_KeywordWhile + 0x490 + 15 * 5, "//");
	strcpy(evt_KeywordWhile + 0x490 + 17 * 5, "<");
	strcpy(evt_KeywordWhile + 0x490 + 24 * 5, "|");
	strcpy(evt_KeywordWhile + 0x490 + 25 * 5, "&");
	strcpy(evt_KeywordWhile + 0x490 + 22 * 5, "||");
	strcpy(evt_KeywordWhile + 0x490 + 23 * 5, "&&");
	strcpy(evt_KeywordWhile + 0x490 + 16 * 5, "<=");
	strcpy(evt_KeywordWhile + 0x490 + 19 * 5, ">");
	strcpy(evt_KeywordWhile + 0x490 + 18 * 5, ">=");
	strcpy(evt_KeywordWhile + 0x490 + 20 * 5, "/");
	strcpy(evt_KeywordWhile + 0x490 + 21 * 5, "*");
	strcpy(evt_KeywordWhile, "while");
	strcpy(g_014cb3a0, "do");
	strcpy(evt_KeywordIf, "if");
	strcpy(g_014cb3d0, "return");
	strcpy(g_014cb3e0, "else");
	strcpy(g_014cb3f0, "#include");
	strcpy(g_014cb400, "#singlestep");
	strcpy(g_014cb410, "#normalstep");
	strcpy(g_014cb420, "#multistep");
	memset(&evt_GlobalVariables, 0, 12);
	return 1;
}
