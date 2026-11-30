

typedef void (__stdcall* f)(void*, int, int, int);

#if defined(REBREW_GOLDDE)
#define RENDER_DEVICE 0x65f100
#define BACK_BUFFER 0x71b82c
#else
#define RENDER_DEVICE 0x6b5de0
#define BACK_BUFFER 0x77250c
#endif

/* ADDRESS: GOLDDE 0x004663a0 */
void __cdecl d3_AcquireBackBuffer(void)
{
	void* obj;

	obj = *(void**) RENDER_DEVICE;
	(*(f) ((int*) *(int*) obj)[0x40 / 4])(obj, 0, 0, *(int*) BACK_BUFFER + 0x24);
}
