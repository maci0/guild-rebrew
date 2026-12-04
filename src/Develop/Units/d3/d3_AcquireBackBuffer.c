

typedef void (__stdcall* f)(void*, int, int, int);


extern int d2_ScreenSurface;
extern void * g_6b5de0;
/* ADDRESS: GOLDDE 0x004663a0 */
void __cdecl d3_AcquireBackBuffer(void)
{
	void* obj;

	obj = g_6b5de0;
	(*(f) ((int*) *(int*) obj)[0x40 / 4])(obj, 0, 0, d2_ScreenSurface + 0x24);
}
