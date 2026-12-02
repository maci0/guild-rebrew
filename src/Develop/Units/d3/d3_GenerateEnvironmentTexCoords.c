void __cdecl d3_BuildViewMatrix(char*, char*, int, float*);
char* __cdecl d3_SelectBaseMorphSlot(char*);
void __cdecl d3_NormalizeVector(float*);

/* Inferred name: environment UVs from static or active morph normals. */
/* ADDRESS: GOLD 0x00458e60 */
void __cdecl d3_GenerateEnvironmentTexCoords(char* object, char* mesh)
{
    float matrix[16];
    float reflected[4];
    float x;
    float y;
    float z;
    float nx;
    float ny;
    float nz;
    float factor;
    char* model;
    char* slot;
    char* frame;
    char* vertex;
    float* normal;
    unsigned char* packed;
    char* texture;
    int count;
    int i;

    if (object == 0 || mesh == 0 || (model = *(char**)(mesh + 0x10)) == 0) return;
    count = *(int*)(model + 0x1e0);
    if (count <= 0) return;
    for (i = 0; i < count; i++) {
        texture = (*(char***)(mesh + 0x14))[i];
        if (texture != 0 && (texture[0x68] & 1)) break;
    }
    if (i == count) return;
    d3_BuildViewMatrix(object, (object[0x210] & 0x80) ? 0 : *(char**)0xfc2dec, 1, matrix);
    slot = d3_SelectBaseMorphSlot(mesh);
    frame = 0;
    if (slot != 0) frame = *(char**)(*(char**)(slot + 0x68) + 0x15c) + *(int*)slot * 0xc0;
    vertex = *(char**)mesh;
    for (i = 0; i < *(int*)(mesh + 8); i++, vertex += 0x50) {
        if (vertex[0x4d] != 0) {
            if (frame != 0) {
                packed = *(unsigned char**)(frame + 0xb8) + i * 3;
                x = ((float)packed[0] - 128.0f) * 0.007843138f;
                y = ((float)packed[1] - 128.0f) * 0.007843138f;
                z = ((float)packed[2] - 128.0f) * 0.007843138f;
                nx = matrix[0]*x + matrix[4]*y + matrix[8]*z;
                ny = matrix[1]*x + matrix[5]*y + matrix[9]*z;
                nz = matrix[2]*x + matrix[6]*y + matrix[10]*z;
            } else {
                normal = *(float**)(vertex + 0x48);
                nx = matrix[4]*normal[4] + matrix[8]*normal[5] + matrix[0]*normal[3];
                ny = matrix[5]*normal[4] + matrix[9]*normal[5] + matrix[1]*normal[3];
                nz = matrix[6]*normal[4] + matrix[10]*normal[5] + matrix[2]*normal[3];
            }
            factor = (nx * *(float*)vertex + ny * *(float*)(vertex + 4) + nz * *(float*)(vertex + 8)) * -2.0f;
            reflected[0] = factor * nx + *(float*)vertex;
            reflected[1] = factor * ny + *(float*)(vertex + 4);
            reflected[2] = factor * nz + *(float*)(vertex + 8);
            d3_NormalizeVector(reflected);
            *(float*)(vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
            *(float*)(vertex + 0x24) = (reflected[1] + 1.0f) * 0.5f;
        }
    }
}
