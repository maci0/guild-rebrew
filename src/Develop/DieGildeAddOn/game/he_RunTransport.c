#include "Develop/DieGildeAddOn/game/event_deal.h"
extern char* d2_InteriorBuilding;
extern char* d2_VisitedBuilding;
extern float flt_100_0;
extern float flt_10_0;
extern float flt_15_0_alt;
extern int d3snd_CartSampleBank;
extern int* d3_RainEffect;
extern int* d3_SnowEffect;
extern unsigned char gm_ActiveTownIndex;
extern unsigned short* gm_CityEntity;
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#define TRANSPORT_GAME_TIME (gm_GameTime)
#if defined(REBREW_GOLDDETL)
#define TRANSPORT_ENTITY_SLOTS (((Slot21c*) 0x79cd40))
#define TRANSPORT_VOICE_HANDLE ((d3snd_CartSampleBank))
#define TRANSPORT_VISITED_BUILDING ((d2_VisitedBuilding))
#define TRANSPORT_INTERIOR_BUILDING ((d2_InteriorBuilding))
#define TRANSPORT_ACTIVE_TOWN ((gm_ActiveTownIndex))
#define TRANSPORT_CITY_ENTITY ((gm_CityEntity))
#define TRANSPORT_SNOW_EFFECT ((d3_SnowEffect))
#define TRANSPORT_RAIN_EFFECT ((d3_RainEffect))
#define TRANSPORT_BASE_CHANCE ((flt_100_0))
#define TRANSPORT_SNOW_PENALTY ((flt_15_0_alt))
#define TRANSPORT_RAIN_PENALTY ((flt_10_0))
#define TRANSPORT_ERROR_TEXT "he_RunTransport: invalid type!"
#define TRANSPORT_VOICE_TAG "Karrenrumpeln_r"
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
#define TRANSPORT_ERROR_TEXT "he_RunTransport: invalid type!"
#define TRANSPORT_VOICE_TAG "Karrenrumpeln_r"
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
int gm_CompareGameTime(char* first_time, int second_time);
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
void ReportMessage(char*);
void sb_PlayVoice(int, char*, int, int, int, int, int);
void d2_CloseWindow(int);
int gm_IsGebaeudeOpen(char*, int, int);

#define TOWN_INDEX (*(char*) &q)

