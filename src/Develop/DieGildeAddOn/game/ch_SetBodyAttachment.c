#include "Develop/Units/d3/d3_object.h"
int d3_GetContextIndex(char*);
void d3_SelectSceneContext(int, int);
char* d3_CreateSceneModelObject(int, float*, float*, char*);
void d3_StartChildAnimByName(char*, char*);
extern int d3_CurrentContextIndex;
/* ADDRESS: GOLDTL 0x00407800 */
/* ADDRESS: GOLDDETL 0x004069a0 */
/* ADDRESS: GOLD 0x00406c60 */
/* ADDRESS: GOLDDE 0x00406c60 */
void ch_SetBodyAttachment(char* e, int mode, char* name)
{
	char** slot = 0;
	float position[4] = {0, 0, 0, 0};
	float rotation[3] = {0, 0, 0};
	int previous;

	if (mode == 1) {
		slot = (char**) (e + 0x68);
	}
	else if (mode == 2) {
		slot = (char**) (e + 0x64);
	}
	else if (mode == 3) {
		slot = (char**) (e + 0x6c);
	}
	if (name) {
		previous = d3_CurrentContextIndex;
		d3_SelectSceneContext(d3_GetContextIndex(*(char**) (e + 0x88)), 1);
		if (*slot) {
			d3_DestroyObject((D3_OBJECT*) *slot);
			*slot = 0;
		}
		*slot = d3_CreateSceneModelObject(*(int*) (e + 0x34), position, rotation, name);
		if (!*slot) {
			d3_SelectSceneContext(previous, 1);
			return;
		}
#ifdef REBREW_GOLD
		(*slot)[0x212] |= 0xc;
		(*slot)[0x211] &= ~2;
		(*slot)[0x213] &= ~4;
#else
		(*slot)[0x216] |= 3;
		(*slot)[0x214] &= ~0x80;
		(*slot)[0x217] &= ~1;
#endif
		((D3_OBJECT*) *slot)->scene_kind = 5;
#ifdef REBREW_GOLD
		d3_UpdateObjectLighting(*slot);
#endif
		if (mode == 1) {
			d3_StartChildAnimByName(*slot, "d3_LeftHand");
		}
		else if (mode == 2) {
			d3_StartChildAnimByName(*slot, "d3_RightHand");
		}
		else if (mode == 3) {
			d3_StartChildAnimByName(*slot, "d3_Head");
		}
		d3_SelectSceneContext(previous, 1);
		return;
	}
	previous = d3_CurrentContextIndex;
	d3_SelectSceneContext(d3_GetContextIndex(*(char**) (e + 0x88)), 1);
	if (*slot) {
		d3_DestroyObject((D3_OBJECT*) *slot);
		*slot = 0;
	}
	d3_SelectSceneContext(previous, 1);
}
