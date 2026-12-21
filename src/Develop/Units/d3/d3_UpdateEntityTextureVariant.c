#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d3_Universes[];
extern char SelectTextureSet(void* e, void* o, unsigned char lod, char refresh);

/* ADDRESS: GOLDTL 0x004fdcf0 */
/* ADDRESS: GOLDDETL 0x004e9770 */
/* ADDRESS: GOLDDE 0x004fb5a0 */
void d3_UpdateEntityTextureVariant(int* entityRecord)
{
	char* sceneObject;
	char* sceneContext;
	char* textureResource;
	char* variantInfo;
	unsigned int variantIndex;

	variantIndex = 0;
	if (entityRecord == 0) {
		return;
	}
	sceneObject = *(char**) ((char*) entityRecord + 0x184);
	if (sceneObject == 0) {
		return;
	}
	sceneContext = *(char**) (sceneObject + 0x34);
	textureResource = *(char**) (sceneContext + 0x1ec) + 0xf4;
#if defined(REBREW_GOLD)
	variantInfo = *(char**) (textureResource + 0x10);
#else
	variantInfo = *(char**) (textureResource + 0x318);
#endif
	if (*(char**) (sceneObject + 0x88) != d3_Universes) {
#if defined(REBREW_GOLD)
		if (*(int*) (variantInfo + 0x1e4) <= 4) {
			variantIndex = (unsigned int) entityRecord[1] % (unsigned int) *(int*) (variantInfo + 0x1e4);
		}
		else {
			variantIndex = (unsigned int) entityRecord[1] & 3;
		}
#else
		if (*(int*) (variantInfo + 0x1e8) <= 4) {
			variantIndex = (unsigned int) entityRecord[1] % (unsigned int) *(int*) (variantInfo + 0x1e8);
		}
		else {
			variantIndex = (unsigned int) entityRecord[1] & 3;
		}
#endif
		sceneObject[0x23a] = variantIndex;
	}
	if (ch_RenderSceneId == *(int*) (sceneObject + 0x2c)) {
		SelectTextureSet(sceneContext, textureResource, variantIndex, 1);
	}
}