/* ADDRESS: GOLDTL 0x0055ea30 */
/* ADDRESS: GOLDDETL 0x00544c40 */
/* ADDRESS: GOLD 0x00556850 */
/* ADDRESS: GOLDDE 0x00556600 */
void he_RunTransport(char* action)
{
	BUILDING_RECORD* transit_building;
	char* required_type45_building;
	OBJECT_INSTANCE* transport;
	BUILDING_RECORD* destination_building;
	/* Cases 4 and 5 keep the town index in q's low byte: the reference
	   stores it at q's frame slot, and a separate char local gets its own
	   slot and reorders the frame. */
	char* q;
	float condition_chance_percent;
	float condition_chance_fraction;
	char* r;
	int n;
	char kind;
	char message_buffer[1128];
	/* One 0x14-byte frame object (esp+0xc in the reference) holds the
	   adjusted game time and later the destination building id. */
	union {
		pos14_7f4c00 time;
		int building_id;
		char raw[0x14];
	} scratch;

	if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) && (n = ((HE_ACTION_RECORD*) action)->pending_command_id) != -1) {
		if (!cm_GetCommandStatus(n)) {
			return;
		}
		((HE_ACTION_RECORD*) action)->pending_command_id = -1;
	}
	transit_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	required_type45_building = gm_StartFilteredEntitySearch(1, 0, 0x45);
	q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
	destination_building =
		(BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
	if (transit_building == 0 || q == 0 || destination_building == 0 || required_type45_building == 0) {
		((HE_ACTION_RECORD*) action)->action_state = -1;
	}
	transport = gm_FindRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (transport == 0) {
		goto ret190;
	}
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		((HE_ACTION_RECORD*) action)->f_e8 = -1;
		gm_AddTime(action + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) action)->pending_command_id =
			cm_SendSetHE(((HE_ACTION_RECORD*) action)->action_state + 1, action);
		return;
	case 1:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		r = action + 0x52;
		if (gm_CompareGameTime(r, (int) &TRANSPORT_GAME_TIME) >= 0) {
			break;
		}
		n = ((HE_ACTION_RECORD*) action)->f_ec;
		if (n != -1 && !cm_GetCommandStatus(n)) {
			break;
		}
		n = ((HE_ACTION_RECORD*) action)->f_ec;
		if (n != -1 && cm_GetCommandStatus(n) == 2) {
			goto ret_minus1;
		}
		n = ((HE_ACTION_RECORD*) action)->f_c8.s32;
		((HE_ACTION_RECORD*) action)->f_ec = -1;
		if (n == 2) {
			he_StepTransportCart(action);
		}
		else if (n == 1) {
			he_StepTransportCarrier(action);
		}
		else if (n == 3) {
			he_TransportStadtStadt(action);
		}
		else if (n == 4) {
			he_StepTransportEntry(action);
		}
		else {
			ReportMessage(TRANSPORT_ERROR_TEXT);
		}
		((HE_ACTION_RECORD*) action)->f_d4 = ((HE_ACTION_RECORD*) action)->f_d4 + 1;
		*(pos14_7f4c00*) (action + 0x60) = TRANSPORT_GAME_TIME;
		r = action + 0x52;
		*(pos14_7f4c00*) r = TRANSPORT_GAME_TIME;
		gm_AddTime(r, 0, 5, 0);
		if (((HE_ACTION_RECORD*) action)->f_d4 == 5) {
			gm_ResolveEntityById(0, &q, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
			if (gm_RandomMod(0x1e) > *(unsigned char*) (q + 0x12)) {
				io_FormatTextBuffer(message_buffer + 0x68, 0x1c46, *(unsigned short*) q * 2 + 0x9a8);
				he_PostEntityMessage(
					TRANSPORT_ENTITY_SLOTS[((HE_ACTION_RECORD*) action)->house].id,
					-1,
					message_buffer + 0x68,
					0,
					0x5ec,
					0
				);
				cm_SendKillTransporter(*(int*) (q + 2));
				((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
				return;
			}
		}
		if (action[0xf1]) {
			return;
		}
		if (((HE_ACTION_RECORD*) action)->f_d4 < 5) {
			return;
		}
		condition_chance_percent = 0.0f;
		gm_ResolveEntityById(0, &q, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		r = gm_SearchTable67(*(int*) (q + 0x1c));
		if (r != 0) {
			condition_chance_percent = (float) gm_GetBuildingTechEffect(r, 2, 1) + TRANSPORT_BASE_CHANCE;
		}
		if (TRANSPORT_SNOW_EFFECT != 0 && *TRANSPORT_SNOW_EFFECT > 0x64) {
			condition_chance_percent = (condition_chance_percent - TRANSPORT_SNOW_PENALTY);
		}
		else {
			if (TRANSPORT_RAIN_EFFECT != 0 && *TRANSPORT_RAIN_EFFECT > 200) {
				condition_chance_percent = (condition_chance_percent - TRANSPORT_RAIN_PENALTY);
			}
		}
		n = gm_RandomMod(0x69);
		condition_chance_fraction = (float) (condition_chance_percent * 0.01);
		if (n > condition_chance_fraction * *(unsigned char*) (q + 0x12)) {
			if ((TRANSPORT_ENTITY_SLOTS[((HE_ACTION_RECORD*) action)->house].kind == 6 ||
				 TRANSPORT_ENTITY_SLOTS[((HE_ACTION_RECORD*) action)->house].kind == 7) &&
				(*(unsigned char*) (q + 0x20) & 1) == 0) {
				io_FormatTextBuffer(message_buffer + 0x68, 0x1c45);
				he_PostEntityMessage(
					TRANSPORT_ENTITY_SLOTS[((HE_ACTION_RECORD*) action)->house].id,
					-1,
					message_buffer + 0x68,
					0,
					0x608,
					0
				);
			}
			gm_ChangeObjektZustand(*(char**) (q + 2), -0xa);
			action[0xf1] = 2;
			return;
		}
		action[0xf1] = 1;
		return;
	case 2:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 == 0) & 2) {
			break;
		}
		n = ((HE_ACTION_RECORD*) action)->f_ec;
		if (n == -1 || cm_GetCommandStatus(n)) {
			((HE_ACTION_RECORD*) action)->f_ec = -1;
			gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			scratch.time = TRANSPORT_GAME_TIME;
			gm_AddTime((char*) &scratch.time, 0, 0, 1);
			r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
			scratch.building_id = *(int*) (r + 1);
			cm_RequestSysMessage(4, &scratch.building_id);
			if (TRANSPORT_VISITED_BUILDING == r || TRANSPORT_INTERIOR_BUILDING == r) {
				sb_PlayVoice(TRANSPORT_VOICE_HANDLE, TRANSPORT_VOICE_TAG, 1, 0x3f, 0x7f, 0, 0);
			}
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(3, action);
			return;
		}
		break;
	case 3:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		if (action[0xf2] != 0) {
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(4, action);
			return;
		}
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		return;
	case 4:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		TOWN_INDEX = TRANSPORT_ACTIVE_TOWN;
		r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
		if (*r == 'G') {
			TOWN_INDEX = *(unsigned char*) (r + 0x65);
		}
		he_UnloadTransportCargoAtStop(transport, TOWN_INDEX);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(5, action);
		return;
	case 5:
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) == 0) {
			break;
		}
		r = gm_GetChainNodeAtIndex(transport->route_points.s32, transport->transport_route_index.s32);
		if (r == 0) {
			goto ret_minus1;
		}
		r = gm_SearchTable67(*(int*) (r + 4));
		if (r == 0) {
			goto ret_minus1;
		}
		if (gm_IsGebaeudeOpen(r, 0, 0) != 0) {
			kind = *r;
			TOWN_INDEX = TRANSPORT_ACTIVE_TOWN;
			if (kind == 'G') {
				TOWN_INDEX = *(unsigned char*) (r + 0x65);
			}
			he_BuyTransportCargoAtStop(transport, TOWN_INDEX);
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
		r = action + 0x52;
		*(pos14_7f4c00*) r = TRANSPORT_GAME_TIME;
		gm_AddTime(r, 0, 0xf, 0);
		return;
	case -2:
		he_SetActionSubject(action, *TRANSPORT_CITY_ENTITY);
		if (((HE_ACTION_RECORD*) action)->f_c4.s32 == transit_building->entity_id.s32) {
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
			return;
		}
		if (((HE_ACTION_RECORD*) action)->f_c4.s32 == destination_building->entity_id.s32) {
		ret_minus1:
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
		if (((HE_ACTION_RECORD*) action)->f_c4.s32 == *(int*) (q + 1)) {
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
		}
		break;
	case -1:
		r = (char*) gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) != 0) {
			if (r == 0) {
				goto ret190;
			}
			if (gm_RandomMod(100) > 0x4b) {
				gm_ChangeObjektZustand(*(char**) (r + 2), -2);
			}
			if (((HE_ACTION_RECORD*) action)->f_e8 != -1) {
				d2_CloseWindow(((HE_ACTION_RECORD*) action)->f_e8);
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
	he_FreeAction(action);
}

#undef TOWN_INDEX
