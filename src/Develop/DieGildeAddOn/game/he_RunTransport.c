#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#if defined(REBREW_GOLDDE)
#define TRANSPORT_GAME_TIME ((*(pos14_7f4c00*) 0x79cca0))
#define TRANSPORT_ENTITY_SLOTS (((Slot21c*) 0x79cd40))
#define TRANSPORT_VOICE_HANDLE ((*(int*) 0x71d8ec))
#define TRANSPORT_VISITED_BUILDING ((*(char**) 0x71d7e0))
#define TRANSPORT_INTERIOR_BUILDING ((*(char**) 0x71d7e4))
#define TRANSPORT_ACTIVE_TOWN ((*(unsigned char*) 0x71d095))
#define TRANSPORT_CITY_ENTITY ((*(unsigned short**) 0x71d0c8))
#define TRANSPORT_SNOW_EFFECT ((*(int**) 0x78c7dc))
#define TRANSPORT_RAIN_EFFECT ((*(int**) 0x78c7d8))
#define TRANSPORT_BASE_CHANCE ((*(float*) 0x615bf8))
#define TRANSPORT_SNOW_PENALTY ((*(float*) 0x615858))
#define TRANSPORT_RAIN_PENALTY ((*(float*) 0x616fbc))
#define TRANSPORT_ERROR_TEXT (((char*) 0x65065c))
#define TRANSPORT_VOICE_TAG (((char*) 0x65064c))
#else
#define TRANSPORT_GAME_TIME (gm_GameTime)
#define TRANSPORT_ENTITY_SLOTS (gm_EntitySlotTable)
#define TRANSPORT_VOICE_HANDLE (g_7747cc)
#define TRANSPORT_VISITED_BUILDING (d2_VisitedBuilding)
#define TRANSPORT_INTERIOR_BUILDING (d2_InteriorBuilding)
#define TRANSPORT_ACTIVE_TOWN (gm_ActiveTownIndex)
#define TRANSPORT_CITY_ENTITY (gm_CityEntity)
#define TRANSPORT_SNOW_EFFECT (d3_SnowEffect)
#define TRANSPORT_RAIN_EFFECT (d3_RainEffect)
#define TRANSPORT_BASE_CHANCE (flt_100_0)
#define TRANSPORT_SNOW_PENALTY (g_662938)
#define TRANSPORT_RAIN_PENALTY (g_6640cc)
#define TRANSPORT_ERROR_TEXT (g_6a63ec)
#define TRANSPORT_VOICE_TAG (g_6a63dc)
#endif

#include "Develop/client_types.h"

typedef struct Slot21c {
	char pad0[2];
	unsigned char kind;
	char pad3;
	int id;
	char pad8[0x214];
} Slot21c;
/* SIZE 0x21c */

extern pos14_7f4c00 gm_GameTime;
extern Slot21c gm_EntitySlotTable[];
extern int g_7747cc;
extern char *d2_VisitedBuilding;
extern char *d2_InteriorBuilding;
extern unsigned char gm_ActiveTownIndex;
extern unsigned short *gm_CityEntity;
extern int *d3_SnowEffect;
extern int *d3_RainEffect;
extern float flt_100_0;
extern float g_662938;
extern float g_6640cc;
extern double dbl_0_01;
extern char g_6a63ec[];
extern char g_6a63dc[];

char *__cdecl gm_StartFilteredEntitySearch(int, ...);
OBJECT_INSTANCE*__cdecl gm_FindRecordById(int);
char *__cdecl gm_SearchTable67(int);
void __cdecl gm_ResolveEntityById(int, void *, int, int);
unsigned short __cdecl gm_RandomMod(int);
int __cdecl cm_GetCommandStatus(int);
int __cdecl cm_SendSetHE(int, char *);
char *__cdecl gm_GetChainNodeAtIndex(int, int);
int __cdecl he_UnloadTransportCargoAtStop(void *, char);
int __cdecl he_BuyTransportCargoAtStop(void *, char);
void __cdecl cm_RequestSysMessage(int, void *);
void __cdecl cm_SendKillTransporter(int);
int __cdecl gm_AddTime(char *, int, int, int);
int __cdecl gm_CompareGameTime(char *, int);
OBJECT_INSTANCE*__cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl gm_GetBuildingTechEffect(char *, int, int);
void __cdecl gm_ChangeObjektZustand(char *, int);
void __cdecl io_FormatTextBuffer(char *, int, ...);
void __cdecl he_PostEntityMessage(int, int, char *, int, int, int);
void __cdecl he_FreeAction(char *);
void __cdecl he_SetActionSubject(char *, int);
void __cdecl he_StepTransportCart(char *);
void __cdecl he_StepTransportCarrier(char *);
void __cdecl he_StepTransportEntry(char *);
void __cdecl he_TransportStadtStadt(char *);
void __cdecl ReportClientMessage(char *);
void __cdecl sb_PlayVoice(int, char *, int, int, int, int, int);
void __cdecl d2_CloseWindow(int);
int __cdecl gm_IsGebaeudeOpen(char *, int, int);

