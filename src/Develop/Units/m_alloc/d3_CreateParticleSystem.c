#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_particle_system.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* d3_TextureBank;
int d3_LoadOrReuseTexture(char* name, int style, int flags, int control);
void d3_LoadTextureSurfaceTl(int texture);

/* ADDRESS: GOLDTL 0x004524e0 */
/* ADDRESS: GOLDDETL 0x00447d90 */
char* d3_CreateParticleSystem(
	unsigned int entryCount,
	char* assetName,
	int textureFlags,
	float particleParameter,
	int a4,
	int a5
)
{
	D3_PARTICLE_SYSTEM* s;
	int stamp;
	int assetHandle;
	int i;

	s = 0;
	if (particleParameter > 0.0 && entryCount > 0) {
		assetHandle = d3_LoadOrReuseTexture(assetName, textureFlags, 0, 0);
		if (assetHandle != 0) {
			d3_LoadTextureSurfaceTl(assetHandle);
			s = m_alloc(0x31c, "d3_par:ParticleSystem");
			s->f_dc = assetHandle;
			i = (assetHandle - (int) d3_TextureBank) / 0x70;
			s->f_d8.s32 = entryCount;
			s->f_e4.f32 = particleParameter;
			s->f_e0 = i;
			s->f_310 = a5;
			s->f_28.p = m_alloc(s->f_d8.u32 * 0x54, "d3_par:Particles");
			s->f_2c = m_alloc(s->f_d8.u32 * 4, "d3_par:TexIndices");
			s->f_30 = m_alloc(s->f_d8.u32 * 4, "d3_par:PartIndices");
			s->f_0 = 0;
			s->f_4.s32 = 0;
			s->f_8 = 0;
			s->f_c = 0;
			s->f_10 = 0;
			s->f_14 = 0;
			s->f_18 = 0;
			s->f_1c = 0;
			s->f_24 = 0;
			s->f_20 = 0;
			stamp = gm_GameTicks;
			for (i = 0; i < s->f_d8.s32; i++) {

				*(int*) (s->f_28.p + i * 0x54 + 0x38) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0x3c) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0x40) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 4) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 8) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0x30) = stamp;
				*(int*) (s->f_28.p + i * 0x54 + 0x48) = s->f_e4.s32;
				*(unsigned char*) (s->f_28.p + i * 0x54 + 0x51) &= 0xfe;
				*(unsigned char*) (s->f_28.p + i * 0x54 + 0x50) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0x4c) = -1;
			}
			s->f_2ff |= 2;
			d3_InitSceneObject(((char*) s) + 0xe8);
			s->f_2e4 = a4;
			s->f_2f4 = d3_ActiveScene;
			s->f_318 = d3_SceneRenderListTail;
			s->f_314 = d3_SceneRenderListTailSentinel;
			*(char**) (d3_SceneRenderListTail + 0x314) = (char*) s;
			d3_SceneRenderListTail = (char*) s;
		}
	}
	return (char*) s;
}
