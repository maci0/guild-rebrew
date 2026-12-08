extern char d3_Direct3DDevice8[];
extern void* d2_BackdropSurface;


typedef void (__stdcall* D2_CLEAR_SCREEN_FN)(void*, int, int, int, int, float, int);

void d2_ClearBackdropResource(void);

/* ADDRESS: GOLDDE 0x0045eb70 */
void d2_ClearScreen(void)
{
	void* obj;

	obj = *(void**) &d3_Direct3DDevice8;
	((D2_CLEAR_SCREEN_FN) ((int*) *(int*) obj)[0x90 / 4])(obj, 0, 0, 1, 0, 1.0f, 0);
	if (d2_BackdropSurface != 0) {
		d2_ClearBackdropResource();
	}
}
