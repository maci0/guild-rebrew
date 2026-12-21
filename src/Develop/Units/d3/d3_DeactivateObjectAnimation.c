#include <string.h>

#define D3_ANIMATION_SLOT_COUNT 3

typedef struct Ent7c {
	int f0;
	int f4;
	char pad8[0x5c];
	char* name;
	int f68;
	int f6c;
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	char pad71[0xb];
} Ent7c;
/* SIZE 0x7c */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00435810 */
/* ADDRESS: GOLDDE 0x00435810 */
void d3_DeactivateObjectAnimation(char* sceneObject, char* animationName)
{
	char* animationSlot;
	char* slotName;
	int slotIndex;

	if (sceneObject == 0) {
		return;
	}
	animationSlot = sceneObject + 0x90;
	for (slotIndex = D3_ANIMATION_SLOT_COUNT; slotIndex != 0; slotIndex--, animationSlot += 0x7c) {
		slotName = *(char**) (animationSlot - 0xc);
		if (slotName != 0 && strcmp(animationName, slotName) == 0) {
			*animationSlot &= 0xfd;
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x004355d0 */
/* ADDRESS: GOLDDETL 0x0042eb90 */
void d3_DeactivateObjectAnimation(char* sceneObject, const char* animationName)
{
	int slotIndex;
	Ent7c* animationSlot;

	if (sceneObject != 0) {
		animationSlot = (Ent7c*) (sceneObject + 0x32c);
		for (slotIndex = D3_ANIMATION_SLOT_COUNT; slotIndex != 0; slotIndex--) {
			if (animationSlot->name != 0 && strcmp(animationName, animationSlot->name) == 0) {
				animationSlot->b1 = 0;
			}
			animationSlot++;
		}
	}
}
#endif
