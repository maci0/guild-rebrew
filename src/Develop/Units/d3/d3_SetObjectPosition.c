#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl d3_InvalidateSubTreeFlags(char*, int);
void __cdecl d3_TraverseSceneObjects(int, char*, int, void*);
void __cdecl d3_ClearAuxSlotState(void);

/* ADDRESS: GOLDDE 0x00431db0 */
void __cdecl d3_SetObjectPosition(char* o, int* v)
{
	d3_InvalidateSubTreeFlags(o, 1);
	d3_TraverseSceneObjects(d3_ActiveScene, o, 0xc0, d3_ClearAuxSlotState);
	*(int*) (o + 0x78) = v[0];
	*(int*) (o + 0x7c) = v[1];
	*(int*) (o + 0x80) = v[2];
}
