#include <string.h>

typedef struct {
	int type;
	union {
		char text[0x60];
		char* sym;
		int num;
	} u;
} EVT_TOKEN;

extern char* evt_CurrentScript;

void __cdecl evt_ReadToken(int lex, EVT_TOKEN* t);
void __cdecl evt_LogScriptError(char* script, unsigned int position, const char* message);
void __cdecl evt_RequestScriptExit(char* c);

#if defined(REBREW_GOLD)
#define ADDR_679460 0x5f86a8
#define ADDR_67944C 0x5f8694
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x422060: addresses read from its body (D18) */
#define ADDR_679460 0x624168
#define ADDR_67944C 0x624154
#else
#define ADDR_679460 0x679460
#define ADDR_67944C 0x67944c
#endif
/* ADDRESS: GOLDTL 0x00427600 */
/* ADDRESS: GOLDDE 0x00422060 */
int __cdecl evt_ParseFunctionArgs(char* g, int arg)
{
	char* e;
	EVT_TOKEN t;
	char* d;

	e = *(char**) (g + 0x10c) + *(int*) (g + 0x110) * 0x14c;
	e[0x24] = 0;
	memset(&t, 0, sizeof(t));
	for (;;) {
		evt_ReadToken(*(int*) (evt_CurrentScript + 0x118), &t);
		if (t.type == 8 && ((t.u.num >= 1 && t.u.num <= 2) || t.u.num == 6)) {
			*(int*) (e + 0x28 + e[0x24] * 4) = t.u.num;
			evt_ReadToken(*(int*) (evt_CurrentScript + 0x118), &t);
			if (t.type != 0) {
				if (t.type == 2) {
					evt_LogScriptError(g, *(int*) (g + 0x118), (char*) ADDR_679460);
					evt_RequestScriptExit(g);
					return 0;
				}
				evt_LogScriptError(g, *(int*) (g + 0x118), (char*) ADDR_67944C);
				evt_RequestScriptExit(g);
				return 0;
			}
			d = e + 0x48 + e[0x24] * 0x20;
			strcpy(d, t.u.text);
			e[0x24]++;
		}
		evt_ReadToken(*(int*) (evt_CurrentScript + 0x118), &t);
		if (t.type == 1 && t.u.num == 0xd) {
			break;
		}
	}
	(*(int*) (g + 0x110))++;
	return arg;
}
