#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* Offsets of the scene, the texture and two owned blocks of an effect. */
#ifdef REBREW_GOLD
#define EFFECT_SCENE 0x2f0
#define EFFECT_TEXTURE 0xd4
#define EFFECT_BLOCK_B 0xdc
#define EFFECT_BLOCK_C 0xe0
#else
#define EFFECT_SCENE 0x2f4
#define EFFECT_TEXTURE 0xdc
#define EFFECT_BLOCK_B 0x2c
#define EFFECT_BLOCK_C 0x30
#endif

/* ADDRESS: GOLD 0x00455750 */
/* ADDRESS: GOLDDETL 0x00447cd0 */
/* ADDRESS: GOLDDE 0x00455760 */
void d3_FreeMeshObject(char* effect)
{
	char* owner;

	owner = *(char**) (effect + EFFECT_SCENE);
	if (owner == (char*) d3_ActiveScene) {
		*(char**) (*(char**) (effect + 0x314) + 0x318) = *(char**) (effect + 0x318);
		*(char**) (*(char**) (effect + 0x318) + 0x314) = *(char**) (effect + 0x314);
		if (effect == *(char**) (owner + 0xa4)) {
			*(char**) (owner + 0xa4) = *(char**) (effect + 0x314);
		}
		if (effect == *(char**) (owner + 0xa8)) {
			*(char**) (owner + 0xa8) = *(char**) (effect + 0x314);
		}
	}
	else {
		d3_UnlinkFromRenderList(effect);
	}
	if (*(int*) (effect + EFFECT_TEXTURE) != 0) {
		d3_ReleaseTexture(*(int*) (effect + EFFECT_TEXTURE));
	}
	m_FreeTracked(*(void**) (effect + 0x28));
	*(void**) (effect + 0x28) = 0;
	m_FreeTracked(*(void**) (effect + EFFECT_BLOCK_B));
	*(void**) (effect + EFFECT_BLOCK_B) = 0;
	m_FreeTracked(*(void**) (effect + EFFECT_BLOCK_C));
	*(void**) (effect + EFFECT_BLOCK_C) = 0;
	m_FreeTracked(effect);
}
