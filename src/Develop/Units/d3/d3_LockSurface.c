/* Surface vtable slots: Lock at +0x64, Restore at +0x6c. */
typedef int (__stdcall* SurfLock)(void*, void*, unsigned int*, unsigned int, void*);
typedef int (__stdcall* SurfRestore)(void*);

/* Locks the surface, restoring it while Lock reports 0x887601c2 (surface
 * lost), publishes pitch and pixel depth, and returns the surface pointer
 * (0 on failure). The globals have no Gold data names yet. */
typedef int (__stdcall *SurfLock)(void *, void *, unsigned int *, unsigned int, void *);
typedef int (__stdcall *SurfRestore)(void *);
extern unsigned int g_1464fb4;
extern unsigned int g_146357c;
extern unsigned int g_1463588;
extern unsigned int g_1463568;
extern unsigned int g_14661a0;
extern unsigned int g_1464fa0;
/* ADDRESS: GOLD 0x0041de30 */
void *__cdecl d3_LockSurface(void *surface, unsigned int flags)
{
    unsigned int desc[0x7c / 4];
    unsigned int bits;
    unsigned int pitch;
    int hr;

    desc[0] = 0x7c;
    flags |= 0x801;
    do {
        hr = ((SurfLock)(*(void ***)surface)[0x64 / 4])(surface, 0, desc, flags, 0);
        if (hr == 0) {
            goto locked;
        }
    } while (hr == (int)0x887601c2 &&
             ((SurfRestore)(*(void ***)surface)[0x6c / 4])(surface) == 0);
    return 0;

locked:
    bits = desc[0x54 / 4];
    pitch = desc[0x10 / 4];
    g_1464fb4 = bits;
    g_146357c = pitch;
    g_1463588 = pitch;
    g_1464fa0 = bits >> 3;
    g_14661a0 = pitch / g_1463568;
    return (void *)desc[0x24 / 4];
}

void* __cdecl dd_LockPrimarySurface(void* surface);

/* Inferred name: select software storage or lock the DirectDraw surface. */
/* ADDRESS: GOLD 0x0041dec0 */
char __cdecl dd_LockDrawingBuffer(void)
{
    void* buffer;

    switch (*(unsigned int*)0x14635ac) {
    case 0:
        buffer = *(void**)0x14635a0;
        if (buffer != 0) {
            *(void**)0x1463590 = buffer;
            *(int*)0x1463588 = -*(int*)0x1464fac;
            *(int*)0x14661a0 = -*(int*)0x1463598;
            return 1;
        }
        *(void**)0x1463590 = *(void**)0x1463584;
        *(int*)0x1463588 = *(int*)0x1464fac;
        *(int*)0x14661a0 = *(int*)0x1463598;
        return 1;
    case 1:
    case 3:
        buffer = dd_LockPrimarySurface(*(void**)0x631208);
        *(void**)0x1463590 = buffer;
        return buffer != 0;
    case 2:
    case 4:
        *(void**)0x1463590 = *(void**)0x1463584;
        *(int*)0x1463588 = *(int*)0x1464fac;
        *(int*)0x14661a0 = *(int*)0x1463598;
        return 1;
    default:
        return 0;
    }
}

/* Inferred name: DirectDraw path uses the helper that adds flags 0x801. */
/* ADDRESS: GOLD 0x0041df80 */
char __cdecl dd_LockDrawingBufferWithWait(void)
{
    void* buffer;

    switch (*(unsigned int*)0x14635ac) {
    case 0:
        buffer = *(void**)0x14635a0;
        if (buffer != 0) {
            *(void**)0x1463590 = buffer;
            *(int*)0x1463588 = -*(int*)0x1464fac;
            *(int*)0x14661a0 = -*(int*)0x1463598;
            return 1;
        }
        *(void**)0x1463590 = *(void**)0x1463584;
        *(int*)0x1463588 = *(int*)0x1464fac;
        *(int*)0x14661a0 = *(int*)0x1463598;
        return 1;
    case 1:
    case 3:
        buffer = d3_LockSurface(*(void**)0x631208, 0);
        *(void**)0x1463590 = buffer;
        return buffer != 0;
    case 2:
    case 4:
        *(void**)0x1463590 = *(void**)0x1463584;
        *(int*)0x1463588 = *(int*)0x1464fac;
        *(int*)0x14661a0 = *(int*)0x1463598;
        return 1;
    default:
        return 0;
    }
}

/* Inferred name: releases the active drawing buffer for valid display modes. */
/* ADDRESS: GOLD 0x0041e050 */
void __cdecl dd_UnlockDrawingBuffer(void)
{
    void* surface;

    if (*(void**)0x1463590 != 0) {
        switch (*(unsigned int*)0x14635ac) {
        case 1:
        case 3:
            surface = *(void**)0x631208;
            ((int (__stdcall*)(void*, void*))(*(void***)surface)[32])(surface, 0);
        case 0:
        case 2:
        case 4:
            *(void**)0x1463590 = 0;
        }
    }
}

/* Inferred name: color-fill Blt, restoring and retrying a lost surface. */
/* ADDRESS: GOLD 0x0041e0a0 */
char __cdecl dd_FillSurfaceRect(void* surface, void* rect, unsigned int color)
{
    unsigned int effects[25];
    int result;

    effects[0] = 100;
    effects[20] = color;
    do {
        result = ((int (__stdcall*)(void*, void*, void*, void*, unsigned int, void*))
            (*(void***)surface)[5])(surface, rect, 0, 0, 0x1000400, effects);
        if (result == 0)
            return 1;
        if (result != (int)0x887601c2)
            break;
        ((int (__stdcall*)(void*))(*(void***)surface)[27])(surface);
    } while (1);
    return 0;
}
