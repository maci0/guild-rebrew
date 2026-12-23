/* clang-format off */
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

extern volatile int gm_GameTicks;
/* clang-format off */
#include "Develop/client_types.h"
extern unsigned char g_633450;
/* clang-format on */

extern float d3_MorphLightRadius;

typedef struct D3_OBJECT_LIGHT_QUERY {
	char* ref;
	unsigned int count;
	char** list;
	unsigned char flag;
} D3_OBJECT_LIGHT_QUERY;

typedef union D3_LIGHT_COLOR {
	unsigned int u;
	unsigned char b[4];
} D3_LIGHT_COLOR;

char* d3_SelectObjectLod(char* object);
void d3_AccumulateObjectLights(char* o, D3_OBJECT_LIGHT_QUERY* q);
void d3_ApplyMaterialVertexColors(char* o, char* mesh, int zero, unsigned int color);
char d3_CollectAffectingLights(char* o, void* q);
char d3_UpdateChildObjectLightCallback(char* o, void* ctx);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);

/* ADDRESS: GOLD 0x00453270 */
/* ADDRESS: GOLDDE 0x00453280 */
char d3_UpdateObjectLighting(char* o)
{
	char* mesh;
	char* p;
	D3_OBJECT_LIGHT_QUERY q;
	D3_LIGHT_COLOR color;
	int i;
	int tmp;
	float v[4];
	float m;
	float s;

	if (*(int*) (o + 0x1cc) == 0) {
		*(char**) (o + 0x1cc) = d3_SelectObjectLod(o);
	}
	mesh = *(char**) (o + 0x1cc);
	if (mesh == 0 || (o[0x212] & 2)) {
		return 0;
	}
	color.u = 0;
	color.b[0] = 0xff;
	d3_SceneRenderLock++;
	d3_UpdateObjectLodAndLighting(o);
	d3_MorphLightRadius = 0.0f;
	p = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++, p += 0x50) {
		*(int*) (p + 0x30) = *(int*) &d3_SceneAmbientColor.x;
		*(int*) (p + 0x34) = *(int*) &d3_SceneAmbientColor.y;
		*(int*) (p + 0x38) = *(int*) &d3_SceneAmbientColor.z;
	}
	q.count = 0;
	q.list = 0;
	q.ref = o;
	q.flag = ((unsigned char) o[0x210] >> 5) & 1;
	d3_VisitSceneObjects(*(char**) (o + 0x208), 0, 10, (char (*)(char*, void*)) d3_CollectAffectingLights, &q);
	if (q.count > 0) {
		q.list = m_alloc(q.count * 4, "d3_light:cache");
		q.count = 0;
		d3_VisitSceneObjects(*(char**) (o + 0x208), 0, 10, (char (*)(char*, void*)) d3_CollectAffectingLights, &q);
		d3_AccumulateObjectLights(o, &q);
		m_FreeTracked(q.list);
		q.list = 0;
	}
	if (g_633450) {
		for (i = 0, p = *(char**) mesh; i < *(int*) (mesh + 8); i++, p += 0x50) {
			v[0] = *(float*) (p + 0x30);
			v[1] = *(float*) (p + 0x34);
			v[2] = *(float*) (p + 0x38);
			m = v[0];
			if (!(m > v[1])) {
				m = v[1];
			}
			if (!(m > v[2])) {
				m = v[2];
			}
			if (m > 255.0f) {
				s = 255.0f / m;
				v[0] = v[0] * s;
				v[1] = v[1] * s;
				v[2] = v[2] * s;
			}
			d3_FloatToInt(&tmp, v[0]);
			p[0x46] = tmp;
			d3_FloatToInt(&tmp, v[1]);
			p[0x45] = tmp;
			d3_FloatToInt(&tmp, v[2]);
			p[0x44] = tmp;
			*(int*) (p + 0x40) = *(int*) (p + 0x44);
		}
	}
	else {
		for (i = 0, p = *(char**) mesh; i < *(int*) (mesh + 8); i++, p += 0x50) {
			v[0] = *(float*) (p + 0x30);
			v[1] = *(float*) (p + 0x34);
			v[2] = *(float*) (p + 0x38);
			d3_FloatToInt(&tmp, v[0] * 0.3f + v[1] * 0.59f + v[2] * 0.11f);
			p[0x46] = (unsigned int) tmp < 0xff ? tmp : 0xff;
			*(int*) (p + 0x40) = *(int*) (p + 0x44);
		}
	}
	d3_ApplyMaterialVertexColors(o, mesh, 0, color.u);
	d3_VisitSceneObjects(*(char**) (o + 0x208), 0, 4, d3_UpdateChildObjectLightCallback, o);
	d3_MorphLightRadius = 0.0f;
	o[0x210] |= 4;
	*(int*) (o + 0x44) = gm_GameTicks;
	*(int*) (*(char**) (o + 0x1ec) + 0x95c) = LightingUpdateCount;
	d3_SceneRenderLock--;
	return 1;
}
