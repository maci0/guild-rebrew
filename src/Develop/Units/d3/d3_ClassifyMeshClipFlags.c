#include "Develop/Units/d3/d3_object.h"
extern float d3_ViewportZFar;
/* ADDRESS: GOLD 0x00439a60 */
void __cdecl d3_ClassifyMeshClipFlags(unsigned char mask, char* vertices, int vertex_count, char* faces, int face_count)
{
    char* a;
    char* b;
    char* c;
    unsigned char fa;
    unsigned char fb;
    unsigned char fc;
    float* plane;

    plane = (float*)0xfc5068;
    while (vertex_count > 0) {
        vertices[0x4c] = 0;
        if (mask & 1)
            vertices[0x4c] = plane[0] * *(float*)vertices + plane[2] * *(float*)(vertices + 8) < plane[3];
        if (mask & 2)
            vertices[0x4c] |= (plane[4] * *(float*)vertices + plane[6] * *(float*)(vertices + 8) < plane[7]) << 1;
        if (mask & 4)
            vertices[0x4c] |= (plane[10] * *(float*)(vertices + 8) + plane[9] * *(float*)(vertices + 4) < plane[11]) << 2;
        if (mask & 8)
            vertices[0x4c] |= (plane[14] * *(float*)(vertices + 8) + plane[13] * *(float*)(vertices + 4) < plane[15]) << 3;
        if (mask & 0x10)
            vertices[0x4c] |= (*(float*)(vertices + 8) < d3_ViewportZNear) << 4;
        if (mask & 0x20)
            vertices[0x4c] |= (*(float*)(vertices + 8) > d3_ViewportZFar) << 5;
        vertices += 0x50;
        --vertex_count;
    }
    while (face_count > 0) {
        a = *(char**)faces;
        faces[0x24] = 0;
        if (a != 0 && !(faces[0x26] & 2)) {
            b = *(char**)(faces + 4);
            c = *(char**)(faces + 8);
            fa = a[0x4c];
            fb = b[0x4c];
            fc = c[0x4c];
            if (!(fa & fb & fc & 0x3f)) {
                faces[0x24] = ((fa | fb | fc) & 0x3f) | 0x80;
                a[0x4c] |= 0x80;
                b[0x4c] |= 0x80;
                c[0x4c] |= 0x80;
            }
        }
        faces += 0x28;
        --face_count;
    }
}
