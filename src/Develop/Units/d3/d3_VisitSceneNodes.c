#include "Develop/DieGildeAddOn/game/game_data.h"
extern char *d3_SceneRenderListHead;
extern int g_fc52f0, g_fb9598;
extern float d3_ProjectionDist;
extern char d3_SceneRootSentinel[];
extern float flt_1;
extern float d3_ViewportCenterY;
char d3_MatchObjectTypeMask(int, unsigned int);

/* ADDRESS: GOLD 0x00438e60 */
char d3_VisitSceneNodes(char* scene, char* node, unsigned int flags, void (* callback)(char*))
{
    char* p;
    unsigned int single;

    if (flags == 0)
        return 0;
    if (node != 0) {
        single = flags & 0x200;
        p = node;
        do {
            if (d3_MatchObjectTypeMask(*(int*) (p + 0x218), flags))
                callback(p);
            if (*(char**) (p + 0x1fc) != 0)
                d3_VisitSceneNodes(scene, *(char**) (p + 0x1fc), flags & ~0x200U, callback);
            if (single != 0)
                break;
            p = *(char**) (p + 0x1f0);
            if (p != 0 && (p[0x210] & 1))
                goto fail_1;
        } while (p != 0);
    } else {
        if (scene == (char*) d3_ActiveScene) {
            *(int*) (scene + 0x80) = g_fc52f0;
            *(int*) (scene + 0x84) = (int) d3_SceneRootSentinelTail;
            *(int*) (scene + 0xa4) = (int) d3_SceneRenderListHead;
            *(int*) (scene + 0xa8) = g_fb9598;
        }
        p = *(char**) (scene + 0x80);
        while (p != 0 && p != d3_SceneRootSentinel) {
            d3_VisitSceneNodes(scene, p, flags, callback);
            p = *(char**) (p + 0x1f0);
        }
    }
    goto fail_1;
fail_1:
	return 1;
}

#include <math.h>

/* ADDRESS: GOLD 0x00438f60 */
void d3_ProjectObjectVertices(char* object)
{
    char* mesh;
    char* vertex;
    char* face;
    char* a;
    char* b;
    char* c;
    unsigned int count;
    unsigned int i;
    unsigned int color;
    unsigned char flags;
    double inverse;
    double fog;

    mesh = *(char**)(object + 0x1cc);
    count = *(unsigned int*)(mesh + 8);
    if (*(unsigned char*)0x633450) {
        if (*(unsigned char*)0x6334a4) {
            vertex = *(char**)mesh;
            for (i = count; i != 0; --i, vertex += 0x50) {
                if (*(signed char*)(vertex + 0x4c) < 0) {
                    inverse = flt_1 / *(float*)(vertex + 8);
                    *(float*)(vertex + 0x10) = d3_ProjectionDist * *(float*)vertex * inverse + d3_ViewportCenterX;
                    *(float*)(vertex + 0x14) = *(float*)0xfc2944 * *(float*)(vertex + 4) * inverse + d3_ViewportCenterY;
                    *(int*)(vertex + 0x40) = *(int*)(vertex + 0x44);
                    *(float*)(vertex + 0x1c) = inverse;
                    *(float*)0xfc294c = *(float*)vertex * *(float*)vertex
                        + *(float*)(vertex + 4) * *(float*)(vertex + 4) + *(float*)(vertex + 8) * *(float*)(vertex + 8);
                    if (*(float*)0xfc294c > *(float*)0xfc5330) {
                        fog = (sqrt(*(float*)0xfc294c) - *(float*)0xfc300c) * *(float*)0xfc2948;
                        if (*(double*)0x5eb978 < fog)
                            fog = *(double*)0x5eb978;
                        fog = *(double*)0x5eb978 - fog;
                    } else {
                        fog = *(double*)0x5eb978;
                    }
                    *(unsigned char*)(vertex + 0x4f) = (int)fog;
                }
            }
        } else {
            vertex = *(char**)mesh;
            for (i = count; i != 0; --i, vertex += 0x50) {
                if (*(signed char*)(vertex + 0x4c) < 0) {
                    inverse = flt_1 / *(float*)(vertex + 8);
                    *(float*)(vertex + 0x10) = d3_ProjectionDist * *(float*)vertex * inverse + d3_ViewportCenterX;
                    *(float*)(vertex + 0x14) = *(float*)0xfc2944 * *(float*)(vertex + 4) * inverse + d3_ViewportCenterY;
                    *(int*)(vertex + 0x40) = *(int*)(vertex + 0x44);
                    *(float*)(vertex + 0x1c) = inverse;
                }
            }
        }
        if (*(int*)(object + 0x218) >= 5) {
            if (*(int*)(object + 0x218) == 8)
                color = 0x1f1fff;
            else
                color = ((unsigned int)(unsigned char)(int)*(float*)(object + 0x5c) << 16)
                    | ((unsigned int)(unsigned char)(int)*(float*)(object + 0x60) << 8)
                    | (unsigned char)(int)*(float*)(object + 0x64);
            vertex = **(char***)(object + 0x1cc);
            for (i = count; i != 0; --i, vertex += 0x50)
                *(unsigned int*)(vertex + 0x40) = color;
        }
    } else {
        vertex = *(char**)mesh;
        for (i = count; i != 0; --i, vertex += 0x50) {
            if (*(signed char*)(vertex + 0x4c) < 0) {
                inverse = flt_1 / *(float*)(vertex + 8);
                vertex[0x42] = (unsigned char)vertex[0x46] >> 2;
                *(float*)(vertex + 0x10) = d3_ProjectionDist * *(float*)vertex * inverse + d3_ViewportCenterX;
                *(float*)(vertex + 0x14) = *(float*)0xfc2944 * *(float*)(vertex + 4) * inverse + d3_ViewportCenterY;
                *(float*)(vertex + 0x1c) = inverse;
            }
        }
    }
    mesh = *(char**)(object + 0x1cc);
    face = *(char**)(mesh + 4);
    for (i = *(unsigned int*)(mesh + 0xc); i != 0; --i, face += 0x28) {
        flags = face[0x24];
        if ((signed char)flags < 0) {
            a = *(char**)face;
            b = *(char**)(face + 4);
            c = *(char**)(face + 8);
            if (flags & 0x10) {
                flags |= 0x40;
            } else {
                if (!((*(float*)(a + 0x10) - *(float*)(c + 0x10)) * (*(float*)(a + 0x14) - *(float*)(b + 0x14))
                    > (*(float*)(a + 0x10) - *(float*)(b + 0x10)) * (*(float*)(a + 0x14) - *(float*)(c + 0x14)))
                    || (face[0x26] & 4))
                    continue;
                flags &= 0x7f;
            }
            face[0x24] = flags;
        }
    }
}
