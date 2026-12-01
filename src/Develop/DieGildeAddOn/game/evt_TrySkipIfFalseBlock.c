#include "Develop/DieGildeAddOn/game/client_script_runtime.h"



extern char* evt_CurrentScript;

void __cdecl evt_ReadToken(char* pos, void* t);
void __cdecl evt_SeekSemicolon(void);

/* ADDRESS: GOLDDE 0x00422000 */
int __cdecl evt_TrySkipIfFalseBlock(void)
{
	int buf[0x19];
	char* g;
	char* x;

	g = evt_CurrentScript;
	x = *(char**) (g + 0xc28);
	if (*(int*) (x + *(int*) (x + 8) * 16 + 0x44) != 0) {
		evt_ReadToken(*(char**) (g + 0x118), buf);
		if (buf[0] == 0xa && buf[1] == 4) {
			evt_SkipBlock(1);
			return 0;
		}
		evt_SeekSemicolon();
	}
	return 0;
}
