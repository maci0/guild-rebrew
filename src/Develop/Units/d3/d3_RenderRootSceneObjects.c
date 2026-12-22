/* Builds one renderable particle per visible entity slot: allocates the
 * pool record, fills its transform and colour fields and links it into the
 * active list, or re-submits an already lit slot through the device. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int d3_RenderedRootObjectCount;
extern void* d3_PlanarReflectionTarget;
extern int d3_RenderedVertexCount, d3_RenderedFaceCount;
typedef struct {
	char pad0[0x1dc];
	float f1dc;
	int pad1e0;
	int count;
	char pad1e8[0x7c];
	int f264;
	int f268;
	char pad26c[0x35];
	unsigned char f2a1;
} Mesh4385e0;
typedef struct {
	char pad0[0x280];
	char f280[0x90];
	int f310;
	int f314;
	Mesh4385e0* mesh;
	int* f31c;
	int pad320;
	int f324;
	char pad328[0x174];
	int f49c;
} Obj4385e0;
typedef struct {
	int f00;
	int f04;
	int f08;
	int f0c;
	float f10;
	float f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	int f28;
} Particle4385e0;
void* d3_GetObjectMesh(char* o, float* r);
void d3_SelectActiveObjectLights(float a, float b, char* c, void* d, void* e);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x431830: addresses read from its body (D18) */
#define ADDR_1043028 ((int) &d3_PlanarReflectionTarget)
#define D3_DEVICE8_VA 0x65f100
#define ADDR_6B8054 ((int) &d3_RenderedRootObjectCount)
#else
#define ADDR_1043028 ((int) &d3_PlanarReflectionTarget)
#define D3_DEVICE8_VA 0x6b5de0
#define ADDR_6B8054 ((int) &d3_RenderedRootObjectCount)
#endif
/* ADDRESS: GOLDTL 0x004385e0 */
/* ADDRESS: GOLDDETL 0x00431830 */
unsigned char d3_RenderRootSceneObjects(int scene_object)
{
	Obj4385e0* render_object;
	Mesh4385e0* m;
	int drawable_mesh;
	int alpha_chain_anchor;
	int slotIndex;
	float light_radius;
	float light_scale;
	int* rec;
	Particle4385e0* p;
	unsigned char flag;
	extern int d3_RenderedRootObjectCount;

	slotIndex = 0;
	render_object = *(Obj4385e0**) (scene_object + 0x1cc);
	if (render_object->mesh == 0 || render_object->mesh->f264 == 0 || *(int*) (scene_object + 0x1ec) == 0) {
		goto tail;
	}
	drawable_mesh = (int) d3_GetObjectMesh((char*) render_object, &light_radius);
	alpha_chain_anchor = 0;
	flag = 0;
	if (render_object->mesh->f2a1 & 4) {
		*(int*) ADDR_1043028 = scene_object;
	}
	m = render_object->mesh;
	light_radius = light_radius + m->f1dc;
	light_scale = *(float*) (*(int*) (scene_object + 0x1ec) + 0x15f8);
	if (((D3_OBJECT*) scene_object)->scene_kind == 1) {
		light_scale = -light_scale;
	}
	for (; slotIndex < m->count; slotIndex++, m = render_object->mesh) {
		rec = (int*) render_object->f31c[m->count + slotIndex];
		if (drawable_mesh != m->f268 &&
			(*(unsigned char*) ((char*) rec + 0x58) < 0xff || (*(unsigned char*) ((char*) rec + 0x5a) & 1))) {
			p = m_PoolAlloc(&d3_RenderNodePool, 0x2c, 0x10);
			p->f00 = scene_object;
			p->f04 = *(int*) (scene_object + 0x1ec) + 0x48;
			p->f08 = drawable_mesh;
			p->f0c = (int) rec;
			p->f10 = light_radius;
			p->f14 = light_scale;
			p->f18 = slotIndex;
			p->f1c =
				(*(unsigned char*) (scene_object + 0x215) & 0x20) ? render_object->f49c : *(int*) ((char*) rec + 0x58);
			p->f20 = *(int*) ((char*) rec + 0x6c) | render_object->f324;
			p->f24 = alpha_chain_anchor;
			if (alpha_chain_anchor != 0) {
				p->f28 = *(int*) (alpha_chain_anchor + 0x28);
				alpha_chain_anchor = (int) p;
			}
			else {
				p->f28 = (int) d3_AlphaRenderListHead;
				d3_AlphaRenderListHead = p;
			}
		}
		else {
			if (!flag) {
				d3_SelectActiveObjectLights(light_radius, light_scale, render_object->f280, 0, 0);
				(*(void(__stdcall**)(void*, int, void*))(*(int*) (*(int*) D3_DEVICE8_VA) + 0x94))(
					(void*) *(int*) D3_DEVICE8_VA,
					0x100,
					(void*) (*(int*) (scene_object + 0x1ec) + 0x48)
				);
				flag = 1;
			}
			(*(void(__stdcall**)(int, int, int))(*(int*) (*(int*) D3_DEVICE8_VA) + 0xf4))(
				*(int*) D3_DEVICE8_VA,
				0,
				rec[0x14]
			);
			d3_SetRenderMaterialState(
				*(unsigned char*) ((char*) rec + 0x58),
				(*(unsigned char*) ((char*) rec + 0x54) & 1) * 2 | (*(unsigned char*) ((char*) rec + 0x5a) & 1),
				*(int*) ((char*) rec + 0x6c) | render_object->f324,
				(*(unsigned char*) ((char*) rec + 0x5a) >> 1) & 1,
				(*(unsigned char*) ((char*) rec + 0x54) >> 3) & 1
			);
			(*(void(__stdcall**)(int, int))(*(int*) drawable_mesh + 0xc))(drawable_mesh, slotIndex);
		}
	}
tail:
	d3_RenderedVertexCount += render_object->f310;
	d3_RenderedFaceCount += render_object->f314;
	d3_RenderedRootObjectCount++;
	return 1;
}
