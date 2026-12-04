extern int tp_d2_QuadVertexBuffer;


typedef int (__stdcall* f)(void*);

extern int tp_d2_QuadVertexBuffer;
/* ADDRESS: GOLDDE 0x0046b470 */
int d2_ReleaseQuadVertexBuffer(void)
{
	return (*(f) ((int*) *(int*) tp_d2_QuadVertexBuffer)[2])(*(void**) &tp_d2_QuadVertexBuffer) == 0;
}
