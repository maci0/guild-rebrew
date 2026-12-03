void __cdecl d3_DeactivateObjectAnimation(char*, char*);
void __cdecl d3_SetObjectAnimationActive(char*, char*, int);

/* ADDRESS: GOLD 0x00404c20 */
void __cdecl ch_SetObjectAnimationPaused(char* obj, int paused)
{
    char* stream;

    if (*(int*) (obj + 0x128) == 0)
        return;
    stream = *(char**) (obj + 0x70);
    if (stream == 0)
        return;

    if (paused) {
        d3_DeactivateObjectAnimation(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, *(char**) (stream + 0x68));
        *(unsigned short*) (obj + 0x8c) |= 4;
    } else {
        d3_SetObjectAnimationActive(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, *(char**) (stream + 0x68), 1);
        *(unsigned short*) (obj + 0x8c) &= ~4;
    }
}
