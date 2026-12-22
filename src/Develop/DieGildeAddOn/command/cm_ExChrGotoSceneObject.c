#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <stdio.h>
#include <string.h>
char* ch_FindCharacterByName(char*);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int, ...);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
int init_EnsureObjektSceneContext(char*);
int init_AllocateGebaeudeSceneSlot(char*);
int gm_CheckEntityType(char*);
int gm_LookupEntityRecordById(int);
void d3_UpdateEntityTextureVariant(char*);
char* ch_CreateAction(char*, int, ...);
void d3_SelectSceneContext(int, int);
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void d3_TransformPoint(char*, char*, char*);

/* ADDRESS: GOLD 0x004c99b0 */
/* ADDRESS: GOLDTL 0x004ca560 */
/* ADDRESS: GOLDDETL 0x004b7d40 */
/* ADDRESS: GOLDDE 0x004c99b0 */
int cm_ExChrGotoSceneObject(char* x, char* out)
{
	char buf[0x80];
	char* o;
	int id;
	BUILDING_RECORD* s;
	OBJECT_INSTANCE* d;
	char* r;
	char* t;
	char* m;
	int k;
	int dk;
	int saved;

	s = 0;
	d = 0;
	id = -1;
	sprintf(buf, str_sp_fmt_i, *(int*) (x + 0x10));
	o = ch_FindCharacterByName(buf);
	if (o == 0) {
		return 1;
	}
	if (*(int*) (x + 0x14) != -1) {
		s = gm_StartFilteredEntitySearch(1, 1, *(int*) (x + 0x14));
		if (s == 0) {
			return 2;
		}
	}
	if (*(int*) (x + 0x18) != -1) {
		d = gm_QueryEntities(s->object_list_head.s32, 1, 1, *(int*) (x + 0x18));
		if (d == 0) {
			return 3;
		}
	}
	if (d != 0 && d->type.s16 != 0xfd) {
		k = init_EnsureObjektSceneContext((char*) d);
	}
	else if (s != 0 && gm_CheckEntityType((char*) s) != 0) {
		k = init_AllocateGebaeudeSceneSlot((char*) s);
		d = gm_QueryEntities(s->object_list_head.s32, 1, 0, 0xfd);
	}
	else {
		k = 0;
	}
	if (k >= 0) {
		dk = -1;
		if (d != 0) {
			dk = d->entity_id.s32;
		}
		if (s != 0) {
			id = s->entity_id.s32;
		}
		if (k != 0) {
			t = (char*) gm_LookupEntityRecordById(*(int*) (x + 0x10));
			if (t != 0) {
				d3_UpdateEntityTextureVariant(t);
			}
		}
		ch_CreateAction(o, 0x38, 0);
		if (k != 0) {
			r = ch_CreateAction(o, 0x33, k, id, dk);
			if (r != 0) {
				strcpy(r + 0xf0, x + 0x1c);
			}
		}
		else if (s->scene_object.s32 != 0) {
			r = ch_CreateAction(o, 0x33, 0, -1, -1);
			if (r != 0) {
				saved = d3_CurrentContextIndex;
				d3_SelectSceneContext(0, 1);
				m = d3_FindSceneObject(s->scene_object.s32, 0x100, 0, x + 0x1c);
				if (m != 0) {
					d3_TransformPoint(m, m + 0x4c, r + 0x180);
					r[0x17c] = 1;
				}
				else {
					strcpy(r + 0xf0, x + 0x1c);
				}
				d3_SelectSceneContext(saved, 1);
			}
		}
		ch_CreateAction(o, 0x38, 1);
	}
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
