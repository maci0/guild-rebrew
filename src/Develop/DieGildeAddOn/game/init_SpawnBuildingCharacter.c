


#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern char g_675908[];
extern char str_dummy_TUER[];
extern char g_6753fc[];

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int mode, int kind, int type);
char* __cdecl gm_QueryEntities(int obj, int mode, ...);
int __cdecl gm_CheckEntityType(char* e);
int __cdecl init_AllocateGebaeudeSceneSlot(char* e);
int __cdecl init_EnsureObjektSceneContext(char* q);
void __cdecl d3_SelectSceneContext(int a, int b);
char* __cdecl ch_SelectRandomDummy(void);
void __cdecl ch_SpawnEntityCharacter(char* o, int h, int x, int y, int view, char* name);
void __cdecl ch_PreloadCharacterMotions(char* v, int n, ...);
void __cdecl ch_SetVisible(char* v, int a);

/* ADDRESS: GOLDDE 0x004e9ef0 */
char* __cdecl init_SpawnBuildingCharacter(int id, int type, int sub, int x, int y)
{
	int old;
	ENTITY_SLOT* o;
	char* b;
	char* q;
	char* m;
	int h;

	q = 0;
	old = d3_CurrentContextIndex;
	o = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
	if (o == 0 || o->f_184.p != 0) {
		return 0;
	}
	b = gm_StartFilteredEntitySearch(1, 1, type);
	if (b == 0) {
		return 0;
	}
	if (sub != -1) {
		q = gm_QueryEntities(((BUILDING_RECORD*) b)->f_5d.s32, 1, 1, sub);
		if (q == 0) {
			return 0;
		}
	}
	if (gm_CheckEntityType(b)) {
		h = init_AllocateGebaeudeSceneSlot(b);
	} else if (q != 0) {
		h = init_EnsureObjektSceneContext(q);
	} else {
		h = 0;
	}
	if (h < 0) {
		return 0;
	}
	d3_SelectSceneContext(h, 1);
	if (q != 0) {
		m = ch_SelectRandomDummy();
		if (m != 0) {
			ch_SpawnEntityCharacter((char *) o, h, x, y, 0, m);
		} else {
			ch_SpawnEntityCharacter((char *) o, h, x, y, 0, g_675908);
		}
	} else {
		ch_SpawnEntityCharacter((char *) o, h, 0, 0, ((BUILDING_RECORD*) b)->f_61.s32, str_dummy_TUER);
	}
	if (o->f_184.p != 0) {
		ch_PreloadCharacterMotions(o->f_184.p, 1, g_6753fc);
	}
	d3_SelectSceneContext(old, 1);
	if (o->f_184.p == 0) {
		return 0;
	}
	*(int*) (o->f_184.p + 0x2c) = type;
	*(int*) (o->f_184.p + 0x30) = sub;
	if ((d2_VisitedBuilding != 0 && d2_VisitedBuilding != b) || ((*(char**)&d2_InteriorBuilding) != 0 && (*(char**)&d2_InteriorBuilding) != b)) {
		ch_SetVisible(o->f_184.p, 0);
	}
	return o->f_184.p;
}
