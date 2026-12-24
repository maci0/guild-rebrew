#include "Develop/DieGildeAddOn/game/building_record.h"
#pragma intrinsic(strcpy, strcmpi)

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_ids.h"
int gm_AllocGebaeude(int geb_type, int owner);
char* strrchr(int a0, int a1);
int strcmpi(const char* a0, const char* a1);
char* strcpy(char* a0, const char* a1);
int sprintf(char* a0, const char* a1, ...);

#if defined(REBREW_GOLD)
#define ADDR_868354 ((int) gm_TownTable + 0x2f4)
#define ADDR_868C30 ((int) &gm_TownTable + 0xbd0)
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4fb6c0: addresses read from its body (D18) */
#define ADDR_868354 ((int) gm_TownTable + 0x2f4)
#define ADDR_868C30 ((int) &gm_TownTable + 0xbd0)
#else
#define ADDR_868354 ((int) &gm_TownTable + 0x2f4)
#define ADDR_868C30 ((int) &gm_TownTable + 0xbd0)
#endif
/* ADDRESS: GOLD 0x0050d550 */
/* ADDRESS: GOLDTL 0x005109f0 */
/* ADDRESS: GOLDDETL 0x004fb6c0 */
/* ADDRESS: GOLDDE 0x0050d550 */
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
						"f3_init:Geb\xe4ude des Typs %s allokiert",
						*(int*) (((char*) &txt_TextEntries[TXT_BUILDING_NAMES]) + id * 56)
					);
					((BUILDING_RECORD*) v)->scene_object.s32 = sceneObject;
					*(int*) ((D3_OBJECT*) sceneObject)->unbekannt_nach_kinder = v;
				}
			}
		}
	}
	if (*(int*) (sceneObject + 0x218) == 0 && ((D3_OBJECT*) sceneObject)->eltern != 0) {
		*(int*) ((D3_OBJECT*) sceneObject)->unbekannt_nach_kinder =
			*(int*) ((D3_OBJECT*) ((D3_OBJECT*) sceneObject)->eltern)->unbekannt_nach_kinder;
	}
}
