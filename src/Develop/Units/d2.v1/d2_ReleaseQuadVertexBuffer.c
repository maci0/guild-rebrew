#if defined(REBREW_GOLDDE)
#define QUAD_VERTEX_BUFFER_PTR 0x71b934
#else
#define QUAD_VERTEX_BUFFER_PTR 0x772614
#endif


typedef int (__stdcall* f)(void*);

/* ADDRESS: GOLDDE 0x0046b470 */
int __cdecl d2_ReleaseQuadVertexBuffer(void)
{
	return (*(f) ((int*) *(int*) *(int*) QUAD_VERTEX_BUFFER_PTR)[2])(*(void**) QUAD_VERTEX_BUFFER_PTR) == 0;
}
