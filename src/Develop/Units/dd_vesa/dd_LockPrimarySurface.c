/* Inferred name: locks a DirectDraw surface and publishes its pixel layout. */
/* ADDRESS: GOLD 0x0041ddb0 */
void* __cdecl dd_LockPrimarySurface(void* surface)
{
    unsigned int desc[31];
    unsigned int bits;
    unsigned int pitch;
    int result;

    desc[0] = 124;
    do {
        result = ((int (__stdcall*)(void*, void*, void*, unsigned int, void*))
            (*(void***)surface)[25])(surface, 0, desc, 1, 0);
        if (result == 0)
            goto locked;
    } while (result == (int)0x887601c2 &&
        ((int (__stdcall*)(void*))(*(void***)surface)[27])(surface) == 0);
    return 0;
locked:
    bits = desc[21];
    pitch = desc[4];
    *(unsigned int*)0x1464fb4 = bits;
    *(unsigned int*)0x146357c = pitch;
    *(unsigned int*)0x1463588 = pitch;
    *(unsigned int*)0x1464fa0 = bits >> 3;
    *(unsigned int*)0x14661a0 = pitch / *(unsigned int*)0x1463568;
    return (void*)desc[9];
}
