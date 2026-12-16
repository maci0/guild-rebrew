#include "Develop/DieGildeAddOn/auxillary/bk_box.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

typedef struct BoxVtx {
	float p[3];
	char padc[0x44];
} BoxVtx;

typedef BoxVtx* (*BoxFn)(char* name, char* obj, float* m);

typedef struct Query {
	int count;
	char* list[0x200];
	char path[0x80];
} Query;

extern int g_aux_entity_count;

void d3_VisitSceneObjects(int scene, int node, int flags, int (*callback)(), Query* context);
#ifdef REBREW_GOLD
#include "d3_gold_scene_visit.h"
#endif
void d3_RegisterSceneObjectTl(char* o);
void d3_SetNodePosition(char* o, float* pos);
void d3_SetObjectRotation(char* o, float* rot);
void d3_DetachSceneObject(char* o);
#if defined(REBREW_GOLD)
void d3_SetIdentityMatrix4x4(float* m);
#define D3_OBJ_PARENT_OFF 0x1f8
#define D3_OBJ_CHILD_OFF 0x1fc
#define D3_OBJ_NEXT_OFF 0x1f0
#else
#define D3_OBJ_PARENT_OFF 0x1fc
#define D3_OBJ_CHILD_OFF 0x200
#define D3_OBJ_NEXT_OFF 0x1f4
#endif

/* ADDRESS: GOLDTL 0x00513d40 */
/* ADDRESS: GOLDDE 0x004fe8e0 */
void d3_PlaceBuildingProxyBoxes(char* name)
{
	char* c;
	char* next;
	char* e;
	char* oo;
	char* o;
	BoxVtx* v;
	int i;
	int j;
	Query q;
	float m[16];

	memset(&q, 0, sizeof(q));
	strcpy(q.path, name);
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1c0, d3_CollectMatchingSceneObjects, &q);
	if (q.count == 0) {
		return;
	}
	o = q.list[0];
	if (_strnicmp(name, "bk_", 3) == 0 || _strnicmp(name, "!bk_", 4) == 0) {
		for (i = 0; i < g_aux_entity_count; i++) {
			if (strcmpi(name, g_aux_entity_buffer[i].name) == 0) {
				break;
			}
		}
		if (i >= g_aux_entity_count) {
#if defined(REBREW_GOLD)
			d3_SetIdentityMatrix4x4(m);
			v = (*(BoxFn*) (*(char**) (*(char**) (o + 0x1cc) + 0x10) + 0x1f4))(o, *(char**) (o + 0x1cc), m);
#else
			m[1] = m[2] = m[3] = m[4] = m[6] = m[7] = m[8] = m[9] = m[11] = m[12] = m[13] = m[14] = 0.0f;
			m[0] = m[5] = m[10] = m[15] = 1.0f;
			v = (*(BoxFn*) (*(char**) (*(char**) (o + 0x1cc) + 0x318) + 0x1f0))(o, *(char**) (o + 0x1cc), m);
#endif
			g_aux_entity_buffer = realloc(g_aux_entity_buffer, (1 + g_aux_entity_count) * sizeof(BK_BOX));
			strcpy(g_aux_entity_buffer[g_aux_entity_count].name, name);
			g_aux_entity_buffer[g_aux_entity_count].lo[0] = v->p[0];
			g_aux_entity_buffer[g_aux_entity_count].lo[1] = v->p[1];
			g_aux_entity_buffer[g_aux_entity_count].lo[2] = v->p[2];
			g_aux_entity_buffer[g_aux_entity_count].hi[0] = v->p[0];
			g_aux_entity_buffer[g_aux_entity_count].hi[1] = v->p[1];
			g_aux_entity_buffer[g_aux_entity_count].hi[2] = v->p[2];
			for (i = 1; i < 8; i++) {
				g_aux_entity_buffer[g_aux_entity_count].lo[0] =
					(double) v[i].p[0] < (double) g_aux_entity_buffer[g_aux_entity_count].lo[0]
						? v[i].p[0]
						: g_aux_entity_buffer[g_aux_entity_count].lo[0];
				g_aux_entity_buffer[g_aux_entity_count].lo[1] =
					(double) v[i].p[1] < (double) g_aux_entity_buffer[g_aux_entity_count].lo[1]
						? v[i].p[1]
						: g_aux_entity_buffer[g_aux_entity_count].lo[1];
				g_aux_entity_buffer[g_aux_entity_count].lo[2] =
					(double) v[i].p[2] < (double) g_aux_entity_buffer[g_aux_entity_count].lo[2]
						? v[i].p[2]
						: g_aux_entity_buffer[g_aux_entity_count].lo[2];
				g_aux_entity_buffer[g_aux_entity_count].hi[0] =
					(double) v[i].p[0] > (double) g_aux_entity_buffer[g_aux_entity_count].hi[0]
						? v[i].p[0]
						: g_aux_entity_buffer[g_aux_entity_count].hi[0];
				g_aux_entity_buffer[g_aux_entity_count].hi[1] =
					(double) v[i].p[1] > (double) g_aux_entity_buffer[g_aux_entity_count].hi[1]
						? v[i].p[1]
						: g_aux_entity_buffer[g_aux_entity_count].hi[1];
				g_aux_entity_buffer[g_aux_entity_count].hi[2] =
					(double) v[i].p[2] > (double) g_aux_entity_buffer[g_aux_entity_count].hi[2]
						? (*(2 + v[i].p))
						: (*(2 + g_aux_entity_buffer[g_aux_entity_count].hi));
			}
			g_aux_entity_count++;
		}
	}
	for (j = 0; j < q.count; j++) {
		oo = q.list[j];
		e = d3_SpawnObject(2, name);
		d3_RegisterSceneObjectTl(e);
		d3_ReparentObject((struct Ent*) e, *(struct Ent**) (oo + D3_OBJ_PARENT_OFF));
		d3_SetNodePosition(e, (float*) (oo + 0x4c));
		d3_SetObjectRotation(e, (float*) (oo + 0x84));
		c = *(char**) (oo + D3_OBJ_CHILD_OFF);
		while (c != 0) {
			next = *(char**) (c + D3_OBJ_NEXT_OFF);
			d3_ReparentObject((struct Ent*) c, (struct Ent*) e);
			c = next;
		}
		d3_DetachSceneObject(oo);
	}
}
