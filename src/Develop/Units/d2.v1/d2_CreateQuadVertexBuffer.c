#if defined(REBREW_GOLDDE)
#define QUAD_VB_DEV 0x65f100
#define QUAD_VB_OUT 0x71b934
#else
#define QUAD_VB_DEV 0x6b5de0
#define QUAD_VB_OUT 0x772614
#endif

typedef int (__stdcall* fcn_0047c450_f)(void*, int, int, int, int, int);

/* ADDRESS: GOLDDE 0x0046b440 */
int __cdecl d2_CreateQuadVertexBuffer(void)
{
	void* obj;

	obj = *(void**) QUAD_VB_DEV;
	return ((fcn_0047c450_f) ((int*) *(int*) obj)[0x5c / 4])(obj, 0x2a000, 0x228, 0x144, 0, QUAD_VB_OUT) >= 0;
}