/* ADDRESS: GOLDTL 0x0055ea30 */
/* ADDRESS: GOLDDE 0x00544c40 */
void __cdecl he_RunTransport(char *e)
{
	BUILDING_RECORD* p44;
	char *p45;
	OBJECT_INSTANCE* pB0;
	BUILDING_RECORD* pB4;
	char *q;
	char *r;
	char c;
	float f;
	int n;
	int v;
	char buf[1024];
	pos14_7f4c00 stamp;

	if ((*(unsigned char *)(e + 0x78) & 2) && (n = *(int *)(e + 0x84)) != -1) {
		if (!cm_GetCommandStatus(n)) {
			return;
		}
		*(int *)(e + 0x84) = -1;
	}
	p44 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	p45 = (char *)gm_StartFilteredEntitySearch(1, 0, 0x45);
	q = (char *)gm_StartFilteredEntitySearch(1, 1, *(int *)(e + 0xb0));
	pB4 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int *)(e + 0xb4));
	if (p44 == 0 || q == 0 || pB4 == 0 || p45 == 0) {
		*(int *)(e + 0x70) = -1;
	}
	pB0 = gm_FindRecordById(*(int *)(e + 0xac));
	if (pB0 == 0) {
		goto ret190;
	}
	switch (*(int *)(e + 0x70)) {
	case 0:
		if ((*(unsigned char *)(e + 0x78) & 2) == 0) {
			break;
		}
		*(int *)(e + 0xe8) = -1;
		gm_AddTime(e + 0x52, 0, 0, 1);
		*(int *)(e + 0x84) = cm_SendSetHE(*(int *)(e + 0x70) + 1, e);
		return;
	case 1:
		if ((*(unsigned char *)(e + 0x78) & 2) == 0) {
			break;
		}
		r = e + 0x52;
		if (gm_CompareGameTime(r, (int) &TRANSPORT_GAME_TIME) >= 0) {
			break;
		}
		n = *(int *)(e + 0xec);
		if (n != -1 && !cm_GetCommandStatus(n)) {
			break;
		}
		n = *(int *)(e + 0xec);
		if (n != -1 && cm_GetCommandStatus(n) == 2) {
			goto ret_minus1;
		}
		n = *(int *)(e + 0xc8);
		*(int *)(e + 0xec) = -1;
		if (n == 2) {
			he_StepTransportCart(e);
		} else if (n == 1) {
			he_StepTransportCarrier(e);
		} else if (n == 3) {
			he_TransportStadtStadt(e);
		} else if (n == 4) {
			he_StepTransportEntry(e);
		} else {
			ReportClientMessage(TRANSPORT_ERROR_TEXT);
		}
		*(int *)(e + 0xd4) = *(int *)(e + 0xd4) + 1;
		*(pos14_7f4c00 *)(e + 0x60) = TRANSPORT_GAME_TIME;
		r = e + 0x52;
		*(pos14_7f4c00 *)r = TRANSPORT_GAME_TIME;
		gm_AddTime(r, 0, 5, 0);
		if (*(int *)(e + 0xd4) == 5) {
			gm_ResolveEntityById(0, &q, 0, *(int *)(e + 0xac));
			if ((unsigned short)gm_RandomMod(0x1e) > *(unsigned char *)(q + 0x12)) {
				io_FormatTextBuffer(buf, 0x1c46, *(unsigned short *)q * 2 + 0x9a8);
				he_PostEntityMessage(TRANSPORT_ENTITY_SLOTS[(unsigned short)*(unsigned short *)(e + 8)].id, -1, buf, 0, 0x5ec, 0);
				cm_SendKillTransporter(*(int *)(q + 2));
				*(int *)(e + 0x84) = cm_SendSetHE(-1, e);
				return;
			}
		}
		if (*(char *)(e + 0xf1)) {
			return;
		}
		if (*(int *)(e + 0xd4) < 5) {
			return;
		}
		f = 0.0f;
		gm_ResolveEntityById(0, &q, 0, *(int *)(e + 0xac));
		r = gm_SearchTable67(*(int *)(q + 0x1c));
		if (r != 0) {
			f = (float)gm_GetBuildingTechEffect(r, 2, 1) + TRANSPORT_BASE_CHANCE;
		}
		if (TRANSPORT_SNOW_EFFECT != 0 && *TRANSPORT_SNOW_EFFECT > 0x64) {
			f = f - TRANSPORT_SNOW_PENALTY;
		} else {
			if (TRANSPORT_RAIN_EFFECT != 0 && *TRANSPORT_RAIN_EFFECT > 200) {
				f = f - TRANSPORT_RAIN_PENALTY;
			}
		}
		n = (unsigned short)gm_RandomMod(0x69);
		if (n > (f * 0.01) * *(unsigned char *)(q + 0x12)) {
			if ((TRANSPORT_ENTITY_SLOTS[(unsigned short)*(unsigned short *)(e + 8)].kind == 6 || TRANSPORT_ENTITY_SLOTS[(unsigned short)*(unsigned short *)(e + 8)].kind == 7) &&
				(*(unsigned char *)(q + 0x20) & 1) == 0) {
				io_FormatTextBuffer(buf, 0x1c45);
				he_PostEntityMessage(TRANSPORT_ENTITY_SLOTS[(unsigned short)*(unsigned short *)(e + 8)].id, -1, buf, 0, 0x608, 0);
			}
			gm_ChangeObjektZustand(*(char **)(q + 2), -0xa);
			*(char *)(e + 0xf1) = 2;
			return;
		}
		*(char *)(e + 0xf1) = 1;
		return;
	case 2:
		if ((*(unsigned char *)(e + 0x78) == 0) & 2) {
			break;
		}
		n = *(int *)(e + 0xec);
		if (n == -1 || cm_GetCommandStatus(n)) {
			*(int *)(e + 0xec) = -1;
			gm_StartFilteredEntitySearch(1, 1, *(int *)(e + 0xb4));
			stamp = TRANSPORT_GAME_TIME;
			gm_AddTime((char *)&stamp, 0, 0, 1);
			r = (char *)gm_StartFilteredEntitySearch(1, 1, *(int *)(e + 0xb4));
			v = *(int *)(r + 1);
			cm_RequestSysMessage(4, &v);
			if (TRANSPORT_VISITED_BUILDING == r || TRANSPORT_INTERIOR_BUILDING == r) {
				sb_PlayVoice(TRANSPORT_VOICE_HANDLE, TRANSPORT_VOICE_TAG, 1, 0x3f, 0x7f, 0, 0);
			}
			*(int *)(e + 0x84) = cm_SendSetHE(3, e);
			return;
		}
		break;
	case 3:
		if ((*(unsigned char *)(e + 0x78) & 2) == 0) {
			break;
		}
		if (*(char *)(e + 0xf2) != 0) {
			*(int *)(e + 0x84) = cm_SendSetHE(4, e);
			return;
		}
		goto ret_minus1;
	case 4:
		if ((*(unsigned char *)(e + 0x78) & 2) == 0) {
			break;
		}
		r = (char *)gm_StartFilteredEntitySearch(1, 1, *(int *)(e + 0xb4));
		c = TRANSPORT_ACTIVE_TOWN;
		if (*r == 'G') {
			c = *(unsigned char *)(r + 0x65);
		}
		he_UnloadTransportCargoAtStop(pB0, c);
		*(int *)(e + 0x84) = cm_SendSetHE(5, e);
		return;
	case 5:
		if ((*(unsigned char *)(e + 0x78) & 2) == 0) {
			break;
		}
		r = (char *)gm_GetChainNodeAtIndex(pB0->f_29.s32, pB0->f_2d.s32);
		if (r == 0) {
			goto ret_minus1;
		}
		q = gm_SearchTable67(*(int *)(r + 4));
		if (q == 0) {
			goto ret_minus1;
		}
		if (gm_IsGebaeudeOpen(q, 0, 0) != 0) {
			c = TRANSPORT_ACTIVE_TOWN;
			if (*q == 'G') {
				c = *(unsigned char *)(q + 0x65);
			}
			he_BuyTransportCargoAtStop(pB0, c);
			*(int *)(e + 0x84) = cm_SendSetHE(-1, e);
			return;
		}
		r = e + 0x52;
		*(pos14_7f4c00 *)r = TRANSPORT_GAME_TIME;
		gm_AddTime(r, 0, 0xf, 0);
		return;
	case -2:
		he_SetActionSubject(e, *TRANSPORT_CITY_ENTITY);
		if (*(int *)(e + 0xc4) == p44->entity_id.s32) {
			*(int *)(e + 0x84) = cm_SendSetHE(1, e);
			return;
		}
		if (*(int *)(e + 0xc4) == pB4->entity_id.s32) {
			goto ret_minus1;
		}
		if (*(int *)(e + 0xc4) != *(int *)(q + 1)) {
			break;
		}
		*(int *)(e + 0x84) = cm_SendSetHE(1, e);
		return;
	case -1:
		r = (char *)gm_QueryEntities(0, 2, 7, 1, *(int *)(e + 0xac));
		if ((*(unsigned char *)(e + 0x78) & 2) != 0) {
			if (r == 0) {
				goto ret190;
			}
			if ((unsigned short)gm_RandomMod(100) > 0x4b) {
				gm_ChangeObjektZustand(*(char **)(r + 2), -2);
			}
			if (*(int *)(e + 0xe8) != -1) {
				d2_CloseWindow(*(int *)(e + 0xe8));
			}
		}
		if (r != 0) {
			*(int *)(r + 0x24) = 0;
			*(unsigned char *)(r + 0x13) = *(unsigned char *)(r + 0x13) & 0xbf;
		}
		goto ret190;
	default:
		break;
	}
	return;
ret_minus1:
	*(int *)(e + 0x84) = cm_SendSetHE(-1, e);
	return;
ret190:
	he_FreeAction(e);
}
