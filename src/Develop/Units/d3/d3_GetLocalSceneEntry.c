#include "Develop/Units/d3/d3_object.h"
extern char lb_LocalClientId[];

/* ADDRESS: GOLDTL 0x004ce1a0 */
/* ADDRESS: GOLDDETL 0x004bb950 */
char* d3_GetLocalSceneEntry(void)
{
	return d3_LookupSceneEntry(*(int*) &lb_LocalClientId);
}
