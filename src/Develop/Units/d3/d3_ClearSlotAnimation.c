void d3_RemoveObjectAnimation(char*, int);
void d3_InvalidateSubTreeFlags(char*, int);

#if defined(REBREW_GOLD)
#include <string.h>
#define strcmpi(a, b) _strcmpi((const char*) (a), (const char*) (b))
#define D3_ANIMATION_SLOT_OFFSET 0x178
#else
#define D3_ANIMATION_SLOT_OFFSET 0x484
#endif

/* ADDRESS: GOLDDETL 0x00411820 */
/* ADDRESS: GOLD 0x00411b00 */
/* ADDRESS: GOLDDE 0x00411b00 */
int d3_ClearSlotAnimation(char* sceneObject, int animationName)
{
	int i;
	char* animationList;
	int slotAnimationName;

	for (i = 0; i < 3; i++) {
		animationList = *(char**) (sceneObject + 0x1ec);
		if (animationList != 0) {
			slotAnimationName = *(int*) (animationList + i * 0x7c + D3_ANIMATION_SLOT_OFFSET);
			if (slotAnimationName != 0 && strcmpi(slotAnimationName, animationName) == 0) {
				d3_RemoveObjectAnimation(*(char**) (sceneObject + 0x1ec) + 0xf4, animationName);
				d3_InvalidateSubTreeFlags(sceneObject, 0);
			}
		}
	}
	return 1;
}
