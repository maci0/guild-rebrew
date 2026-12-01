#if defined(REBREW_GOLD)
void __cdecl d3_InflateObject(char* object);

/* ADDRESS: GOLD 0x00402540 */
void __cdecl ch_EnsureCharacterMeshes(char* character)
{
    char* object;

    object = *(char**) (character + 0x34);
    if (*(int*) (object + 0x1cc) == 0) {
        d3_InflateObject(object);
    }
    object = *(char**) (character + 0x64);
    if (object != 0 && *(int*) (object + 0x1cc) == 0) {
        d3_InflateObject(object);
    }
    if (*(char***) (character + 0x124) != 0) {
        object = **(char***) (character + 0x124);
        if (object != 0 && *(int*) (object + 0x1cc) == 0) {
            d3_InflateObject(object);
        }
    }
    object = *(char**) (character + 0x22c);
    if (object != 0 && *(int*) (object + 0x1cc) == 0) {
        d3_InflateObject(object);
    }
}
#else
/* ADDRESS: GOLDTL 0x00402aa0 */
void __cdecl ch_EnsureCharacterMeshes(char* character)
{
}
#endif
