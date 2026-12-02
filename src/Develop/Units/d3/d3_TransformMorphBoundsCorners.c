/* Inferred name: append eight view-space bounds corners to the mesh vertices. */
/* ADDRESS: GOLD 0x00459aa0 */
char* __cdecl d3_TransformMorphBoundsCorners(char* object, char* mesh, float* matrix)
{
    float low[3];
    float high[3];
    float corners[8][4];
    float* point;
    char* slot;
    char* frame;
    char* output;
    char* result;
    int count;
    int i;
    int axis;
    int active;

    count = *(int*)(mesh + 8);
    if (count == 0) return 0;
    result = *(char**)mesh + count * 0x50;
    active = mesh[0x194] != 0;
    if (active) {
        for (axis = 0; axis < 3; axis++) { low[axis] = 1.0e10f; high[axis] = -1.0e10f; }
        slot = mesh + 0x1c;
        for (i = 0; i < 3; i++, slot += 0x7c) {
            if (*(char**)(slot + 0x68) != 0) {
                frame = *(char**)(*(char**)(slot + 0x68) + 0x15c) + *(int*)slot * 0xc0;
                for (axis = 0; axis < 3; axis++)
                    if (!(*(float*)(frame + 0x3c + axis*4) > low[axis])) low[axis] = *(float*)(frame + 0x3c + axis*4);
                for (axis = 0; axis < 3; axis++)
                    if (!(*(float*)(frame + 0x48 + axis*4) < high[axis])) high[axis] = *(float*)(frame + 0x48 + axis*4);
            }
        }
        for (i = 0; i < 8; i++) {
            corners[i][0] = (i & 1) ? high[0] : low[0];
            corners[i][1] = (i & 2) ? high[1] : low[1];
            corners[i][2] = (i & 4) ? high[2] : low[2];
        }
    }
    output = result;
    for (i = 0; i < 8; i++, output += 0x50) {
        if (active) {
            point = corners[i];
            *(float*)output = point[2]*matrix[8] + point[1]*matrix[4] + point[0]*matrix[0] + matrix[12];
        } else {
            point = *(float**)(output + 0x48);
            *(float*)output = point[1]*matrix[4] + matrix[0]*point[0] + matrix[8]*point[2] + matrix[12];
        }
        *(float*)(output + 4) = point[2]*matrix[9] + point[1]*matrix[5] + matrix[1]*point[0] + matrix[13];
        *(float*)(output + 8) = point[2]*matrix[10] + point[1]*matrix[6] + matrix[2]*point[0] + matrix[14];
    }
    return result;
}
