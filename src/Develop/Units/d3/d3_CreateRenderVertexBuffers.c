#if defined(REBREW_GOLDDE)
#define RENDER_DEVICE_ADDR 0x65f100
#define PRIMARY_BUFFER_ADDR 0x65efd4
#define SECONDARY_BUFFER_ADDR 0x65efd8
#else
#define RENDER_DEVICE_ADDR 0x6b5de0
#define PRIMARY_BUFFER_ADDR 0x6b5cb4
#define SECONDARY_BUFFER_ADDR 0x6b5cb8
#endif


typedef struct {
	int (*pad[0x17]);
	int (__stdcall* setup)(void*, int, int, int, int, int);
} fcn_00418680_vtbl;
// SIZE 0x60

/* ADDRESS: GOLDDE 0x00416480 */
void __cdecl d3_CreateRenderVertexBuffers(void)
{
	void* obj;
	fcn_00418680_vtbl* vt;

	obj = *(void**) RENDER_DEVICE_ADDR;
	vt = (fcn_00418680_vtbl*) *(int**) obj;
	vt->setup(obj, 0xa00, 0x208, 0x44, 0, PRIMARY_BUFFER_ADDR);
	obj = *(void**) RENDER_DEVICE_ADDR;
	vt = (fcn_00418680_vtbl*) *(int**) obj;
	vt->setup(obj, 0x1500, 0x208, 0x144, 0, SECONDARY_BUFFER_ADDR);
}
