#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_tl.h"

#include <string.h>

extern int d3_TextureRootDir;
extern int d3_DefaultMipLevels;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d3_TextureBank;
extern int d3_TextureScrollUOffsets[32];
extern int d3_NextTextureId;
extern int d3_TextureScrollVOffsets[32];
extern int d3_TextureScrollLastTick;
extern char str_d3_ts_InitTextures_tex[];

void* m_alloc(int, void*);

/* ADDRESS: GOLDDETL 0x00450f90 */
void d3_InitTextures(unsigned int texture_slot_count, int default_mip_levels)
{
	d3_TextureRootDir = 0;
	d3_TextureBankCount = texture_slot_count;
	d3_DefaultMipLevels = default_mip_levels;
	d3_TextureCount = 0;
	(*(void**) &d3_TextureBank) = m_alloc(texture_slot_count * sizeof(D3_TEXTURE_TL), str_d3_ts_InitTextures_tex);
	memset(d3_TextureScrollUOffsets, 0, sizeof(d3_TextureScrollUOffsets));
	d3_NextTextureId = 0;
	memset(d3_TextureScrollVOffsets, 0, sizeof(d3_TextureScrollVOffsets));
	d3_TextureScrollLastTick = gm_GameTicks;
}
