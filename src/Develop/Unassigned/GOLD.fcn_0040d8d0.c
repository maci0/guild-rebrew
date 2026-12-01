char* __cdecl d3_SpawnModelObject(char* a0, float* a1, float* a2, char* a3);
char __cdecl d3_UpdateObjectLighting(char* o);
/* ADDRESS: GOLD 0x0040d8d0 */
char *__cdecl fcn_0040d8d0(int *x, int *y, int *z, char **model)
{
    int pos[4];
    int rot[3];
    char *p;
    rot[0] = 0;
    pos[0] = *x;
    pos[1] = *y;
    pos[2] = *z;
    rot[1] = 0;
    rot[2] = 0;
    p = d3_SpawnModelObject(0, (float *)pos, (float *)rot, *model);
    if (p) d3_UpdateObjectLighting(p);
    return p;
}
