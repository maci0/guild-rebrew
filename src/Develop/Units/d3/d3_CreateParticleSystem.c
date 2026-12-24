#if !defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_particle_system.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* d3_TextureBank;
int d3_LoadOrReuseTexture(char* name, int style, int flags, int control);
void d3_LoadTextureSurface(int texture);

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
			d3_LoadTextureSurface(assetHandle);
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
#else
typedef struct SCENE_RESOURCE {
	char name[0x40];
	int level;
	void* tracked;
	char pad48[4];
	int alias;
	int id;
	char pad54[0x0c];
	void* com60;
	void* com64;
	unsigned char flags;
	char pad69[3];
	unsigned char alpha;
	char pad6d;
	unsigned char color_flags;
	char pad6f;
	unsigned char byte70;
	unsigned char byte71;
	char pad72[2];
	unsigned int shifted;
	unsigned int value;
	unsigned char result;
	unsigned char extra;
	char pad7e[2];
} SCENE_RESOURCE;

typedef struct D3_PARTICLE_SYSTEM {
	int f_0;
	union {
		float f32;
		int s32;
	} f_4;
	int f_8;
	int f_c;
	int f_10;
	int f_14;
	int f_18;
	int f_1c;
	int f_20;
	int f_24;
	union {
		char* p;
		int s32;
	} f_28;
	unsigned char pad_2c[0xa4];
	union {
		int s32;
		unsigned int u32;
	} f_d0;
	int f_d4;
	int f_d8;
	char* particle_points;
	char* particle_polygons;
	union {
		float f32;
		int s32;
	} initial_point_size;
	unsigned char pad_e8[0x1f8];
	int f_2e0;
	unsigned char pad_2e4[0xc];
	int f_2f0;
	unsigned char pad_2f4[7];
	unsigned char f_2fb;
	unsigned char pad_2fc[0x14];
	int f_310;
	char* f_314;
	char* f_318;
} D3_PARTICLE_SYSTEM;

extern int d3_TextureBank;
extern int g_6333cc;
extern int d3_ActiveScene;
extern char* d3_SceneRenderListTail;
extern char g_fb9280[];

SCENE_RESOURCE* d3_LoadOrReuseTexture(const char* name, unsigned int style, unsigned char flags, unsigned char control);
void d3_LoadTextureSurface(SCENE_RESOURCE* resource, int selector);
void* m_alloc(unsigned int size, const char* file_and_line);
void d3_InitSceneObject(char* o);
/* ADDRESS: GOLD 0x00455820 */
/* ADDRESS: GOLDDE 0x00455830 */
char* d3_CreateParticleSystem(
	unsigned int entryCount,
	char* assetName,
	unsigned int a2,
	float initialPointSize,
	int a4,
	int a5
)
{
	D3_PARTICLE_SYSTEM* s;
	int stamp;
	int assetHandle;
	int i;

	s = 0;
	if (initialPointSize > 0.0 && entryCount > 0) {
		assetHandle = (int) d3_LoadOrReuseTexture(assetName, a2, 0, 0);
		if (assetHandle != 0) {
			d3_LoadTextureSurface((SCENE_RESOURCE*) assetHandle, 0);
			s = (D3_PARTICLE_SYSTEM*) m_alloc(0x31c, "d3_par:ParticleSystem");
			s->f_d4 = assetHandle;
			i = (assetHandle - d3_TextureBank) >> 7;
			s->f_d8 = i;
			s->f_d0.s32 = entryCount;
			s->initial_point_size.f32 = initialPointSize;
			s->f_310 = a5;
			s->f_28.p = m_alloc(s->f_d0.u32 * 0x54, "d3_par:Particles");
			s->particle_points = m_alloc(s->f_d0.u32 * 0x140, "d3_par:ParticlePoints");
			s->particle_polygons = m_alloc(s->f_d0.u32 * 0x50, "d3_par:ParticlePolys");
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
			stamp = g_6333cc;
			for (i = 0; i < s->f_d0.s32; i++) {
				*(int*) (s->f_28.p + i * 0x54 + 0x38) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0x3c) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0x40) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 4) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 8) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0x30) = stamp;
				*(int*) (s->f_28.p + i * 0x54 + 0x48) = s->initial_point_size.s32;
				*(unsigned char*) (s->f_28.p + i * 0x54 + 0x51) &= 0xfe;
				*(unsigned char*) (s->f_28.p + i * 0x54 + 0x50) = 0;
				*(int*) (s->f_28.p + i * 0x54 + 0x4c) = -1;
			}
			s->f_2fb |= 8;
			d3_InitSceneObject(((char*) s) + 0xe8);
			s->f_2e0 = a4;
			s->f_2f0 = d3_ActiveScene;
			s->f_318 = d3_SceneRenderListTail;
			s->f_314 = g_fb9280;
			*(char**) (d3_SceneRenderListTail + 0x314) = (char*) s;
			d3_SceneRenderListTail = (char*) s;
		}
	}
	return (char*) s;
}
#endif
