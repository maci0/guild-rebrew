#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
extern char ai_ResourceRequests[];
extern char g_100b100[];
extern char str_cm_RequestSellObjekt_i_i_i_i_i_i[];
/* 0x21c-stride entity-table sweep from 0x7f4ca0 to 0x85a0a0: matches the
   record whose owner pointer equals the driver's, resolves its type row
   through 0x100e764/0x100e724 and reports the 0x39 event. */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
int __cdecl gm_QueryEntities(int, int, int, int);
WEAPON_SPEC* __cdecl gm_LookupWeaponSpec(int);
int __cdecl gm_CheckBuildingCategoryForItem(void*, int);
void __cdecl cm_SendSellObjekt(int, int, int, int, char, int);
int __cdecl sprintf(char*, char*, ...);

extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_100e724;
extern int g_100e764;
extern char* lpObjektePROT;
/* ADDRESS: GOLDTL 0x00489010 */
/* ADDRESS: GOLDDE 0x00477ee0 */
void __cdecl ai_ArmMeisterWorkers(char* meister, char* building)
{
	char buf[0x400];
	int m;
	ENTITY_SLOT* p;
	OBJECT_INSTANCE* n;
	char* a;
	char* b;
	char* found;
	int i;
	int k;
	int done;

	for (m = 0; m < 0x300; m++) {
		p = (ENTITY_SLOT*) (gm_EntitySlotTable + m * 0x21c);
		if (p->entity_index.u16 == 0xffff
		    || p->home_building.p != ((ENTITY_SLOT*) meister)->home_building.p
		    || p->active.c == 0
		    || p->f_184.p == 0
		    || *(int*) (p->f_184.p + 0x2c) != *(int*) (p->home_building.p + 1)) {
			continue;
		}
		found = 0;
		n = (OBJECT_INSTANCE*) gm_QueryEntities(p->linked_list_head, 1, 4, 0xc);
		if (n == 0) {
			return;
		}
		done = 0;
		for (a = (char*) &g_100b100, b = (char*) &g_100e764; !done; b += 4, a += 0x40) {
			if (*(int*) (b - 4) == 0 || *(int*) b == 0) {
				break;
			}
			k = n->type.u16;
			*(int*) (b - 4) = k;
			if (k != 0) {
				for (i = 0; !done && i < ai_ResourceCount; i++) {
					if (*(int*) ((int) &ai_ResourceRequests + i * 0x40) == *(int*) b) {
						found = a;
						done = 1;
					}
				}
			}
		}
		if (!done) {
			for (a = (char*) &g_100b100, b = (char*) &g_100e724; !done; b += 4, a += 0x40) {
				if (*(int*) (b - 4) == 0 || *(int*) b == 0) {
					break;
				}
				k = n->type.u16;
				*(int*) (b - 4) = k;
				if (k != 0) {
					for (i = 0; !done && i < ai_ResourceCount; i++) {
						if (*(int*) ((int) &ai_ResourceRequests + i * 0x40) == *(int*) b) {
							found = a;
							done = 1;
						}
					}
				}
			}
		}
		if (found != 0 && *(int*) (found + 0x28) != 0
		    && gm_LookupWeaponSpec(*(int*) found) != 0
		    && gm_CheckBuildingCategoryForItem(meister, *(int*) found) != 0) {
			sprintf(buf, "Meister %s bewaffnet %s mit %s", meister + 0x30, ((char *) p) + 0x30,
			        (char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[*(int*) found] + 1);
			sprintf(buf, (char*) &str_cm_RequestSellObjekt_i_i_i_i_i_i, p->entity_id.s32,
			        *(int*) (building + 2), *(int*) found, 1, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(p->entity_id.s32, *(int*) (building + 2), *(int*) found, 1,
			             gm_ActiveTownIndex, 0);
			*(int*) (found + 0x28) = *(int*) (found + 0x28) - 1;
		}
	}
}
