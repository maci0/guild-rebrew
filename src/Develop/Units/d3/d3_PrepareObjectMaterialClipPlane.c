#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct Vec3 Vec3;
void __cdecl d3_TransformDirectionToView(char*, char*, Vec3*, Vec3*);

/* Inferred from material selection and the cached transformed plane. */
/* ADDRESS: GOLD 0x004554a0 */
void __cdecl d3_PrepareObjectMaterialClipPlane(char* object, char* context)
{
    char *mesh, *model, *material, *face, *point;
    char** materials;
    unsigned int material_count, material_index;
    int face_count, i;
    mesh = *(char**)(object + 0x1cc);
    if (mesh == 0) return;
    model = *(char**)(mesh + 0x10);
    if (model == 0 || *(int*)0x63344c != 0) return;
    material_count = *(unsigned int*)(model + 0x1e0);
    materials = *(char***)(mesh + 0x14);
    for (material_index = 0; material_index < material_count; ++material_index) {
        material = materials[material_index];
        if (material != 0 && (material[0x68] & 0x20)) break;
    }
    if (material_index == material_count) return;
    face_count = *(int*)(mesh + 0xc);
    if (context[0x28] & 2) context[0x28] &= 0xfd;
    *(char**)(context + 0xc) = material;
    if (*(char**)(context + 4) != mesh) {
        face = *(char**)(mesh + 4);
        for (i = 0; i < face_count; ++i, face += 0x28) {
            if (*(char**)(face + 0x14) == material) {
                *(char**)(context + 4) = mesh;
                *(char**)context = object;
                *(char**)(context + 0x10) = face;
                *(void**)(context + 0x14) = (void*)0x454eb0;
                break;
            }
        }
    }
    context[0x28] = (context[0x28] & ~2) | (((unsigned char)object[0x210] >> 2) & 2);
    if (context[0x28] & 2) {
        face = *(char**)(mesh + 4);
        for (i = 0; i < face_count; ++i, face += 0x28) {
            if ((face[0x24] & 0x80) && *(char**)(face + 0x14) == material) break;
        }
        context[0x28] = (context[0x28] & ~1) | (i < *(int*)(mesh + 0xc));
        if (*(void**)(context + 8) != 0) {
            m_FreeTracked(*(void**)(context + 8));
            *(void**)(context + 8) = 0;
        }
        if (context[0x28] & 1) {
            d3_TransformDirectionToView(object, d3_ActiveCamera,
                (Vec3*)(*(char**)(*(char**)(context + 0x10) + 0x10) + 0x2c),
                (Vec3*)(context + 0x18));
            point = **(char***)(context + 0x10);
            *(float*)(context + 0x24) = *(float*)(point + 8) * *(float*)(context + 0x20) +
                *(float*)(point + 4) * *(float*)(context + 0x1c) +
                *(float*)(context + 0x18) * *(float*)point;
            *(void**)(context + 8) = ((void* (__cdecl*)(void*, void*))0x454bd0)(
                *(void**)context, *(void**)(context + 0xc));
        }
    }
    if (*(void**)(context + 8) != 0) *(char**)0x63344c = object;
}
