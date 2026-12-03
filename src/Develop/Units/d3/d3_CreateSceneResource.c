#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_d3d.h"

typedef union ResourceStyle {
    unsigned int value;
    struct {
        unsigned char alpha;
        unsigned char unused;
        unsigned char b0 : 1;
        unsigned char flag : 1;
        unsigned char rest : 6;
        unsigned char high;
    } bits;
} ResourceStyle;

/* ADDRESS: GOLD 0x00448200 */
SCENE_RESOURCE* __cdecl d3_CreateSceneResource(const char* name, unsigned char flag)
{
    ResourceStyle style;
    SCENE_RESOURCE* resource;

    style.value = 0;
    style.bits.alpha = 0x7f;
    style.bits.flag = flag;
    if (d3d_Device != 0 && (*(unsigned char*)0xfe798c & 1)) {
        resource = d3_LoadTexture(name, style.value, 0, 0);
        if (resource != 0) {
            d3_LoadTextureSurface(resource, 0);
        }
        return resource;
    }
    return 0;
}

#include <math.h>
#include <string.h>
void __cdecl d3d_SetViewportProjection(float, float, float, float, float, float);
void __cdecl d3d_BeginScene(unsigned char, int, unsigned char);
void __cdecl d3d_SetBlendAndAlphaState(char, char, unsigned int);
typedef int (__stdcall* D3_QUAD_TEXTURE_METHOD)(void*, int, void*);
typedef int (__stdcall* D3_QUAD_DRAW_METHOD)(void*, int, unsigned int, void*, int, unsigned int);
typedef struct D3_TEXTURE_QUAD_VERTEX {
    float x, y, z, rhw;
    unsigned int diffuse, specular;
    float u, v;
} D3_TEXTURE_QUAD_VERTEX;

/* Inferred: draw a rotated texture quad and restore the caller's viewport. */
/* ADDRESS: GOLD 0x00448270 */
char __cdecl d3_DrawRotatedTextureQuad(SCENE_RESOURCE* texture, int centerX, int centerY,
    float angle, float width, float height, float alpha)
{
    D3_TEXTURE_QUAD_VERTEX vertices[4];
    float corners[4][4];
    float oldWidth, oldHeight, oldX, oldY, halfWidth, halfHeight, textureSize;
    double sine, cosine;
    unsigned int color;
    unsigned char opacity;
    int i;
    opacity = (unsigned char)(int)(alpha * *(double*)0x5eb978);
    if (!texture || texture->level <= 0 || !d3d_Device || !*(unsigned char*)0x633450 || *(int*)0x633b04 > 0) return 0;
    oldWidth = *(float*)0x5f9430;
    oldHeight = *(float*)0x5f9434;
    oldX = *(float*)0x5f9438;
    oldY = *(float*)0x5f943c;
    ++*(int*)0x633b04;
    d3d_SetViewportProjection((float)*(int*)0x1463598, (float)*(int*)0x1463594, 0, 0,
        *(float*)0x5f9440, *(float*)0x5f9444);
    d3d_BeginScene(0, 0, 0);
    memset(vertices, 0, sizeof vertices);
    d3d_LastResult = ((D3_QUAD_TEXTURE_METHOD)(*(void***)d3d_Device)[38])(d3d_Device, 0, texture->com64);
    if (d3d_LastResult != 0) d3d_LogResultError((char*)0x5fbd94, 0x3cd, (char*)0x5fbe34);
    d3d_SetBlendAndAlphaState(((unsigned char*)texture)[0x6c] != 0xff,
        ((unsigned char*)texture)[0x6e] & 1, (((unsigned char*)texture)[0x6e] >> 1) & 1);
    width *= *(float*)0x5eb7ac;
    height *= *(float*)0x5eb7ac;
    textureSize = (float)texture->shifted;
    halfWidth = width * textureSize;
    halfHeight = height * textureSize;
    corners[0][0] = halfWidth; corners[0][1] = halfHeight; corners[0][2] = 1; corners[0][3] = 1;
    corners[1][0] = -halfWidth; corners[1][1] = halfHeight; corners[1][2] = 0; corners[1][3] = 1;
    corners[2][0] = -halfWidth; corners[2][1] = -halfHeight; corners[2][2] = 0; corners[2][3] = 0;
    corners[3][0] = halfWidth; corners[3][1] = -halfHeight; corners[3][2] = 1; corners[3][3] = 0;
    color = ((unsigned int)opacity << 24) | 0xffffff;
    sine = sin(angle);
    cosine = cos(angle);
    for (i = 0; i < 4; ++i) {
        vertices[i].x = (float)(cosine * corners[i][0] - sine * corners[i][1] + centerX);
        vertices[i].y = (float)(sine * corners[i][0] + cosine * corners[i][1] + centerY);
        vertices[i].z = 0;
        vertices[i].rhw = 1;
        vertices[i].diffuse = color;
        vertices[i].u = corners[i][2];
        vertices[i].v = corners[i][3];
    }
    d3d_LastResult = ((D3_QUAD_DRAW_METHOD)(*(void***)d3d_Device)[28])(d3d_Device, 6, 0x1c4, vertices, 4, 1);
    if (d3d_LastResult != 0) d3d_LogResultError((char*)0x5fbd94, 0x3f0, (char*)0x5fbdb8);
    d3d_EndScene();
    d3d_SetViewportProjection(oldWidth, oldHeight, oldX, oldY, *(float*)0x5f9440, *(float*)0x5f9444);
    --*(int*)0x633b04;
    return 1;
}
