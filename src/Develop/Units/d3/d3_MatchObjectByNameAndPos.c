#include <string.h>

int _strnicmp(char*, char*, int);
void d3_TransformPoint(char*, char*, float*);
#include "Develop/Units/d3/client_scene_transform.h"

/* ADDRESS: GOLDDETL 0x004aba30 */
/* ADDRESS: GOLDDE 0x004bd610 */
char d3_MatchObjectByNameAndPos(char* e, char* obj)
{
	float v[4];

	if (_strnicmp(e, obj, strlen(obj)) == 0 || _strnicmp(e + 1, obj, strlen(obj)) == 0) {
		d3_TransformPoint(e, e + 0x4c, v);
		if (CompareVector3WithinTolerance((float*) (obj + 0x40), v, 100.0f) != 0) {
			*(char**) (obj + 0x50) = e;
			return 0;
		}
	}
	return 1;
}
