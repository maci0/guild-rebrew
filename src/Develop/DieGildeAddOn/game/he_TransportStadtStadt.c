#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_he_TransportStadtStadt_character_action_not_atta[90];
extern int main_FrameHandlerStack[];
#if defined(REBREW_GOLD)
#define TRANSPORT_ADDR_5BA910 0x5af320
#define TRANSPORT_ADDR_7746C4 0x6f2308
#define TRANSPORT_ADDR_7746CC 0x6f2310
#define TRANSPORT_ADDR_14A6558 0x143b3f8
#else
#define TRANSPORT_ADDR_5BA910 0x5ba910
#define TRANSPORT_ADDR_7746C4 0x7746c4
#define TRANSPORT_ADDR_7746CC 0x7746cc
#define TRANSPORT_ADDR_14A6558 0x14a6558
#endif

#include <stdio.h>

extern unsigned short *__cdecl gm_StartFilteredEntitySearch(int, ...);
extern void *__cdecl gm_FindRecordById(int);
extern int __cdecl gm_IsWarehouse(unsigned char *);
extern void *__cdecl gm_QueryEntities(int, int, ...);
extern char *__cdecl d3sm_GetObjectSuperMap(char *);
extern char __cdecl d3sm_3D2SuperMap(char *, float *, int *, int *, float *);
extern void __cdecl d3_SelectSceneContext(int, int);
extern void __cdecl d3_TransformPoint(char *, char *, float *);
extern void __cdecl cm_SendCreateAction0x38(int, int);
extern void __cdecl cm_RequestWalkOnPath(int, int, int, int);
extern int __cdecl cm_RequestMoveObjekt(int, int, int);
extern void __cdecl cm_RequestChangeBits(int, int, int, int, int);
extern int __cdecl cm_SendSetHE(int, char *);
extern char *__cdecl gm_FindBuildingPrimarySlot(unsigned char *);
extern void __cdecl io_FormatTextBuffer(char *, int, ...);
extern void __cdecl he_MessageBoxQuickjump(int, int, char *, int, int, int, int,
					   int, int);

