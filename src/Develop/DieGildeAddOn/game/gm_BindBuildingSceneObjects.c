#pragma intrinsic(strcpy, strcmpi)

int __cdecl d3_ResolveSceneObjectProtoId(int a0);
int __cdecl gm_AllocGebaeude(int a0, int a1);
char* __cdecl fcn_0064d1a0(int a0, int a1);
int __cdecl fcn_0065f220(const char* a0, const char* a1);
char* __cdecl strcpy(char* a0, const char* a1);
int __cdecl strcmpi(const char* a0, const char* a1);
int __cdecl sprintf(char* a0, const char* a1, ...);

/* ADDRESS: GOLDTL 0x005109f0 */
/* ADDRESS: GOLDDE 0x004fb6c0 */
void __cdecl gm_BindBuildingSceneObjects(int sceneObject)
{
	char name[128];
	char buf[256];
	int id;
	int v;
	int i;
	char* p;

	if (d3_ResolveSceneObjectProtoId(sceneObject) == 0) {
		return;
	}
	if (*(int*) (sceneObject + 0x48) != -1) {
		id = *(int*) (sceneObject + 0x48) & 0xffffff;
		switch (*(char*) (sceneObject + 0x4b)) {
		case 2:
			if (*(int*) (sceneObject + 0x218) != 0) {
				if (id == 0x47) {
					v = gm_AllocGebaeude(0x47, 0xffff);
					strcpy(name, (char*) fcn_0064d1a0(sceneObject, 0x5f) + 1);
					i = 1;
					p = (char*) 0x868354;
					do {
						if (*p == 0) break;
						if (strcmpi(name, p) == 0) {
							*(int*) (v + 0x65) = i;
							strcpy((char*) (v + 5), (char*) (0x868060 + i * 0x2f4));
							break;
						}
						p += 0x2f4;
						i++;
					} while ((int) p < 0x868c30);
				} else {
					v = gm_AllocGebaeude(id, 0xffff);
				}
				if (v != 0) {
					sprintf(buf, (char*) 0x6a1bdc, *(int*) (0x14a6558 + id * 56));
					*(int*) (v + 0x61) = sceneObject;
					*(int*) (sceneObject + 0x204) = v;
				}
			}
			break;
		}
	}
	if (*(int*) (sceneObject + 0x218) == 0 && *(int*) (sceneObject + 0x1fc) != 0) {
		*(int*) (sceneObject + 0x204) = *(int*) (*(int*) (sceneObject + 0x1fc) + 0x204);
	}
}
