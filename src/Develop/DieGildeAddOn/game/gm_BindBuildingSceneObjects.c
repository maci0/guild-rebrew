#include "Develop/DieGildeAddOn/game/building_record.h"
#pragma intrinsic(strcpy, strcmpi)

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern char str_f3_init_Gebaeude_des_Typs_s_allokiert[38];
int gm_AllocGebaeude(int geb_type, int owner);
char* strrchr(int a0, int a1);
int strcmpi(const char* a0, const char* a1);
char* strcpy(char* a0, const char* a1);
int sprintf(char* a0, const char* a1, ...);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4fb6c0: addresses read from its body (D18) */
#define ADDR_868354 0x8103f4
#define ADDR_868C30 0x810cd0
#define BUILDING_SCENE_NAME_TABLE 0x144b4b8
#else
#define ADDR_868354 0x868354
#define ADDR_868C30 0x868c30
#define BUILDING_SCENE_NAME_TABLE 0x14a6558
#endif
/* ADDRESS: GOLDTL 0x005109f0 */
/* ADDRESS: GOLDDETL 0x004fb6c0 */
void gm_BindBuildingSceneObjects(int sceneObject)
{
	char name[128];
	char buf[256];
	int id;
	int v;
	int i;
	char* p;
	int kind;

	if (d3_ResolveSceneObjectProtoId(sceneObject) == 0) {
		return;
	}
	kind = 0;
	if (*(int*) (sceneObject + 0x48) != -1) {
		kind = *(char*) (sceneObject + 0x4b);
		id = *(int*) (sceneObject + 0x48) & 0xffffff;
	}
	{
		if (kind == 2) {
			if (*(int*) (sceneObject + 0x218) != 0) {
				if (id == 0x47) {
					v = gm_AllocGebaeude(0x47, 0xffff);
					strcpy(name, strrchr(sceneObject, 0x5f) + 1);
					i = 1;
					p = (char*) ADDR_868354;
					do {
						if (*p == 0) {
							break;
						}
						if (strcmpi(name, p) == 0) {
							((BUILDING_RECORD*) v)->f_65.s32 = i;
							strcpy((char*) (v + 5), (gm_TownTable + i * 0x2f4));
							break;
						}
						p += 0x2f4;
						i++;
					} while ((int) p < ADDR_868C30);
				}
				else {
					v = gm_AllocGebaeude(id, 0xffff);
				}
				if (v != 0) {
					sprintf(
						buf,
						str_f3_init_Gebaeude_des_Typs_s_allokiert,
						*(int*) (BUILDING_SCENE_NAME_TABLE + id * 56)
					);
					((BUILDING_RECORD*) v)->scene_object.s32 = sceneObject;
					*(int*) (sceneObject + 0x204) = v;
				}
			}
		}
	}
	if (*(int*) (sceneObject + 0x218) == 0 && *(int*) (sceneObject + 0x1fc) != 0) {
		*(int*) (sceneObject + 0x204) = *(int*) (*(int*) (sceneObject + 0x1fc) + 0x204);
	}
}
