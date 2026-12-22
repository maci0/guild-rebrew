#include <string.h>

/* Keyword and directive spellings, 16-byte slots at 0x1460260;
   the operator spellings follow in 5-byte slots at 0x1460705. */
extern char g_1460260[];
extern char g_1460270[];
extern char g_1460280[];
extern char g_1460290[];
extern char g_14602a0[];
extern char g_14602b0[];
extern char g_14602c0[];
extern char g_14602d0[];
extern char g_14602e0[];

extern void* g_6332bc;
extern void* g_6332c0;
extern void* g_6332c4;
extern void* g_14607b0;
extern char* g_6332b4;
extern int g_14607a0[3];

void* m_alloc(int size, const char* tag);
/* ADDRESS: GOLD 0x0042b050 */
/* ADDRESS: GOLDDE 0x0042b050 */
int evt_InitScriptEngine(void)
{
	unsigned long* p;
	int i;
	int n;

	g_6332bc = m_alloc(0x4c00, "evt:command_entry");
	g_6332c0 = m_alloc(0x20, "evt:commandLine");
	g_6332c4 = m_alloc(0x400, "evt:console");
	g_14607b0 = m_alloc(0x1080, "evt:errorline");
	*(void**) &g_6332b4 = m_alloc(0x64c00, "evt:script");
	p = *(unsigned long**) &g_6332b4;
	memset(p, 0, 0x19300 * 4);
	n = 0xffffffff;
	for (i = 0; i < 0x80; i++) {
		*(int*) (g_6332b4 + i * 0xc98 + 0x100) = n;
	}
	*(unsigned long*) g_6332bc = 0;
	strcpy(g_1460270 + 0x490 + 26 * 5, " ");
	strcpy(g_1460270 + 0x490 + 29 * 5, ".");
	strcpy(g_1460270 + 0x490 + 6 * 5, "-");
	strcpy(g_1460270 + 0x490 + 4 * 5, "+");
	strcpy(g_1460270 + 0x490 + 5 * 5, "--");
	strcpy(g_1460270 + 0x490 + 3 * 5, "++");
	strcpy(g_1460270 + 0x490 + 2 * 5, "=");
	strcpy(g_1460270 + 0x490 + 1 * 5, "==");
	strcpy(g_1460270 + 0x490 + 7 * 5, "!=");
	strcpy(g_1460270 + 0x490 + 8 * 5, "{");
	strcpy(g_1460270 + 0x490 + 9 * 5, "}");
	strcpy(g_1460270 + 0x490 + 27 * 5, "[");
	strcpy(g_1460270 + 0x490 + 28 * 5, "]");
	strcpy(g_1460270 + 0x490 + 12 * 5, "(");
	strcpy(g_1460270 + 0x490 + 13 * 5, ")");
	strcpy(g_1460270 + 0x490 + 14 * 5, "\"");
	strcpy(g_1460270 + 0x490 + 10 * 5, ";");
	strcpy(g_1460270 + 0x490 + 11 * 5, ",");
	strcpy(g_1460270 + 0x490 + 15 * 5, "//");
	strcpy(g_1460270 + 0x490 + 17 * 5, "<");
	strcpy(g_1460270 + 0x490 + 24 * 5, "|");
	strcpy(g_1460270 + 0x490 + 25 * 5, "&");
	strcpy(g_1460270 + 0x490 + 22 * 5, "||");
	strcpy(g_1460270 + 0x490 + 23 * 5, "&&");
	strcpy(g_1460270 + 0x490 + 16 * 5, "<=");
	strcpy(g_1460270 + 0x490 + 19 * 5, ">");
	strcpy(g_1460270 + 0x490 + 18 * 5, ">=");
	strcpy(g_1460270 + 0x490 + 20 * 5, "/");
	strcpy(g_1460270 + 0x490 + 21 * 5, "*");
	strcpy(g_1460270, "while");
	strcpy(g_1460260, "do");
	strcpy(g_1460280, "if");
	strcpy(g_1460290, "return");
	strcpy(g_14602a0, "else");
	strcpy(g_14602b0, "#include");
	strcpy(g_14602c0, "#singlestep");
	strcpy(g_14602d0, "#normalstep");
	strcpy(g_14602e0, "#multistep");
	memset(g_14607a0, 0, 12);
	return 1;
}
