

#if defined(REBREW_GOLD)
char* d3_SpawnModelObject(char* a0, float* a1, float* a2, char* a3);
char d3_UpdateObjectLighting(char* o);

/* ADDRESS: GOLD 0x0040d8d0 */
char* CreateObject(int* x, int* y, int* z, char** model)
{
	int pos[4];
	int rot[3];
	char* p;

	rot[0] = 0;
	pos[0] = *x;
	pos[1] = *y;
	pos[2] = *z;
	rot[1] = 0;
	rot[2] = 0;
	p = d3_SpawnModelObject(0, (float*) pos, (float*) rot, *model);
	if (p) {
		d3_UpdateObjectLighting(p);
	}
	return p;
}
#else
void d3_CreateSceneModelObject(int, int*, float*, int);

/* ADDRESS: GOLDDE 0x0040d600 */
void CreateObject(int* x, int* y, int* z, int* nameRef)
{
	float a[3];
	int b[4];

	a[0] = 0.0f;
	a[1] = 0.0f;
	b[0] = *x;
	b[1] = *y;
	a[2] = 0.0f;
	b[2] = *z;
	d3_CreateSceneModelObject(0, b, a, *nameRef);
}
#endif
