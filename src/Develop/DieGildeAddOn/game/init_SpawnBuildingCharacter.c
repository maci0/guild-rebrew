#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_dummy_EINGANG[];
extern char str_bewegung_gehen[];

char* gm_LookupEntityRecordById(int id);
char* gm_StartFilteredEntitySearch(int mode, int kind, int type);
char* gm_QueryEntities(int obj, int mode, ...);
int gm_CheckEntityType(char* e);
int init_AllocateGebaeudeSceneSlot(char* e);
int init_EnsureObjektSceneContext(char* q);
void d3_SelectSceneContext(int a, int b);
void ch_SpawnEntityCharacter(char* o, int h, int x, int y, int view, char* name);
void ch_PreloadCharacterMotions(char* v, int n, ...);
void ch_SetVisible(char* v, int a);

/* ADDRESS: GOLDDETL 0x004e9ef0 */
/* ADDRESS: GOLDDE 0x004fbd10 */
char* init_SpawnBuildingCharacter(int id, int type, int sub, int x, int y)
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
	if (o == 0 || o->character_instance.p != 0) {
		return 0;
	}
	b = gm_StartFilteredEntitySearch(1, 1, type);
	if (b == 0) {
		return 0;
	}
	if (sub != -1) {
		q = gm_QueryEntities(((BUILDING_RECORD*) b)->object_list_head.s32, 1, 1, sub);
		if (q == 0) {
			return 0;
		}
	}
	if (gm_CheckEntityType(b)) {
		h = init_AllocateGebaeudeSceneSlot(b);
	}
	else if (q != 0) {
		h = init_EnsureObjektSceneContext(q);
	}
	else {
		h = 0;
	}
	if (h < 0) {
		return 0;
	}
	d3_SelectSceneContext(h, 1);
	if (q != 0) {
		m = ch_SelectRandomDummy();
		if (m != 0) {
			ch_SpawnEntityCharacter((char*) o, h, x, y, 0, m);
		}
		else {
			ch_SpawnEntityCharacter((char*) o, h, x, y, 0, str_dummy_EINGANG);
		}
	}
	else {
		ch_SpawnEntityCharacter((char*) o, h, 0, 0, ((BUILDING_RECORD*) b)->scene_object.s32, str_dummy_TUER);
	}
	if (o->character_instance.p != 0) {
		ch_PreloadCharacterMotions(o->character_instance.p, 1, str_bewegung_gehen);
	}
	d3_SelectSceneContext(old, 1);
	if (o->character_instance.p == 0) {
		return 0;
	}
	*(int*) (o->character_instance.p + 0x2c) = type;
	*(int*) (o->character_instance.p + 0x30) = sub;
	if ((d2_VisitedBuilding != 0 && d2_VisitedBuilding != b) ||
		((*(char**) &d2_InteriorBuilding) != 0 && (*(char**) &d2_InteriorBuilding) != b)) {
		ch_SetVisible(o->character_instance.p, 0);
	}
	return o->character_instance.p;
}
