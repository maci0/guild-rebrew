#include "Develop/Units/d3/d3_object_view_gold.h"
typedef struct Node Node;

/* SIZE 0x200 */
struct Node {
	char p0[0x4c];
	float off[3];
	char p58[0x14];
	float pivot[3];
	float pos[3];
	char p84[0x108];
	float m[4][4];
	char p1cc[0x30];
	Node* parent;
};

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00458a10 */
void __cdecl d3_TransformPoint(D3_OBJECT_VIEW_GOLD* obj, const float* in, float* out)
{
    float x;
    float y;
    float z;

    out[0] = obj->f_78.f32 + in[0];
    out[1] = obj->f_7c.f32 + in[1];
    out[2] = obj->f_80.f32 + in[2];
    obj = (D3_OBJECT_VIEW_GOLD*) obj->f_1f8.p;
    while (obj != 0) {
        x = obj->f_6c.f32 + out[0];
        y = obj->f_70.f32 + out[1];
        z = obj->f_74.f32 + out[2];
        out[0] = z * obj->f_1ac + y * obj->f_19c + x * obj->f_18c;
        out[1] = z * obj->f_1b0 + y * obj->f_1a0 + x * obj->f_190;
        out[2] = z * obj->f_1b4 + y * obj->f_1a4 + x * obj->f_194;
        out[0] -= obj->f_6c.f32;
        out[1] -= obj->f_70.f32;
        out[2] -= obj->f_74.f32;
        out[0] += obj->f_4c.f32;
        out[1] += obj->f_50.f32;
        out[2] += obj->f_54.f32;
        out[0] += obj->f_78.f32;
        out[1] += obj->f_7c.f32;
        out[2] += obj->f_80.f32;
        obj = (D3_OBJECT_VIEW_GOLD*) obj->f_1f8.p;
    }
}
#else
/* ADDRESS: GOLDTL 0x00455350 */
/* ADDRESS: GOLDDE 0x0044ac00 */
void __cdecl d3_TransformPoint(char* object, float* in, float* out)
{
	Node* n;
	float x;
	float y;
	float z;

	n = (Node*) object;
	out[0] = n->pos[0] + in[0];
	out[1] = n->pos[1] + in[1];
	out[2] = n->pos[2] + in[2];
	n = n->parent;
	while (n != 0) {
		x = n->pivot[0] + out[0];
		y = n->pivot[1] + out[1];
		z = n->pivot[2] + out[2];
		out[0] = z * n->m[2][0] + y * n->m[1][0] + x * n->m[0][0];
		out[1] = z * n->m[2][1] + y * n->m[1][1] + x * n->m[0][1];
		out[2] = z * n->m[2][2] + y * n->m[1][2] + x * n->m[0][2];
		out[0] -= n->pivot[0];
		out[1] -= n->pivot[1];
		out[2] -= n->pivot[2];
		out[0] += n->off[0];
		out[1] += n->off[1];
		out[2] += n->off[2];
		out[0] += n->pos[0];
		out[1] += n->pos[1];
		out[2] += n->pos[2];
		n = n->parent;
	}
}
#endif
