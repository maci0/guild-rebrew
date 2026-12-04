
/* Guarded COM call: if g_007725ec is set, call [ecx+0x1c] with it. */
extern int d2_RenderToSurface; /* 0x007725ec */
typedef void (__stdcall *comfn_t)(int self);

/* ADDRESS: GOLDDE 0x00469260 */
void __cdecl d2_OnLostRenderToSurface(void)
{
    int self = d2_RenderToSurface;
    if (self != 0) {
        ((comfn_t) *(void**) (*(int*) self + 0x1c))(self);
    }
}
