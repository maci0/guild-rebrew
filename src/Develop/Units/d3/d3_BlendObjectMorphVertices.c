void __cdecl d3_CalcMorphFrameWeights(char*, float*, float*);
void __cdecl d3_GenerateEnvironmentTexCoords(char*, char*);

/* Inferred name: blend position deltas, transform, then generate environment UVs. */
/* ADDRESS: GOLD 0x004592f0 */
void __cdecl d3_BlendObjectMorphVertices(char* object, char* mesh, float* matrix)
{
    char* slot;
    char* frames;
    char* current;
    char* next;
    unsigned char* currentBytes;
    unsigned char* nextBytes;
    char* vertex;
    float* base;
    float scale0[3];
    float scale1[3];
    float bias0[3];
    float bias1[3];
    float currentWeight;
    float nextWeight;
    float stageWeight;
    float currentZ;
    float nextY;
    float nextZ;
    float sumX;
    double x;
    double y;
    double z;
    double depth;
    int first;
    int active;
    int layer;
    int axis;
    int i;

    active = mesh[0x194] != 0;
    if (active) {
        first = 1;
        slot = mesh + 0x1c;
        for (layer = 0; layer < 3; layer++, slot += 0x7c) {
            if (*(char**)(slot + 0x68) != 0 && *(float*)(slot + 0x40) != 0.0f) {
                frames = *(char**)(*(char**)(slot + 0x68) + 0x15c);
                current = frames + *(int*)slot * 0xc0;
                next = frames + *(int*)(slot + 4) * 0xc0;
                currentBytes = *(unsigned char**)(current + 0xb4);
                nextBytes = *(unsigned char**)(next + 0xb4);
                stageWeight = *(float*)(slot + 0x40);
                for (axis = 0; axis < 3; axis++) {
                    scale0[axis] = stageWeight * *(float*)(current + 0x14 + axis * 4);
                    bias0[axis] = stageWeight * *(float*)(current + 8 + axis * 4);
                    scale1[axis] = stageWeight * *(float*)(next + 0x14 + axis * 4);
                    bias1[axis] = stageWeight * *(float*)(next + 8 + axis * 4);
                }
                d3_CalcMorphFrameWeights(slot, &nextWeight, &currentWeight);
                vertex = *(char**)mesh;
                for (i = 0; i < *(int*)(mesh + 8); i++, vertex += 0x50, currentBytes += 3, nextBytes += 3) {
                    currentZ = (currentBytes[2] * scale0[2] + bias0[2]) * currentWeight;
                    nextY = (nextBytes[1] * scale1[1] + bias1[1]) * nextWeight;
                    nextZ = (nextBytes[2] * scale1[2] + bias1[2]) * nextWeight;
                    sumX = (nextBytes[0] * scale1[0] + bias1[0]) * nextWeight
                        + (currentBytes[0] * scale0[0] + bias0[0]) * currentWeight;
                    if (first) {
                        *(float*)vertex = sumX;
                        *(float*)(vertex + 4) = nextY + (currentBytes[1] * scale0[1] + bias0[1]) * currentWeight;
                        *(float*)(vertex + 8) = nextZ + currentZ;
                    } else {
                        *(float*)vertex = sumX + *(float*)vertex;
                        *(float*)(vertex + 4) = nextY + (currentBytes[1] * scale0[1] + bias0[1]) * currentWeight + *(float*)(vertex + 4);
                        *(float*)(vertex + 8) = nextZ + currentZ + *(float*)(vertex + 8);
                    }
                }
                first = 0;
            }
        }
    }
    vertex = *(char**)mesh;
    for (i = 0; i < *(int*)(mesh + 8); i++, vertex += 0x50) {
        base = *(float**)(vertex + 0x48);
        if (active) {
            x = base[0] + *(float*)vertex;
            y = base[1] + *(float*)(vertex + 4);
            z = base[2] + *(float*)(vertex + 8);
            *(float*)vertex = (float)(y * matrix[4] + (z * matrix[8] + x * matrix[0]) + matrix[12]);
            *(float*)(vertex + 4) = (float)(x * matrix[1] + (y * matrix[5] + z * matrix[9]) + matrix[13]);
            depth = x * matrix[2] + (y * matrix[6] + z * matrix[10]) + matrix[14];
        } else {
            *(float*)vertex = base[0] * matrix[0] + (base[1] * matrix[4] + base[2] * matrix[8]) + matrix[12];
            *(float*)(vertex + 4) = base[2] * matrix[9] + (matrix[5] * base[1] + base[0] * matrix[1]) + matrix[13];
            depth = base[0] * matrix[2] + (matrix[6] * base[1] + matrix[10] * base[2]) + matrix[14];
        }
        *(float*)(vertex + 8) = (float)depth;
        if (object[0x211] & 0x20) {
            if (!(*(float*)0xfc5344 < depth)) *(float*)0xfc5344 = (float)depth;
            if (!(*(float*)(vertex + 8) < *(float*)0xfc5338)) *(float*)0xfc5338 = *(float*)(vertex + 8);
        }
    }
    d3_GenerateEnvironmentTexCoords(object, mesh);
}
