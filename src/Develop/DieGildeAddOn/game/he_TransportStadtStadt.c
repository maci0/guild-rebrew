#if defined(REBREW_GOLD)
#define TRANSPORT_ADDR_7E35C0 0x75f780
#define TRANSPORT_ADDR_5BA910 0x5af320
#define TRANSPORT_ADDR_7746C4 0x6f2308
#define TRANSPORT_ADDR_7746CC 0x6f2310
#define TRANSPORT_ADDR_7F4CA4 0x770b84
#define TRANSPORT_ADDR_6A6380 0x627330
#define TRANSPORT_ADDR_14A6558 0x143b3f8
#else
#define TRANSPORT_ADDR_7E35C0 0x7e35c0
#define TRANSPORT_ADDR_5BA910 0x5ba910
#define TRANSPORT_ADDR_7746C4 0x7746c4
#define TRANSPORT_ADDR_7746CC 0x7746cc
#define TRANSPORT_ADDR_7F4CA4 0x7f4ca4
#define TRANSPORT_ADDR_6A6380 0x6a6380
#define TRANSPORT_ADDR_14A6558 0x14a6558
#endif

#include <stdio.h>
extern int g_774650;

extern unsigned short *__cdecl gm_StartFilteredEntitySearch(int, ...);
extern void *__cdecl gm_FindRecordById(int);
extern int __cdecl gm_IsWarehouse(unsigned char *);
extern char *__cdecl he_PickRandomTransporterDummy(char *);
extern void __cdecl he_ApplyTransportSpeedModifiers(char *, char *);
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
extern int __cdecl CompareVector3WithinTolerance(float *, float *, float);
extern char *__cdecl gm_FindBuildingPrimarySlot(unsigned char *);
extern void __cdecl io_FormatTextBuffer(char *, int, ...);
extern void __cdecl he_MessageBoxQuickjump(int, int, char *, int, int, int, int,
					   int, int);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x544190: addresses read from its body (D18) */
