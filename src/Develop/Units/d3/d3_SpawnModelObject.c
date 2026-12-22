char* d3_SpawnObject(int type, char* name);
void d3_AttachSceneNode(char* parent, char* child);
int d3_FindCachedModel(char* name);
void d3_LoadModel(char* name, char* path);
void d3_AttachCachedModelParts(char* object, int texture_set_destination, char* asset_name);
void d3_LoadTextureSurface(char* tex, int flags);
void d3_SetNodePosition(char* obj, float* pos);
void d3_SetObjectRotation(char* obj, float* rot);
void d3_RegisterSceneObject(char* obj);
void d3_DisposeObject(char* obj);

/* ADDRESS: GOLD 0x00446e10 */
/* ADDRESS: GOLDDE 0x00446e10 */
char* d3_CreateSceneModelObject(char* parent, float* pos, float* rot, char* name)
{
	char* obj;
	char* model;
	char* mesh;
	char** texList;
	unsigned int i;
	unsigned int j;
	unsigned int count;

	obj = d3_SpawnObject(4, name);
	if (obj == 0) {
		return 0;
	}
	if (parent != 0) {
		d3_AttachSceneNode(parent, obj);
	}
	if (d3_FindCachedModel(name) == 0) {
		d3_LoadModel(name, name);
	}
	d3_AttachCachedModelParts(obj, 0, name);
	model = *(char**) (obj + 0x1ec);
	if (model == 0 || *(int*) (model + 0x104) == 0) {
		d3_DisposeObject(obj);
		return 0;
	}
	for (i = 0; i < *(unsigned char*) (model + 0x96c); i++) {
		mesh = *(char**) (model + 0x104 + i * 0x198);
		if (mesh != 0) {
			count = *(unsigned int*) (mesh + 0x1e0);
			texList = *(char***) (model + 0x108 + i * 0x198);
			for (j = 0; j < count; j++) {
				if (*texList != 0) {
					d3_LoadTextureSurface(*texList, 0);
				}
				texList++;
			}
		}
		model = *(char**) (obj + 0x1ec);
	}
	d3_SetNodePosition(obj, pos);
	d3_SetObjectRotation(obj, rot);
	if (parent == 0) {
		d3_RegisterSceneObject(obj);
	}
	return obj;
}
