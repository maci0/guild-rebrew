/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern char* evt_CurrentScript;
extern char str_ecmd_KillObject_not_found[];

void evt_LogScriptError(int*, int, char*);

/* ADDRESS: GOLDDETL 0x0040d720 */
/* ADDRESS: GOLDDE 0x0040da10 */
int ecmd_KillObject(void* objectRef)
{
	void* p;

	p = *(void**) objectRef;
	if (p != 0) {
		d3_DestroyObject((p));
		return 1;
	}
	evt_LogScriptError(
		((int*) evt_CurrentScript),
		*(int*) ((char*) ((int*) evt_CurrentScript) + 0x118),
		str_ecmd_KillObject_not_found
	);
	return 1;
}