#define ADDR_6B8010 0x661330
#elif defined(REBREW_GOLD)
#define ADDR_6B8010 0x633444
#else
#define ADDR_6B8010 0x6b8010
#endif
/* ADDRESS: GOLDTL 0x0055df80 */
/* ADDRESS: GOLDDE 0x00544190 */
void __cdecl he_TransportStadtStadt(char *transportEvent)
{
	char *v3;
	char *v4;
	char *v5;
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

	v3 = (char *)gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	v4 = (char *)gm_StartFilteredEntitySearch(1, 1, *(int *)(transportEvent + 0xb0));
	v5 = (char *)gm_StartFilteredEntitySearch(1, 1, *(int *)(transportEvent + 0xb4));
	if (*(int *)(transportEvent + 0xc4) == *(int *)(v4 + 1) && !*(char *)(transportEvent + 0xd0)) {
		l_saved = *(int *)ADDR_6B8010;
		d3_SelectSceneContext(0, 1);
		v6 = he_PickRandomTransporterDummy(*(char **)(v5 + 0x61));
		if (!v6)
			v6 = *(char **)(v5 + 0x61);
		d3_TransformPoint(v6, v6 + 0x4c, l_pos);
		if (gm_IsWarehouse((unsigned char *)v4))
			v6 = (char *)gm_QueryEntities(*(int *)(v3 + 0x5d), 1, 1, *(int *)(transportEvent + 0xac));
		else
			v6 = (char *)gm_QueryEntities(*(int *)(v4 + 0x5d), 1, 1,
						  *(int *)(transportEvent + 0xac));
		if (!v6)
			v6 = (char *)gm_FindRecordById(*(int *)(transportEvent + 0xac));
		if (v6) {
			v19 = *(int *)(v6 + 0x3b);
			he_ApplyTransportSpeedModifiers(transportEvent, v6);
			v7 = (int)d3sm_GetObjectSuperMap((char *)v19);
			*(char *)(transportEvent + 0xd0) = 1;
			d3sm_3D2SuperMap((char *)v7, l_pos, &l_a, &l_b, &l_c);
			*(int *)(transportEvent + 0xd8) = *(int *)&l_pos[0];
			*(int *)(transportEvent + 0xdc) = *(int *)&l_pos[1];
			*(int *)(transportEvent + 0xe0) = *(int *)&l_pos[2];
			if (!gm_IsWarehouse((unsigned char *)v4)) {
				if (*(int *)(v4 + 0x61)) {
					v8 = he_PickRandomTransporterDummy(*(char **)(v4 + 0x61));
					if (!(v8)) {
						v8 = *(char **)(v5 + 0x61);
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
				*(int *)(transportEvent + 0xec) = cm_RequestMoveObjekt(*(int *)(v3 + 1),
								   *(int *)(transportEvent + 0xb0),
								   *(int *)(transportEvent + 0xac));
		} else {
			gm_QueryEntities(0, 2, 7, 1, *(int *)(transportEvent + 0xac));
		}
		d3_SelectSceneContext(l_saved, 1);
		*(int *)(transportEvent + 0xc4) = *(int *)(v3 + 1);
		return;
	}
	if (*(int *)(transportEvent + 0xc4) != *(int *)(v3 + 1))
		return;
	v4 = (char *)gm_QueryEntities(*(int *)(v3 + 0x5d), 1, 1, *(int *)(transportEvent + 0xac));
	if (!v4)
		v4 = (char *)gm_QueryEntities(0, 2, 7, 1, *(int *)(transportEvent + 0xac));
	if (v4) {
		v6 = *(char **)(v4 + 0x3b);
		he_ApplyTransportSpeedModifiers(transportEvent, v4);
		v8 = *(char **)(v6 + 0x128);
		if (v8 && v8[9] == '-') {
			*(int *)(transportEvent + 0xd8) = *(int *)(v8 + 0x134);
			*(int *)(transportEvent + 0xdc) = *(int *)(v8 + 0x138);
			*(int *)(transportEvent + 0xe0) = *(int *)(v8 + 0x13c);
		}
		if (*(int *)(v6 + 0x128))
			return;
		v8 = *(char **)(v6 + 0x34);
		if (!CompareVector3WithinTolerance((float *)(v8 + 0x4c), (float *)(transportEvent + 0xd8),
				  300.0f) &&
		    *(int *)(transportEvent + 0xd4) <= 6)
			return;
		cm_RequestChangeBits(*(int *)(v4 + 2), 0x13, 1, 0, 0x40);
		if (!gm_IsWarehouse((unsigned char *)v5)) {
			cm_SendCreateAction0x38(*(int *)(v4 + 2), 0);
			*(int *)(transportEvent + 0xec) = cm_RequestMoveObjekt(*(int *)(v5 + 1),
							   *(int *)(v3 + 1),
							   *(int *)(transportEvent + 0xac));
		}
		if (gm_IsWarehouse((unsigned char *)v5))
			io_FormatTextBuffer(l_text, 0x1c43);
		else
			io_FormatTextBuffer(l_text, 0x1c44, v5);
		v10 = g_774650;
		if ((*(int *)(TRANSPORT_ADDR_7E35C0 + v10 * 8) != TRANSPORT_ADDR_5BA910 ||
		     (*(int *)TRANSPORT_ADDR_7746C4 != (int)v5 &&
		      (!gm_IsWarehouse((unsigned char *)v5) || !*(int *)TRANSPORT_ADDR_7746CC ||
		       (*(int *)TRANSPORT_ADDR_7746C4 != (int)v5 &&
			(!gm_IsWarehouse((unsigned char *)v5) ||
			 ((v1 = *(unsigned short *)*(int *)TRANSPORT_ADDR_7746CC,
			   (v1 < 0x92 || v1 > 0x97) && v1 != 0x2db))))))) &&
		    !(*(unsigned char *)(v4 + 0x20) & 1) &&
		    !*(char *)(transportEvent + 0xf2)) {
			v8 = gm_FindBuildingPrimarySlot((unsigned char *)v5);
			if (v8)
				he_MessageBoxQuickjump(*(int *)(TRANSPORT_ADDR_7F4CA4 +
								*(unsigned short *)(transportEvent + 8) * 0x21c),
						       *(int *)(v4 + 2), l_text, 0, 0x608,
						       *(int *)(v5 + 1), *(int *)(v8 + 2), 0, 0);
			else
				he_MessageBoxQuickjump(*(int *)(TRANSPORT_ADDR_7F4CA4 +
								*(unsigned short *)(transportEvent + 8) * 0x21c),
						       *(int *)(v4 + 2), l_text, 0, 0x608,
						       *(int *)(v5 + 1), -1, 0, 0);
		}
		*(int *)(transportEvent + 0xc4) = *(int *)(transportEvent + 0xb4);
		*(int *)(transportEvent + 0x84) = cm_SendSetHE(3, transportEvent);
		if (!*(int *)(v6 + 0x128) && *(int *)(transportEvent + 0xd4) > 6 &&
		    !CompareVector3WithinTolerance((float *)(*(int *)(v6 + 0x34) + 0x4c),
				  (float *)(transportEvent + 0xd8), 100.0f))
			sprintf(l_msg, (char *)TRANSPORT_ADDR_6A6380,
				*(int *)(TRANSPORT_ADDR_14A6558 + *(unsigned char *)v5 * 0x38));
	} else {
		__asm { int 3 }
		gm_QueryEntities(0, 2, 7, 1, *(int *)(transportEvent + 0xac));
	}
}
