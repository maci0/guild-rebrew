#include "Develop/Units/d3/d3_object.h"
extern int crt_MbCurMax;
extern int crt_CtypeTablePtr;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"

#include <stdio.h>
#include <string.h>

void d3_VisitSceneObjects(int scene, int node, int flags, int callback, void* context);
#ifdef REBREW_GOLD
#include "d3_gold_scene_visit.h"
#endif
void d3_SetSubtreeVisible(int, int);
void d3_SelectSceneContext(int, int);
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void d3_RemoveSubTreeFromCellTree(int, int);
int gm_SearchTable67(int);
int atoi(char*);
int _isctype(int, int);

typedef struct ObjList {
	int handle;
	void* items[64];
	int count;
} ObjList;

#if defined(REBREW_GOLD)
#define BUILD_MESH_FLAG_OFFSET 0x213
#define BUILD_MESH_FLAG_MASK 4
#define BUILD_MESH_CLEAR_MASK 0xfb
#else
#define BUILD_MESH_FLAG_OFFSET 0x217
#define BUILD_MESH_FLAG_MASK 1
#define BUILD_MESH_CLEAR_MASK 0xfe
#endif

/* Collects the scene objects matching the "he_<id>" name, forces them into
 * state 5 and clears their pending flag, or selects the object whose
 * underscore-separated numeric range contains the requested value. */
/* ADDRESS: GOLDTL 0x00573e10 */
/* ADDRESS: GOLDDETL 0x00559d90 */
/* ADDRESS: GOLDDE 0x0056b780 */
void d3_UpdateBuildStageMeshes(int action)
{
	ObjList list;
	char name[256];
	char buf[128];
	int range[8];
	unsigned char digits[16];
	unsigned char leader;
	int saved;
	int obj;
	int cur;
	int idx;
	int num;
	int slot;
	int flag;
	char* p;

	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	sprintf(name, "he_%i", *(int*) (action + 4));
	obj = (int) d3_FindSceneObject(0, 0x1c0, 0, name);
	cur = *(int*) (action + 0xc8);
	if (cur == -1 && obj != 0) {
		list.count = 0;
		list.handle = obj;
		d3_VisitSceneObjects(d3_ActiveScene, obj, 0x2c0, (int) d3_CollectObjectCallback, &list);
		idx = 0;
		while (idx < list.count) {
			slot = (int) list.items[idx];
			if (((D3_OBJECT*) slot)->scene_kind == 5 &&
				!(*(unsigned char*) (slot + BUILD_MESH_FLAG_OFFSET) & BUILD_MESH_FLAG_MASK)) {
				goto next_mark;
			}
			((D3_OBJECT*) slot)->scene_kind = 5;
			slot = (int) list.items[idx];
			if ((*(unsigned char*) (slot + BUILD_MESH_FLAG_OFFSET) & BUILD_MESH_FLAG_MASK) && d3_SceneCellTree != 0) {
				d3_RemoveSubTreeFromCellTree(slot, d3_SceneCellTree);
			}
			slot = (int) list.items[idx];
			*(unsigned char*) (slot + BUILD_MESH_FLAG_OFFSET) &= BUILD_MESH_CLEAR_MASK;
		next_mark:
			idx++;
		}
		d3_SetSubtreeVisible(obj, 0);
		goto done;
	}
	if (cur >= *(int*) (action + 0xc4) || obj == 0) {
		if (cur > *(int*) (action + 0xc4)) {
			goto release;
		}
		goto done;
	}
	list.count = 0;
	list.handle = obj;
	d3_VisitSceneObjects(d3_ActiveScene, obj, 0x2c0, (int) d3_CollectObjectCallback, &list);
	idx = 0;
	while (idx < list.count) {
		int item;

		item = (int) list.items[idx];
		if (((D3_OBJECT*) item)->scene_kind != 5 ||
			(*(unsigned char*) (item + BUILD_MESH_FLAG_OFFSET) & BUILD_MESH_FLAG_MASK)) {
			if ((*(unsigned char*) (item + BUILD_MESH_FLAG_OFFSET) & BUILD_MESH_FLAG_MASK) && d3_SceneCellTree != 0) {
				d3_RemoveSubTreeFromCellTree(item, d3_SceneCellTree);
			}
			item = (int) list.items[idx];
			((D3_OBJECT*) item)->scene_kind = 5;
			item = (int) list.items[idx];
			*(unsigned char*) (item + BUILD_MESH_FLAG_OFFSET) &= BUILD_MESH_CLEAR_MASK;
		}
		item = (int) list.items[idx];
		num = 0;
		((D3_OBJECT*) item)->pick_mask = 0;
		item = (int) list.items[idx];
		{
			char* src;
			char* dst;

			src = (char*) item;
			dst = buf;
			while ((*dst++ = *src++) != 0)
				;
		}
		p = strrchr(buf, '_');
		if (p != 0) {

			do {
				if (num >= 2) {
					break;
				}
				strncpy((char*) digits, p + 1, 2);
				digits[2] = 0;
				leader = 0;
				if (crt_MbCurMax > 1) {
					flag = _isctype((signed char) digits[0], 4);
				}
				else {
					flag = *((unsigned char*) crt_CtypeTablePtr + (signed char) digits[0] * 2) & 4;
				}
				if (flag) {
					range[num++] = atoi((char*) digits);
				}
				*p = 0;
				p = strrchr(buf, '_');
			} while (p != 0);
			if (num == 1) {
				if (*(int*) (action + 0xc8) >= range[0]) {
					d3_SetSubtreeVisible((int) list.items[idx], 1);
				}
				else {
					d3_SetSubtreeVisible((int) list.items[idx], 0);
				}
			}
			else if (num == 2) {
				if (*(int*) (action + 0xc8) <= range[0] && *(int*) (action + 0xc8) >= range[1]) {
					d3_SetSubtreeVisible((int) list.items[idx], 1);
				}
				else {
					d3_SetSubtreeVisible((int) list.items[idx], 0);
				}
			}
		}
		idx++;
	}
	goto done;
release:
	slot = gm_SearchTable67(*(int*) (action + 0xb8));
	if (slot != 0 && *(int*) (slot + 0x61) != 0) {
		d3_SetSubtreeVisible(*(int*) (slot + 0x61), 1);
	}
	if (obj != 0) {
		if (d3_SceneCellTree != 0) {
			d3_RemoveSubTreeFromCellTree(obj, d3_SceneCellTree);
		}
		d3_DestroyObject((D3_OBJECT*) obj);
	}
done:
	d3_SelectSceneContext(saved, 1);
}