/* ADDRESS: GOLDTL 0x0055df80 */
/* ADDRESS: GOLDDE 0x00544190 */
void __cdecl he_TransportStadtStadt(char *transportEvent)
{
	BUILDING_RECORD* v3;
	char *v4;
	BUILDING_RECORD* v5;
	char *v6;
	char *v8;
	int v7;
	int v10;
	int v19;
	int l_saved;
	int l_a;
	int l_b;
	float l_pos[3];
	float l_c;
	float l_v13[3];
	char l_text[1024];
	char l_msg[1032];
	unsigned short v1;

	v3 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	v4 = (char *)gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b0);
	v5 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_b4.s32);
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 == *(int *)(v4 + 1) && !transportEvent[0xd0]) {
		l_saved = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 1);
		v6 = he_PickRandomTransporterDummy(v5->f_61.p);
		if (!v6)
			v6 = v5->f_61.p;
		d3_TransformPoint(v6, v6 + 0x4c, l_pos);
		if (gm_IsWarehouse((unsigned char *)v4))
			v6 = gm_QueryEntities(v3->f_5d.s32, 1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		else
			v6 = gm_QueryEntities(*(int *)(v4 + 0x5d), 1, 1,
						  ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		if (!v6)
			v6 = gm_FindRecordById(((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		if (v6) {
			v19 = *(int *)(v6 + 0x3b);
			he_ApplyTransportSpeedModifiers(transportEvent, v6);
			v7 = (int)d3sm_GetObjectSuperMap((char *)v19);
			transportEvent[0xd0] = 1;
			d3sm_3D2SuperMap((char *)v7, l_pos, &l_a, &l_b, &l_c);
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int *)&l_pos[0];
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 = *(int *)&l_pos[1];
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int *)&l_pos[2];
			if (!gm_IsWarehouse((unsigned char *)v4)) {
				if (*(int *)(v4 + 0x61)) {
					v8 = he_PickRandomTransporterDummy(*(char **)(v4 + 0x61));
					if (!(v8)) {
						v8 = v5->f_61.p;
						*(int *)&l_v13[0] = *(int *)(v8 + 0x4c);
						*(int *)&l_v13[1] = *(int *)(v8 + 0x50);
						*(int *)&l_v13[2] = *(int *)(v8 + 0x54);
					} else {
						d3_TransformPoint(v8, v8 + 0x4c, l_v13);
					}
				}
				cm_SendCreateAction0x38(*(int *)(v6 + 2), 1);
			}
			cm_RequestWalkOnPath(*(int *)(v6 + 2), l_a, l_b, 0);
			if (!gm_IsWarehouse((unsigned char *)v4))
				((HE_ACTION_RECORD*) transportEvent)->f_ec = cm_RequestMoveObjekt(v3->entity_id.s32,
								   ((HE_ACTION_RECORD*) transportEvent)->f_b0,
								   ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		} else {
			gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		d3_SelectSceneContext(l_saved, 1);
		((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 = v3->entity_id.s32;
		return;
	}
	if (((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 != v3->entity_id.s32)
		return;
	v4 = gm_QueryEntities(v3->f_5d.s32, 1, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	if (!v4)
		v4 = gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	if (v4) {
		v6 = *(char **)(v4 + 0x3b);
		he_ApplyTransportSpeedModifiers(transportEvent, v4);
		v8 = *(char **)(v6 + 0x128);
		if (v8 && v8[9] == '-') {
			((HE_ACTION_RECORD*) transportEvent)->f_d8 = *(int *)(v8 + 0x134);
			((HE_ACTION_RECORD*) transportEvent)->f_dc.s32 = *(int *)(v8 + 0x138);
			((HE_ACTION_RECORD*) transportEvent)->f_e0 = *(int *)(v8 + 0x13c);
		}
		if (*(int *)(v6 + 0x128))
			return;
		v8 = *(char **)(v6 + 0x34);
		if (!CompareVector3WithinTolerance((float *)(v8 + 0x4c), (float *)(transportEvent + 0xd8),
				  300.0f) &&
		    ((HE_ACTION_RECORD*) transportEvent)->f_d4 <= 6)
			return;
		cm_RequestChangeBits(*(int *)(v4 + 2), 0x13, 1, 0, 0x40);
		if (!gm_IsWarehouse((unsigned char *)v5)) {
			cm_SendCreateAction0x38(*(int *)(v4 + 2), 0);
			((HE_ACTION_RECORD*) transportEvent)->f_ec = cm_RequestMoveObjekt(v5->entity_id.s32,
							   v3->entity_id.s32,
							   ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
		}
		if (gm_IsWarehouse((unsigned char *)v5))
			io_FormatTextBuffer(l_text, 0x1c43);
		else
			io_FormatTextBuffer(l_text, 0x1c44, v5);
		v10 = main_FrameLoopDepth;
		if ((*(int *)((int) main_FrameHandlerStack + v10 * 8) != TRANSPORT_ADDR_5BA910 ||
		     (*(int *)TRANSPORT_ADDR_7746C4 != (int)v5 &&
		      (!gm_IsWarehouse((unsigned char *)v5) || !*(int *)TRANSPORT_ADDR_7746CC ||
		       (*(int *)TRANSPORT_ADDR_7746C4 != (int)v5 &&
			(!gm_IsWarehouse((unsigned char *)v5) ||
			 ((v1 = *(unsigned short *)*(int *)TRANSPORT_ADDR_7746CC,
			   (v1 < 0x92 || v1 > 0x97) && v1 != 0x2db))))))) &&
		    !(*(unsigned char *)(v4 + 0x20) & 1) &&
		    !transportEvent[0xf2]) {
			v8 = gm_FindBuildingPrimarySlot((unsigned char *)v5);
			if (v8)
				he_MessageBoxQuickjump(*(int *)(gm_EntityIdField +
								((HE_ACTION_RECORD*) transportEvent)->house * 0x21c),
						       *(int *)(v4 + 2), l_text, 0, 0x608,
						       v5->entity_id.s32, *(int *)(v8 + 2), 0, 0);
			else
				he_MessageBoxQuickjump(*(int *)(gm_EntityIdField +
								((HE_ACTION_RECORD*) transportEvent)->house * 0x21c),
						       *(int *)(v4 + 2), l_text, 0, 0x608,
						       v5->entity_id.s32, -1, 0, 0);
		}
		((HE_ACTION_RECORD*) transportEvent)->f_c4.s32 = ((HE_ACTION_RECORD*) transportEvent)->f_b4.s32;
		((HE_ACTION_RECORD*) transportEvent)->f_84 = cm_SendSetHE(3, transportEvent);
		if (!*(int *)(v6 + 0x128) && ((HE_ACTION_RECORD*) transportEvent)->f_d4 > 6 &&
		    !CompareVector3WithinTolerance((float *)(*(int *)(v6 + 0x34) + 0x4c),
				  (float *)(transportEvent + 0xd8), 100.0f))
			sprintf(l_msg, str_he_TransportStadtStadt_character_action_not_atta,
				*(int *)(TRANSPORT_ADDR_14A6558 + v5->type.u8 * 0x38));
	} else {
		__asm { int 3 }
		gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) transportEvent)->f_ac.s32);
	}
}
