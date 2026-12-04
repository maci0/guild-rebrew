
typedef int (__stdcall* fcn_0047c450_f)(void*, int, int, int, int, int);

extern void * g_6b5de0;
extern int tp_d2_QuadVertexBuffer;
/* ADDRESS: GOLDDE 0x0046b440 */
int __cdecl d2_CreateQuadVertexBuffer(void)
{
	void* obj;

	obj = g_6b5de0;
	return ((fcn_0047c450_f) ((int*) *(int*) obj)[0x5c / 4])(obj, 0x2a000, 0x228, 0x144, 0, (int) &tp_d2_QuadVertexBuffer) >= 0;
}
