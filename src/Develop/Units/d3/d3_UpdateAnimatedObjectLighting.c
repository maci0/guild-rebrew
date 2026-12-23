#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/m_alloc/m_alloc.h"

typedef struct D3_LIGHT_COLOR {
	float r;
	float g;
	float b;
} D3_LIGHT_COLOR;

/* SIZE 0x50 */
typedef struct D3_LIT_VERTEX {
	char pad00[0x30];
	D3_LIGHT_COLOR color;
	char pad3c[8];
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	char pad47[9];
} D3_LIT_VERTEX;

typedef struct D3_LIGHT_QUERY {
	char* ref;
	unsigned int count;
	char** list;
	unsigned char flag;
} D3_LIGHT_QUERY;

extern float d3_SceneAmbientColor[3];
extern float d3_SceneAmbientColorG;
extern float d3_SceneAmbientColorB;
extern float d3_MorphLightRadius;
extern unsigned char g_633450;

char* d3_SelectObjectLod(char* object);
void d3_TransformPointToRef(char* object, char* camera, float* position, float* out);
void d3_TransformMorphNormalsToView(char* object, char* mesh, char* morph_frame);
char d3_CollectAffectingLights(char* object, void* query);
char d3_AccumulateObjectLights(char* object, D3_LIGHT_QUERY* query);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);

/* Relights the current mesh of an animated object with the lights around it. */
/* ADDRESS: GOLD 0x004535a0 */
/* ADDRESS: GOLDDE 0x004535b0 */
void d3_UpdateAnimatedObjectLighting(char* object, char* morph_frame)
{
	char* mesh;
	D3_LIT_VERTEX* vertex;
	D3_LIGHT_QUERY query;
	float color[4];
	float radius;
	float peak;
	int grey;
	int i;

	if (object[0x212] & 2) {
		return;
	}
	if (*(char**) (object + 0x1cc) == 0) {
		*(char**) (object + 0x1cc) = d3_SelectObjectLod(object);
		if (*(char**) (object + 0x1cc) == 0) {
			return;
		}
	}
	mesh = *(char**) (object + 0x1cc);
	d3_SceneRenderLock++;
	d3_TransformPointToRef(object, d3_ActiveCamera, (float*) (object + 0x4c), (float*) (object + 0x1d8));
	if (morph_frame != 0) {
		d3_MorphLightRadius = *(float*) (morph_frame + 0x38);
	}
	else {
		d3_MorphLightRadius = 0.0f;
	}
	radius = d3_MorphLightRadius + *(float*) (*(char**) (mesh + 0x10) + 0x1d4);
	*(float*) (object + 0x1e4) = radius * radius;
	d3_TransformMorphNormalsToView(object, mesh, morph_frame);
	vertex = *(D3_LIT_VERTEX**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++, vertex++) {
		vertex->color.r = d3_SceneAmbientColor[0];
		vertex->color.g = d3_SceneAmbientColorG;
		vertex->color.b = d3_SceneAmbientColorB;
	}
	query.count = 0;
	query.list = 0;
	query.ref = object;
	query.flag = ((unsigned char) object[0x210] >> 5) & 1;
	d3_VisitSceneObjects(*(char**) (object + 0x208), 0, 0xe, d3_CollectAffectingLights, &query);
	if (query.count > 0) {
		query.list = m_alloc(query.count * sizeof(char*), "d3_light:cache");
		query.count = 0;
		d3_VisitSceneObjects(*(char**) (object + 0x208), 0, 0xe, d3_CollectAffectingLights, &query);
		d3_AccumulateObjectLights(object, &query);
		m_FreeTracked(query.list);
		query.list = 0;
	}
	if (g_633450) {
		vertex = *(D3_LIT_VERTEX**) mesh;
		for (i = 0; i < *(int*) (mesh + 8); i++, vertex++) {
			color[0] = vertex->color.r;
			color[1] = vertex->color.g;
			color[2] = vertex->color.b;
			peak = color[0];
			if (!(color[0] > color[1])) {
				peak = color[1];
			}
			if (!(peak > color[2])) {
				peak = color[2];
			}
			if (peak > 255.0) {
				peak = 255.0f / peak;
				color[0] *= peak;
				color[1] *= peak;
				color[2] *= peak;
			}
			d3_FloatToInt(&grey, color[0]);
			vertex->red = (unsigned char) grey;
			d3_FloatToInt(&grey, color[1]);
			vertex->green = (unsigned char) grey;
			d3_FloatToInt(&grey, color[2]);
			vertex->blue = (unsigned char) grey;
		}
	}
	else {
		vertex = *(D3_LIT_VERTEX**) mesh;
		for (i = 0; i < *(int*) (mesh + 8); i++, vertex++) {
			color[0] = vertex->color.r;
			color[1] = vertex->color.g;
			color[2] = vertex->color.b;
			d3_FloatToInt(&grey, color[0] * 0.3f + color[1] * 0.59f + color[2] * 0.11f);
			vertex->red = (unsigned char) ((unsigned int) grey < 0xff ? grey : 0xff);
		}
	}
	*(int*) (object + 0x44) = gm_GameTicks;
	*(int*) (*(char**) (object + 0x1ec) + 0x95c) = LightingUpdateCount;
	d3_SceneRenderLock--;
}
