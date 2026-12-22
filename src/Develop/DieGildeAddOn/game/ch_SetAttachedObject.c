#include "Develop/Units/d3/d3_object.h"
int d3_GetContextIndex(char*);
void d3_SelectSceneContext(int, int);
char* d3_CreateSceneModelObject(int, float*, float*, int);
void d3_UpdateObjectLighting(char*);
void d3_StartChildAnimByName(char*, char*);
extern int d3_CurrentContextIndex;
/* ADDRESS: GOLD 0x00406c60 */
/* ADDRESS: GOLDDE 0x00406c60 */
void ch_SetBodyAttachment(char* owner, int selector, int id)
{
	char** slot = 0;
	float position[4] = {0, 0, 0, 0};
	float rotation[3] = {0, 0, 0};
	int previous;

	if (selector == 1) {
		slot = (char**) (owner + 0x68);
	}
	else if (selector == 2) {
		slot = (char**) (owner + 0x64);
	}
	else if (selector == 3) {
		slot = (char**) (owner + 0x6c);
	}
	if (id) {
		previous = d3_CurrentContextIndex;
		d3_SelectSceneContext(d3_GetContextIndex(*(char**) (owner + 0x88)), 1);
		if (*slot) {
			d3_DestroyObject((D3_OBJECT*) *slot);
			*slot = 0;
		}
		*slot = d3_CreateSceneModelObject(*(int*) (owner + 0x34), position, rotation, id);
		if (!*slot) {
			d3_SelectSceneContext(previous, 1);
			return;
		}
		(*slot)[0x212] |= 0xc;
		(*slot)[0x211] &= ~2;
		(*slot)[0x213] &= ~4;
		((D3_OBJECT*) *slot)->scene_kind = 5;
		d3_UpdateObjectLighting(*slot);
		if (selector == 1) {
			d3_StartChildAnimByName(*slot, "d3_LeftHand");
		}
		else if (selector == 2) {
			d3_StartChildAnimByName(*slot, "d3_RightHand");
		}
		else if (selector == 3) {
			d3_StartChildAnimByName(*slot, "d3_Head");
		}
		d3_SelectSceneContext(previous, 1);
		return;
	}
	previous = d3_CurrentContextIndex;
	d3_SelectSceneContext(d3_GetContextIndex(*(char**) (owner + 0x88)), 1);
	if (*slot) {
		d3_DestroyObject((D3_OBJECT*) *slot);
		*slot = 0;
	}
	d3_SelectSceneContext(previous, 1);
}
