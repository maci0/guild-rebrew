/* Inferred name: locks a DirectDraw surface and publishes its pixel layout. */
extern unsigned int g_1463568;
extern unsigned int g_146357c;
extern unsigned int g_1463588;
extern unsigned int g_1464fa0;
extern unsigned int g_1464fb4;
extern unsigned int g_14661a0;
/* ADDRESS: GOLD 0x0041ddb0 */
void* dd_LockPrimarySurface(void* surface)
{
    unsigned int desc[31];
    unsigned int bits;
    unsigned int pitch;
    unsigned long quotient;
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
    g_1464fb4 = bits;
    g_146357c = pitch;
    g_1463588 = pitch;
    quotient = pitch / g_1463568;
    bits = bits >> 3;
    g_1464fa0 = bits;
    g_14661a0 = quotient;
    return (void*)desc[9];
}
