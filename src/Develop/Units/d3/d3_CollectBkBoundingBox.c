/* clang-format off */
#include "Develop/DieGildeAddOn/auxillary/bk_box.h"
/* clang-format on */
/* SIZE 0x60 */

/* SIZE 0x50 */
typedef struct BoxVtx {
	float p[3];
	char padc[0x44];
} BoxVtx;

typedef BoxVtx* (*BoxFn)(char* name, char* obj, float* m);

extern int g_aux_entity_count;

int _strnicmp(const char* a, const char* b, int n);
int strcmpi(const char* a, const char* b);
void* realloc(void* p, int size);

/* ADDRESS: GOLDTL 0x004bd1e0 */
char d3_CollectBkBoundingBox(char* name)
{
	float m[16];
	BoxVtx* v;
	char* d;
	char* obj;
	int i;

	if (_strnicmp(name, "bk_", 3) != 0 && _strnicmp(name, "!bk_", 4) != 0) {
		return 1;
	}
	for (i = 0; i < g_aux_entity_count; i++) {
		if (strcmpi(name, g_aux_entity_buffer[i].name) == 0) {
			return 1;
		}
	}
	obj = *(char**) (name + 0x1cc);
	m[1] = m[2] = m[3] = m[4] = m[6] = m[7] = m[8] = m[9] = m[11] = m[12] = m[13] = m[14] = 0.0f;
	m[0] = m[5] = m[10] = m[15] = 1.0f;
	v = (*(BoxFn*) (*(char**) (obj + 0x318) + 0x1f0))(name, obj, m);
	g_aux_entity_buffer = realloc(g_aux_entity_buffer, (g_aux_entity_count + 1) * sizeof(BK_BOX));
	d = g_aux_entity_buffer[g_aux_entity_count].name;
	strcpy(d, name);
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
	return 1;
}
