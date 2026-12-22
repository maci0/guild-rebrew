#if defined(REBREW_GOLD)
char* d3_CreateSceneModelObject(char* parent, float* pos, float* rot, char* name);
char d3_UpdateObjectLighting(char* o);

/* ADDRESS: GOLD 0x0040d8d0 */
/* ADDRESS: GOLDDE 0x0040d8d0 */
char* CreateObject(int* x, int* y, int* z, char** model)
{
	int pos[4];
	int rot[3];
	char* createdObject;

	rot[0] = 0;
	pos[0] = *x;
	pos[1] = *y;
	pos[2] = *z;
	rot[1] = 0;
	rot[2] = 0;
	createdObject = d3_CreateSceneModelObject(0, (float*) pos, (float*) rot, *model);
	if (createdObject) {
		d3_UpdateObjectLighting(createdObject);
	}
	return createdObject;
}
#else
void d3_CreateSceneModelObject(int, int*, float*, int);

/* ADDRESS: GOLDDETL 0x0040d600 */
void CreateObject(int* x, int* y, int* z, int* nameRef)
{
	float rotation[3];
	int position[4];

	rotation[0] = 0.0f;
	rotation[1] = 0.0f;
	position[0] = *x;
	position[1] = *y;
	rotation[2] = 0.0f;
	position[2] = *z;
	d3_CreateSceneModelObject(0, position, rotation, *nameRef);
}
#endif
