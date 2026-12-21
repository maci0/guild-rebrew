extern char* evt_CurrentScript;
extern char str_SetEmitterRebirthFill_invalid_handle[];

/* SIZE 0xcd */
typedef struct {
	char pad[0xcc];
	unsigned char b0 : 6;
	unsigned char b6 : 1;
} S410600;

#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDE 0x0040f6f0 */
int evt_SetEmitterRebirthFill(S410600** objectRef, char* flag)
{
	S410600* p;

	p = *objectRef;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			str_SetEmitterRebirthFill_invalid_handle
		);
		return 0;
	}
	p->b6 = *flag;
	return 0;
}
