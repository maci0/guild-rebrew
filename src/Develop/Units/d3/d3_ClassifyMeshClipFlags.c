#include "Develop/Units/d3/d3_object.h"
extern float d3_ViewportZFar;

typedef struct ClipVertex {
    float x;
    float y;
    float z;
    char pad[0x40];
    unsigned char c0 : 1;
    unsigned char c1 : 1;
    unsigned char c2 : 1;
    unsigned char c3 : 1;
    unsigned char c4 : 1;
    unsigned char c5 : 1;
    unsigned char c6 : 1;
    unsigned char c7 : 1;
    char pad2[3];
} ClipVertex;

typedef struct ClipVtx {
    char pad[0x4c];
    unsigned char flags;
    char pad2[3];
} ClipVtx;

typedef struct ClipFace {
    ClipVtx* v[3];
    char pad[0x18];
    unsigned char flags;
    char pad1;
    unsigned char flags2;
    char pad2;
} ClipFace;

/* ADDRESS: GOLD 0x00439a60 */
void d3_ClassifyMeshClipFlags(unsigned char mask, char* vertices, int vertex_count, char* faces, int face_count)
{
    ClipVertex* v;
    ClipFace* f;
    ClipVtx* a;
    ClipVtx* b;
    ClipVtx* c;

    v = (ClipVertex*)vertices;
    while (vertex_count > 0) {
        *((char*)v + 0x4c) = 0;
        if (mask & 1)
            v->c0 = d3_FrustumPlanes[0] * v->x + d3_FrustumPlanes[2] * v->z < d3_FrustumPlanes[3];
        if ((mask >> 1) & 1)
            v->c1 = d3_FrustumPlanes[4] * v->x + d3_FrustumPlanes[6] * v->z < d3_FrustumPlanes[7];
        if ((mask >> 2) & 1)
            v->c2 = d3_FrustumPlanes[9] * v->y + d3_FrustumPlanes[10] * v->z < d3_FrustumPlanes[11];
        if ((mask >> 3) & 1)
            v->c3 = d3_FrustumPlanes[13] * v->y + d3_FrustumPlanes[14] * v->z < d3_FrustumPlanes[15];
        if ((mask >> 4) & 1)
            v->c4 = v->z < d3_ViewportZNear;
        if ((mask >> 5) & 1)
            v->c5 = v->z > d3_ViewportZFar;
        v++;
        vertex_count--;
    }
    f = (ClipFace*)faces;
    while (face_count > 0) {
        a = f->v[0];
        f->flags = 0;
        if (a != 0 && !(f->flags2 & 2)) {
            b = f->v[1];
            c = f->v[2];
            if (!(a->flags & b->flags & c->flags & 0x3f)) {
                f->flags = ((a->flags | b->flags | c->flags) & 0x3f) | 0x80;
                a->flags |= 0x80;
                b->flags |= 0x80;
                c->flags |= 0x80;
            }
        }
        f++;
        face_count--;
    }
}
