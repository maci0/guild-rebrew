#ifdef REBREW_GOLD
void d3_UpdateObjectLighting(void*);

/* ADDRESS: GOLD 0x00413550 */
/* ADDRESS: GOLDDE 0x00413550 */
void d3_SetObjectColorRgb(char* obj, char r, char g, char b)
{
	char* mesh;
	char** faces;
	int i;
	int j;

	if (obj == 0) {
		return;
	}
	mesh = *(char**) (obj + 0x1cc);
	if (mesh == 0) {
		return;
	}
	if (r == 0 && g == 0 && b == 0) {
		obj[0x212] &= 0xfd;
		d3_UpdateObjectLighting(obj);
		obj[0x210] |= 4;
		return;
	}
	faces = *(char***) (mesh + 4);
	for (i = 0; i < *(int*) (mesh + 0xc); i++) {
		for (j = 0; j < 3; j++) {
			faces[j][0x46] = r;
			faces[j][0x45] = g;
			faces[j][0x44] = b;
		}
		faces = (char**) ((char*) faces + 0x28);
		mesh = *(char**) (obj + 0x1cc);
	}
	obj[0x212] |= 2;
	obj[0x210] |= 4;
}
#else
/* ADDRESS: GOLDTL 0x00414be0 */
/* ADDRESS: GOLDDETL 0x00413190 */
void d3_SetObjectColorRgb(char* p, unsigned char r, unsigned char g, unsigned char b)
{
	char* q;

	if (p != 0) {
		q = *(char**) (p + 0x1cc);
		if (q != 0) {
			*(unsigned int*) (q + 0x324) =
				/* NOLINTNEXTLINE(misc-redundant-expression): the redundant mask reproduces the native code */
				((((0xff) & 0xff) << 24) | (((r) & 0xff) << 16) | (((g) & 0xff) << 8) | ((b) & 0xff));
		}
	}
}
#endif
