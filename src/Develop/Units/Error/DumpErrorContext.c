#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* err_TraceStackBase;

void LogMessageInternal(char* module, unsigned int line, char* msg, int severity);

/* ADDRESS: GOLDTL 0x0042e220 */
void DumpErrorContext(void)
{
	char* p;

	p = err_TraceStackTop;
	while (p > err_TraceStackBase) {
		p -= 0x84;
		LogMessageInternal(p + 0x3e, *(int*) (p + 0x70), p + 0xe, 0x400);
	}
}
