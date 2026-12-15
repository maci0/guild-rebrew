#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#define TRANSPORT_GAME_TIME (gm_GameTime)
#if defined(REBREW_GOLDDE)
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
#define TRANSPORT_ENTITY_SLOTS (gm_EntitySlotTable)
#define TRANSPORT_VOICE_HANDLE (d3snd_CartSampleBank)
#define TRANSPORT_VISITED_BUILDING (d2_VisitedBuilding)
#define TRANSPORT_INTERIOR_BUILDING (d2_InteriorBuilding)
#define TRANSPORT_ACTIVE_TOWN (gm_ActiveTownIndex)
#define TRANSPORT_CITY_ENTITY (gm_CityEntity)
#define TRANSPORT_SNOW_EFFECT (d3_SnowEffect)
#define TRANSPORT_RAIN_EFFECT (d3_RainEffect)
#define TRANSPORT_BASE_CHANCE (flt_100_0)
#define TRANSPORT_SNOW_PENALTY (flt_15_0_alt)
#define TRANSPORT_RAIN_PENALTY (flt_10_0)
#define TRANSPORT_ERROR_TEXT (str_he_RunTransport_invalid_type)
#define TRANSPORT_VOICE_TAG (str_Karrenrumpeln_r)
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
extern int d3snd_CartSampleBank;
extern char* d2_VisitedBuilding;
extern char* d2_InteriorBuilding;
extern unsigned char gm_ActiveTownIndex;
extern unsigned short* gm_CityEntity;
extern int* d3_SnowEffect;
extern int* d3_RainEffect;
extern float flt_100_0;
extern float flt_15_0_alt;
extern float flt_10_0;
extern char str_he_RunTransport_invalid_type[];
extern char str_Karrenrumpeln_r[];

