void* __cdecl d3_FindTextureByName(char* name);
void __cdecl d2_BlitSurfaceToSurface(int x, int y, int w, int h, void* dst, int sx, int sy, void* src);

/* ADDRESS: GOLD 0x00474d00 */
void __cdecl d2_RestoreFormPageTextures(int slot)
{
	int i;
	char* form;
	char* name;
	char* tex;
	int size;

	form = (char*) 0x00fb1020 + slot * 0x2ac;
	for (i = 0; i < 2; i++) {
		if (i == 0) {
			name = form + 0x1ac;
		} else if (i == 1) {
			name = form + 0x1ec;
		} else {
			continue;
		}
		if (*name != 0) {
			tex = (char*) d3_FindTextureByName(name);
			if (tex != 0) {
				size = *(int*) (tex + 0x74);
				if (i == 0) {
					d2_BlitSurfaceToSurface(0, 0, size, size, *(void**) (form + 0x1a8), 0, 0, *(void**) (tex + 0x60));
				} else {
					d2_BlitSurfaceToSurface(0, size, size, size, *(void**) (form + 0x1a8), 0, 0, *(void**) (tex + 0x60));
				}
			}
		}
	}
	form[0x1ac] = 0;
	form[0x1ec] = 0;
}
