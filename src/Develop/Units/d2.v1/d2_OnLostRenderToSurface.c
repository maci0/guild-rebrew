/* Guarded COM call: if d2_RenderToSurface is set, call [ecx+0x1c] with it. */
extern void* d2_RenderToSurface; /* 0x007725ec */
typedef void(__stdcall* comfn_t)(int self);

/* ADDRESS: GOLDDETL 0x00469260 */
void d2_OnLostRenderToSurface(void)
{
	int self = (int) d2_RenderToSurface;
	if (self != 0) {
		((comfn_t) * (void**) (*(int*) self + 0x1c))(self);
	}
}
