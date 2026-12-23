#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <stdio.h>
#include <string.h>
#pragma pack(push, 1)
/* SIZE 0xb, block copied to a record at +0xf0 */
typedef struct {
	int a;
	int b;
	short c;
	char d;
} TLBLK11;
#pragma pack(pop)

/* 18-byte block copied to record at +0xf0. */
typedef struct {
	int a;
	int b;
	int c;
	int d;
	short e;
} TLBLK18;

char* ch_FindCharacterByName(char*);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, ...);
int gm_CheckEntityType(char*);
int d3_GetContextIndex(int);
void d3_SelectSceneContext(int, int);
char* gm_QueryEntities(int, int, ...);
int init_EnsureObjektSceneContext(char*);
int init_AllocateGebaeudeSceneSlot(char*);
char* ch_UseGate(char*, char*, char*, int, int, int);
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
char* d3_FindSceneObjectByPtrOrName(char*, int, int, char*);
void d3_TransformPoint(char*, char*, float*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
char* ch_CreateAction(char*, int, ...);
char* strupr(char*);
void ReportMessage(char*);

extern char str_sitzend_aufstehen[];
extern char str_dummy_EINGANG[];
extern char str_dummy_gate_ob_AUSSEN_RAUM[];
extern char str_dummy_gate_ob_fmt_s[];
extern char str_dummy_TRANSPORTER_ENTRY[];
extern char str_cm_ExChrGotoBuilding_Could_not_find_universe[];
extern char str_cm_ExChrGotoBuilding_invalid_room_id_raum_NULL[];
extern char str_cm_ExChrGotoBuilding_invalid_room_id_cm_ID_NONE[];
extern char str_cm_ExChrGotoBuilding_start_D3Object_is_NULL[];
extern TLBLK11 str_dummy_TUER;
extern TLBLK18 str_dummy_TRANSPORTER;
#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
/* tp_ch_PathGrid is a byte array of 0x3dc-byte (GOLD 0x3e0) scene-context slots; slot k is at byte offset k*stride*4, not a char* array. */
extern char tp_ch_PathGrid[];

#if defined(REBREW_GOLD)
#define PATHGRID_STRIDE 248
#else
#define PATHGRID_STRIDE 247
#endif

/* ADDRESS: GOLDTL 0x004ca970 */
/* ADDRESS: GOLDDETL 0x004b8150 */
/* ADDRESS: GOLDDE 0x004c9dc0 */
int cm_ExChrGotoBuilding(char* e, char* out)
{
	BUILDING_RECORD* C;
	int row;
	int col;
	float height;
	BUILDING_RECORD* B;
	float pos[4];
	int saved;
	BUILDING_RECORD* A;
	char buf[0x80];
	char buf2[0x80];
	char* o;
	char* u;
	OBJECT_INSTANCE* q;
	char* r;
	char* m;
	char* name;
	int k;

	C = 0;
	u = 0;
	/* The original's code shows that the compiler removed a loop somewhere in this function; what it did is unknown. */
	for (k = 0; k < 1; k++) {
	}
	sprintf(buf2, str_sp_fmt_i, *(int*) (e + 0x10));
	o = ch_FindCharacterByName(buf2);
	if (o == 0) {
		return 1;
	}
	A = gm_StartFilteredEntitySearch(1, 0, 0x44);
	if (*(int*) (e + 0x14) != -1) {
		B = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0x14));
		if (B == 0) {
			return 1;
		}
	}
	else {
		B = A;
	}
	if (((CH_CHARACTER_RECORD*) o)->f_2c != -1) {
		C = gm_StartFilteredEntitySearch(1, 1, ((CH_CHARACTER_RECORD*) o)->f_2c);
	}

	saved = d3_CurrentContextIndex;
	if (C != 0 && gm_CheckEntityType((char*) C) != 0) {
		k = d3_GetContextIndex(((CH_CHARACTER_RECORD*) o)->f_88);
		d3_SelectSceneContext(k, 1);
		if (k < 0) {
			goto end;
		}
		if (((CH_CHARACTER_RECORD*) o)->f_30 != -1) {
			q = (OBJECT_INSTANCE*) gm_QueryEntities(C->object_list_head.s32, 1, 1, ((CH_CHARACTER_RECORD*) o)->f_30);
			if (q != 0 && q->type.u16 != 0xfd) {
				name = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[q->type.u16];
				sprintf(buf, str_dummy_gate_ob_fmt_s, strupr(name + 1));
				q = (OBJECT_INSTANCE*) gm_QueryEntities(C->object_list_head.s32, 1, 0, 0xfd);
				k = init_AllocateGebaeudeSceneSlot((char*) C);
				if (k >= 0 && q != 0) {
					ch_QueueStandUpAnimation(o, str_sitzend_aufstehen);
					r = ch_UseGate(o, buf, str_dummy_gate_ob_AUSSEN_RAUM, k, C->entity_id.s32, q->entity_id.s32);
					if (r != 0) {
						name = e + 0x3d;
						m = r + 0x70;
						while ((*m++ = *name++) != 0) {
						}
					}
				}
			}
		}

		if (B->entity_id.s32 != C->entity_id.s32) {
			k = init_AllocateGebaeudeSceneSlot((char*) C);
			if (k < 0) {
				goto end;
			}
			d3_SelectSceneContext(k, 1);
			u = d3_FindSceneObject(0, 0x100, 0, str_dummy_TRANSPORTER_ENTRY);
			if (u != 0) {
				m = *(char**) (tp_ch_PathGrid + k * PATHGRID_STRIDE * 4);
				d3_TransformPoint(u, u + 0x4c, pos);
				if (d3sm_3D2SuperMap(m, pos, &col, &row, &height) != 0) {
					r = ch_CreateAction(o, 0x2d, col, row, k);
					if (r != 0) {
						strcpy(r + 0x70, e + 0x3d);
					}
				}
			}

			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, 0, -1, -1);
			ch_CreateAction(o, 0x38, 1);
			if (r == 0) {
				d3_SelectSceneContext(saved, 1);
				return 1;
			}
			strcpy(r + 0x70, e + 0x3d);
			if (C->scene_object.s32 != 0) {
				d3_SelectSceneContext(0, 1);
				u = d3_FindSceneObject(C->scene_object.s32, 0x100, 0, (char*) &str_dummy_TUER);
				if (u == 0) {
					u = d3_FindSceneObjectByPtrOrName(B->scene_object.p, 0x100, 0, (char*) &str_dummy_TUER);
				}
				if (u != 0) {
					d3_TransformPoint(u, u + 0x4c, pos);
				}
				else {
					d3_TransformPoint(C->scene_object.p, C->scene_object.p + 0x4c, pos);
				}
				*(float*) (r + 0x180) = pos[0];
				*(float*) (r + 0x184) = pos[1];
				*(float*) (r + 0x188) = pos[2];
				r[0x17c] = 1;
			}
		}
	}
	else {
		if (((CH_CHARACTER_RECORD*) o)->f_2c != A->entity_id.s32 && ((CH_CHARACTER_RECORD*) o)->f_2c != -1) {
			k = d3_GetContextIndex(((CH_CHARACTER_RECORD*) o)->f_88);
			if (k < 0) {
				goto end;
			}
			d3_SelectSceneContext(k, 1);
			ch_QueueStandUpAnimation(o, str_sitzend_aufstehen);
			u = d3_FindSceneObject(0, 0x100, 0, str_dummy_EINGANG);
			if (u != 0) {
				m = *(char**) (tp_ch_PathGrid + k * PATHGRID_STRIDE * 4);
				d3_TransformPoint(u, u + 0x4c, pos);
				if (d3sm_3D2SuperMap(m, pos, &col, &row, &height) != 0) {
					r = ch_CreateAction(o, 0x2d, col, row, k);
					if (r != 0) {
						name = e + 0x3d;
						m = r + 0x70;
						while ((*m++ = *name++) != 0) {
						}
					}
				}
			}

			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, 0, -1, -1);
			ch_CreateAction(o, 0x38, 1);
			if (r != 0) {
				name = e + 0x3d;
				m = r + 0x70;
				while ((*m++ = *name++) != 0) {
				}
				strcpy(r + 0xf0, "dummy_TUER");
				if (C != 0) {
					u = d3_FindSceneObject(C->scene_object.s32, 0x100, 0, (char*) &str_dummy_TUER);
					if (u != 0) {
						d3_TransformPoint(u, u + 0x4c, pos);
					}
					else if (C->scene_object.s32 != 0) {
						d3_TransformPoint(C->scene_object.p, C->scene_object.p + 0x4c, pos);
					}
					else {
						ReportMessage(str_cm_ExChrGotoBuilding_start_D3Object_is_NULL);
					}
					r[0x17c] = 1;
					*(float*) (r + 0x180) = pos[0];
					*(float*) (r + 0x184) = pos[1];
					*(float*) (r + 0x188) = pos[2];
				}
			}
		}
	}

	if (gm_CheckEntityType((char*) B) == 0) {
		d3_SelectSceneContext(0, 1);
		if (e[0x1d]) {
			u = d3_FindSceneObject(0, 0x100, 0, e + 0x1d);
		}
		else if (B->scene_object.s32 != 0) {
			if (((CH_CHARACTER_RECORD*) o)->f_124 != 0) {
				u = he_PickRandomTransporterDummy(B->scene_object.p);
			}
			else {
				u = d3_FindSceneObject(B->scene_object.s32, 0x100, 0, (char*) &str_dummy_TUER);
				if (u == 0) {
					u = d3_FindSceneObjectByPtrOrName(B->scene_object.p, 0x100, 0, (char*) &str_dummy_TUER);
				}
			}
			if (u == 0) {
				u = B->scene_object.p;
			}
		}
		if (u != 0) {
			m = *(char**) tp_ch_PathGrid;
			d3_TransformPoint(u, u + 0x4c, pos);
			if (d3sm_3D2SuperMap(m, pos, &col, &row, &height) != 0) {
				r = ch_CreateAction(o, 0x2d, col, row, 0);
				if (r != 0) {
					strcpy(r + 0x70, e + 0x3d);
				}
			}
		}

		if (e[0x1c] != 0) {
			goto saved_exit;
		}
		if (*(int*) (e + 0x18) != -1) {
			k = init_EnsureObjektSceneContext(gm_QueryEntities(B->object_list_head.s32, 1, 1, *(int*) (e + 0x18)));
		}
		else {
			k = 0;
		}
		if (k >= 0) {
			if (*(int*) (e + 0x18) == -1) {
				ReportMessage(str_cm_ExChrGotoBuilding_invalid_room_id_cm_ID_NONE);
			}
			else if (gm_QueryEntities(B->object_list_head.s32, 1, 1, *(int*) (e + 0x18)) == 0) {
				ReportMessage(str_cm_ExChrGotoBuilding_invalid_room_id_raum_NULL);
			}
			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, k, B->entity_id.s32, *(int*) (e + 0x18));
			if (r != 0) {
				strcpy(r + 0x70, e + 0x3d);
			}
			ch_CreateAction(o, 0x38, 1);
		}
		else {
			ReportMessage(str_cm_ExChrGotoBuilding_Could_not_find_universe);
		}
		r = ch_CreateAction(o, 0x39, k);
		if (r != 0) {
			strcpy(r + 0x70, e + 0x3d);
		}
	}
	else {
		if (B->entity_id.s32 != ((CH_CHARACTER_RECORD*) o)->f_2c) {
			d3_SelectSceneContext(0, 1);
			u = d3_FindSceneObject(B->scene_object.s32, 0x100, 0, (char*) &str_dummy_TUER);
			if (u == 0) {
				u = d3_FindSceneObjectByPtrOrName(B->scene_object.p, 0x100, 0, (char*) &str_dummy_TUER);
			}
			if (u != 0) {
				m = *(char**) tp_ch_PathGrid;
				d3_TransformPoint(u, u + 0x4c, pos);
				if (d3sm_3D2SuperMap(m, pos, &col, &row, &height) != 0) {
					r = ch_CreateAction(o, 0x2d, col, row, 0);
					if (r != 0) {
						strcpy(r + 0x70, e + 0x3d);
					}
				}
			}
		}
		if (e[0x1c] != 0) {
			goto saved_exit;
		}

		q = (OBJECT_INSTANCE*) gm_QueryEntities(B->object_list_head.s32, 1, 1, *(int*) (e + 0x18));
		if (q == 0) {
			q = (OBJECT_INSTANCE*) gm_QueryEntities(B->object_list_head.s32, 1, 0, 0xfd);
		}
		if (q == 0) {
			k = init_AllocateGebaeudeSceneSlot((char*) B);
			if (k < 0) {
				goto saved_exit;
			}
			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, k, B->entity_id.s32, -1);
			if (r != 0) {
				strcpy(r + 0x70, e + 0x3d);
				strcpy(r + 0xf0, "dummy_TRANSPORTER");
			}
			ch_CreateAction(o, 0x38, 1);
		}
		else if (q->type.u16 == 0xfd) {
			if (B->entity_id.s32 == ((CH_CHARACTER_RECORD*) o)->f_2c) {
				goto saved_exit;
			}
			k = init_AllocateGebaeudeSceneSlot((char*) B);
			if (k < 0) {
				goto end;
			}
			ch_CreateAction(o, 0x38, 0);
			r = ch_CreateAction(o, 0x33, k, B->entity_id.s32, q->entity_id.s32);
			if (r != 0) {
				strcpy(r + 0x70, e + 0x3d);
				strcpy(r + 0xf0, "dummy_TRANSPORTER_ENTRY");
			}
			ch_CreateAction(o, 0x38, 1);
			d3_SelectSceneContext(k, 1);
			if (((CH_CHARACTER_RECORD*) o)->f_124 != 0) {
				u = d3_FindSceneObject(0, 0x100, 0, (char*) &str_dummy_TRANSPORTER);
			}
			else {
				u = d3_FindSceneObject(0, 0x100, 0, str_dummy_EINGANG);
			}
			if (u == 0) {
				goto saved_exit;
			}
			m = *(char**) (tp_ch_PathGrid + k * PATHGRID_STRIDE * 4);
			d3_TransformPoint(u, u + 0x4c, pos);
			if (d3sm_3D2SuperMap(m, pos, &col, &row, &height) != 0) {
				r = ch_CreateAction(o, 0x2d, col, row, k);
				if (r != 0) {
					strcpy(r + 0x70, e + 0x3d);
				}
			}
		}
		else {
			k = init_EnsureObjektSceneContext((char*) q);
			name = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[q->type.u16];
			sprintf(buf, str_dummy_gate_ob_fmt_s, strupr(name + 1));
			if (C != 0) {
				r = ch_UseGate(o, str_dummy_EINGANG, buf, k, C->entity_id.s32, q->entity_id.s32);
				if (r != 0) {
					strcpy(r + 0x70, e + 0x3d);
				}
			}
		}
	}

saved_exit:
	d3_SelectSceneContext(saved, 1);
	if (out != 0) {
		out[0] = 1;
		out[1] = 7;
		*(char**) (out + 6) = o;
	}
end:
	return 0;
}
