#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#endif

#include <string.h>

void d3_CleanupObjectResources(char* o);
int d3_LoadModel(int baseName, int altName);
void d3_AttachCachedModelParts(char* object, int texture_set_destination, char* asset_name);
void d3_InvalidateSubTreeFlags(char* o, int flag);
/* ADDRESS: GOLD 0x0043df60 */
/* ADDRESS: GOLDDE 0x0043df60 */
char d3_RefreshObjectMesh(char* object, int* state)
{
	char acStack_100[256];
	char* pcVar5;
	int len;
	int index;

	if (*(int*) (object + 0x1ec) == 0) {
		return 1;
	}

	if (*(int*) (*(int*) (object + 0x1ec) + 0x104) == 0) {
		return 1;
	}

	if (((SCENE_OBJECT_VIEW*) object)->scene_kind != state[1]) {
		return 1;
	}

	if (*(char*) ((char*) state + 0x10) != 0) {
		state[2] = state[2] + 1;
		return 1;
	}

	if (state[0] != 0) {
		index = state[3];
		state[3] = index + 1;
		((void (*)(int, int, int)) state[0])(0, index, state[2]);
	}

	strcpy(acStack_100, *(char**) (*(int*) (object + 0x1ec) + 0x104));

	len = (int) strlen(acStack_100);
	if (len > 2) {
		pcVar5 = acStack_100 + len - 2;
		if (strcmp(pcVar5, "3D") == 0 || strcmp(pcVar5, "3d") == 0 || _strcmpi(pcVar5, "LW") == 0) {
			*pcVar5 = '\0';
		}
	}

	d3_CleanupObjectResources(object);

	if (d3_LoadModel((int) acStack_100, (int) acStack_100) != 0) {
		d3_AttachCachedModelParts(object, 0, acStack_100);
	}

	d3_InvalidateSubTreeFlags(object, 1);

	return 1;
}
