typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct ClipFlags {
    unsigned char active : 1;
    unsigned char update : 1;
} ClipFlags;

typedef struct ObjectFlags {
    unsigned char unused : 3;
    unsigned char update : 1;
} ObjectFlags;

typedef struct Model {
    char pad[0x1e0];
    unsigned int material_count;
} Model;

typedef struct Mesh {
    char pad0[4];
    char *faces;
    char pad8[4];
    int face_count;
    Model *model;
    char **materials;
} Mesh;

typedef struct Object {
    char pad0[0x1cc];
    Mesh *mesh;
    char pad1d0[0x40];
    ObjectFlags flags;
} Object;

typedef struct ClipContext {
    Object *object;
    Mesh *mesh;
    void *buffer;
    char *material;
    char *face;
    void (__cdecl *prepare)(void);
    Vec3 normal;
    float distance;
    ClipFlags flags;
} ClipContext;

extern void *g_63344c;
extern char *g_fc2dec;

void __cdecl m_FreeTracked(void *);
void __cdecl d3_TransformDirectionToView(Object *, char *, Vec3 *, Vec3 *);
void *__cdecl fcn_00454bd0(Object *, char *);
void __cdecl d3_ProjectPointsToScreen(void);

/* ADDRESS: GOLD 0x004554a0 */
Object *d3_PrepareObjectMaterialClipPlane(Object *object, ClipContext *context)
{
    Mesh *mesh;
    Model *model;
    char *material, *face;
    char **materials;
    unsigned int material_count, material_index;
    int face_count, i;
    unsigned char mask;
    Vec3 *normal, *point;

    mesh = object->mesh;
    if (mesh == 0) goto done;
    model = mesh->model;
    if (model == 0 || g_63344c != 0) goto done;

    material_count = model->material_count;
    materials = mesh->materials;
    mask = 0x20;
    for (material_index = 0; material_index < material_count; ++material_index) {
        material = *materials++;
        if (material != 0 && ((unsigned char)material[0x68] & mask))
            goto found_material;
    }
    goto done;

found_material:
    face_count = mesh->face_count;
    if (context->flags.update) context->flags.update = 0;
    context->material = material;
    if (context->mesh != mesh) {
        face = mesh->faces;
        for (i = 0; i < face_count; ++i, face += 0x28) {
            if (*(char **)(face + 0x14) == material) {
                context->mesh = mesh;
                context->object = object;
                context->face = face;
                context->prepare = d3_ProjectPointsToScreen;
                break;
            }
        }
    }

    context->flags.update = object->flags.update;
    if (context->flags.update) {
        face = mesh->faces;
        for (i = 0; i < face_count; ++i, face += 0x28) {
            if (((unsigned char)face[0x24] & 0x80) &&
                *(char **)(face + 0x14) == material)
                break;
        }
        context->flags.active = i < mesh->face_count;
        if (context->buffer != 0) {
            m_FreeTracked(context->buffer);
            context->buffer = 0;
        }
        if (context->flags.active) {
            char *selected_face, *camera, *selected_material;
            Object *owner;
            Vec3 *direction;
            float x;

            selected_face = context->face;
            direction = (Vec3 *)(*(char **)(selected_face + 0x10) + 0x2c);
            camera = g_fc2dec;
            normal = &context->normal;
            d3_TransformDirectionToView(object, camera, direction, normal);
            selected_face = context->face;
            selected_material = context->material;
            owner = context->object;
            point = *(Vec3 **)selected_face;
            x = normal->x;
            context->distance =
                point->z * context->normal.z +
                point->y * context->normal.y + x * point->x;
            context->buffer =
                fcn_00454bd0(owner, selected_material);
        }
    }
    if (context->buffer != 0) return g_63344c = object;
done:
    ;
}