char* gm_StartFilteredEntitySearch(int, ...);
OBJECT_INSTANCE* gm_FindRecordById(int);
char* gm_SearchTable67(int);
void gm_ResolveEntityById(int, void*, int, int);
unsigned short gm_RandomMod(int);
int cm_GetCommandStatus(int);
int cm_SendSetHE(int, char*);
char* gm_GetChainNodeAtIndex(int, int);
int he_UnloadTransportCargoAtStop(void*, char);
int he_BuyTransportCargoAtStop(void*, char);
void cm_RequestSysMessage(int, void*);
void cm_SendKillTransporter(int);
int gm_AddTime(char*, int, int, int);
int gm_CompareGameTime(char*, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
int gm_GetBuildingTechEffect(char*, int, int);
void gm_ChangeObjektZustand(char*, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
void he_FreeAction(char*);
void he_SetActionSubject(char*, int);
void he_StepTransportCart(char*);
void he_StepTransportCarrier(char*);
void he_StepTransportEntry(char*);
void he_TransportStadtStadt(char*);
void ReportClientMessage(char*);
void sb_PlayVoice(int, char*, int, int, int, int, int);
void d2_CloseWindow(int);
int gm_IsGebaeudeOpen(char*, int, int);

/* ADDRESS: GOLDTL 0x0055ea30 */
/* ADDRESS: GOLDDE 0x00544c40 */
void he_RunTransport(char* e)
{
	BUILDING_RECORD* p44;
	char* p45;
	OBJECT_INSTANCE* pB0;
	BUILDING_RECORD* pB4;
	int v;
	char* q;
	float f;
	char* r;
	char c;
	int n;
	char buf[1128];
	pos14_7f4c00 stamp;

	if ((((HE_ACTION_RECORD*) e)->flags.u8 & 2) && (n = ((HE_ACTION_RECORD*) e)->pending_command_id) != -1) {
		if (!cm_GetCommandStatus(n)) {
			return;
		}
		((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	}
	p44 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	p45 = gm_StartFilteredEntitySearch(1, 0, 0x45);
	q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
	pB4 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b4.s32);
	if (p44 == 0 || q == 0 || pB4 == 0 || p45 == 0) {
		((HE_ACTION_RECORD*) e)->action_state = -1;
	}
	pB0 = gm_FindRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (pB0 == 0) {
		goto ret190;
	}
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		if ((((HE_ACTION_RECORD*) e)->flags.u8 & 2) == 0) {
			break;
		}
		((HE_ACTION_RECORD*) e)->f_e8 = -1;
		gm_AddTime(e + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(((HE_ACTION_RECORD*) e)->action_state + 1, e);
		return;
	case 1:
		if ((((HE_ACTION_RECORD*) e)->flags.u8 & 2) == 0) {
			break;
		}
		r = e + 0x52;
		if (gm_CompareGameTime(r, (int) &TRANSPORT_GAME_TIME) >= 0) {
			break;
		}
		n = ((HE_ACTION_RECORD*) e)->f_ec;
		if (n != -1 && !cm_GetCommandStatus(n)) {
			break;
		}
		n = ((HE_ACTION_RECORD*) e)->f_ec;
		if (n != -1 && cm_GetCommandStatus(n) == 2) {
			goto ret_minus1;
		}
		n = ((HE_ACTION_RECORD*) e)->f_c8.s32;
		((HE_ACTION_RECORD*) e)->f_ec = -1;
		if (n == 2) {
			he_StepTransportCart(e);
		}
		else if (n == 1) {
			he_StepTransportCarrier(e);
		}
		else if (n == 3) {
			he_TransportStadtStadt(e);
		}
		else if (n == 4) {
			he_StepTransportEntry(e);
		}
		else {
			ReportClientMessage(TRANSPORT_ERROR_TEXT);
		}
		((HE_ACTION_RECORD*) e)->f_d4 = ((HE_ACTION_RECORD*) e)->f_d4 + 1;
		*(pos14_7f4c00*) (e + 0x60) = TRANSPORT_GAME_TIME;
		r = e + 0x52;
		*(pos14_7f4c00*) r = TRANSPORT_GAME_TIME;
		gm_AddTime(r, 0, 5, 0);
		if (((HE_ACTION_RECORD*) e)->f_d4 == 5) {
			gm_ResolveEntityById(0, &q, 0, ((HE_ACTION_RECORD*) e)->f_ac.s32);
			if (gm_RandomMod(0x1e) > *(unsigned char*) (q + 0x12)) {
				io_FormatTextBuffer(buf + 0x68, 0x1c46, *(unsigned short*) q * 2 + 0x9a8);
				he_PostEntityMessage(
					TRANSPORT_ENTITY_SLOTS[((HE_ACTION_RECORD*) e)->house].id,
					-1,
					buf + 0x68,
					0,
					0x5ec,
					0
				);
				cm_SendKillTransporter(*(int*) (q + 2));
				((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
				return;
			}
		}
		if (e[0xf1]) {
			return;
		}
		if (((HE_ACTION_RECORD*) e)->f_d4 < 5) {
			return;
		}
		f = 0.0f;
		gm_ResolveEntityById(0, &q, 0, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		r = gm_SearchTable67(*(int*) (q + 0x1c));
		if (r != 0) {
			f = (float) gm_GetBuildingTechEffect(r, 2, 1) + TRANSPORT_BASE_CHANCE;
		}
		if (TRANSPORT_SNOW_EFFECT != 0 && *TRANSPORT_SNOW_EFFECT > 0x64) {
			f = f - TRANSPORT_SNOW_PENALTY;
		}
		else {
			if (TRANSPORT_RAIN_EFFECT != 0 && *TRANSPORT_RAIN_EFFECT > 200) {
				f = f - TRANSPORT_RAIN_PENALTY;
			}
		}
		n = gm_RandomMod(0x69);
		if ((double) n > (f * 0.01) * (double) *(unsigned char*) (q + 0x12)) {
			if ((TRANSPORT_ENTITY_SLOTS[((HE_ACTION_RECORD*) e)->house].kind == 6 ||
				 TRANSPORT_ENTITY_SLOTS[((HE_ACTION_RECORD*) e)->house].kind == 7) &&
				(*(unsigned char*) (q + 0x20) & 1) == 0) {
				io_FormatTextBuffer(buf + 0x68, 0x1c45);
				he_PostEntityMessage(
					TRANSPORT_ENTITY_SLOTS[((HE_ACTION_RECORD*) e)->house].id,
					-1,
					buf + 0x68,
					0,
					0x608,
					0
				);
			}
			gm_ChangeObjektZustand(*(char**) (q + 2), -0xa);
			e[0xf1] = 2;
			return;
		}
		e[0xf1] = 1;
		return;
	case 2:
		if ((((HE_ACTION_RECORD*) e)->flags.u8 == 0) & 2) {
			break;
		}
		n = ((HE_ACTION_RECORD*) e)->f_ec;
		if (n == -1 || cm_GetCommandStatus(n)) {
			((HE_ACTION_RECORD*) e)->f_ec = -1;
			gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b4.s32);
			stamp = TRANSPORT_GAME_TIME;
			gm_AddTime((char*) &stamp, 0, 0, 1);
			r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b4.s32);
			v = *(int*) (r + 1);
			cm_RequestSysMessage(4, &v);
			if (TRANSPORT_VISITED_BUILDING == r || TRANSPORT_INTERIOR_BUILDING == r) {
				sb_PlayVoice(TRANSPORT_VOICE_HANDLE, TRANSPORT_VOICE_TAG, 1, 0x3f, 0x7f, 0, 0);
			}
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(3, e);
			return;
		}
		break;
	case 3:
		if ((((HE_ACTION_RECORD*) e)->flags.u8 & 2) == 0) {
			break;
		}
		if (e[0xf2] != 0) {
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(4, e);
			return;
		}
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		return;
	case 4:
		if ((((HE_ACTION_RECORD*) e)->flags.u8 & 2) == 0) {
			break;
		}
		c = TRANSPORT_ACTIVE_TOWN;
		r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b4.s32);
		if (*r == 'G') {
			c = *(unsigned char*) (r + 0x65);
		}
		he_UnloadTransportCargoAtStop(pB0, c);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(5, e);
		return;
	case 5:
		if ((((HE_ACTION_RECORD*) e)->flags.u8 & 2) == 0) {
			break;
		}
		r = gm_GetChainNodeAtIndex(pB0->f_29.s32, pB0->f_2d.s32);
		if (r == 0) {
			goto ret_minus1;
		}
		r = gm_SearchTable67(*(int*) (r + 4));
		if (r == 0) {
			goto ret_minus1;
		}
		if (gm_IsGebaeudeOpen(r, 0, 0) != 0) {
			c = TRANSPORT_ACTIVE_TOWN;
			if (*r == 'G') {
				c = *(unsigned char*) (r + 0x65);
			}
			he_BuyTransportCargoAtStop(pB0, c);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			return;
		}
		r = e + 0x52;
		*(pos14_7f4c00*) r = TRANSPORT_GAME_TIME;
		gm_AddTime(r, 0, 0xf, 0);
		return;
	case -2:
		he_SetActionSubject(e, *TRANSPORT_CITY_ENTITY);
		if (((HE_ACTION_RECORD*) e)->f_c4.s32 != p44->entity_id.s32) {
			if (((HE_ACTION_RECORD*) e)->f_c4.s32 != pB4->entity_id.s32) {
				if (((HE_ACTION_RECORD*) e)->f_c4.s32 != *(int*) (q + 1)) {
					break;
				}
				goto transport_success;
			}
			goto ret_minus1;
		}
		goto transport_success;
	transport_success:
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(1, e);
		return;
	ret_minus1:
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		return;
	case -1:
		r = (char*) gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if ((((HE_ACTION_RECORD*) e)->flags.u8 & 2) != 0) {
			if (r == 0) {
				goto ret190;
			}
			if (gm_RandomMod(100) > 0x4b) {
				gm_ChangeObjektZustand(*(char**) (r + 2), -2);
			}
			if (((HE_ACTION_RECORD*) e)->f_e8 != -1) {
				d2_CloseWindow(((HE_ACTION_RECORD*) e)->f_e8);
			}
		}
		if (r != 0) {
			*(int*) (r + 0x24) = 0;
			*(unsigned char*) (r + 0x13) = *(unsigned char*) (r + 0x13) & 0xbf;
		}
		goto ret190;
	default:
		break;
	}
	return;
ret190:
	he_FreeAction(e);
}
