#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"
/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x214];
};

/* SIZE 0x24d */
struct race {
	unsigned char kind;
	char pad1[0x24c];
};

extern pos14_7f4c00 gm_GameTime;
extern struct house gm_EntitySlotTable[];
extern unsigned char* lpGebaeudePROT;
extern char str_empty[];

char* gm_LookupEntityRecordById(int);
int gm_CompareGameTime(pos14_7f4c00* first_time, pos14_7f4c00* second_time);
char* gm_StartFilteredEntitySearch(int, int, int);
int gm_GetBuildingTechEffect(char*, int, int);
typedef struct Time Time;
int gm_CalcElapsedWorkMinutes(Time* start, Time* end, char* building);
void cm_AppendPacketFieldValue(int, int, short, unsigned char*);
void cm_RequestChangeAttribute(void);
void gm_AddTime(pos14_7f4c00*, int, int, int);
char* gm_FindBuildingOwner(unsigned char*);
char* gm_QueryEntities(int, int, int, int);
char* gm_SetupEntityQuery(char*);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, char*, char*);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_FreeAction(char*);

/* Query state machine: state 0 rolls a random increase of the entity record
 * selected at e+0xb0, state 1 sends the request to the selected entity. */
/* ADDRESS: GOLDTL 0x00560eb0 */
/* ADDRESS: GOLDDETL 0x00547080 */
/* ADDRESS: GOLDDE 0x00558a40 */
void he_RunTrainierenSkill(char* e)
{
	char* who;
	char* q;
	char* r;
	char* s;
	unsigned char* p;
	BUILDING_PROTOTYPE* row;
	unsigned char add;
	float skill;
	float n;
	double months;
	char buf[0x200];

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		who = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
		if (who != 0 && (unsigned char) who[((unsigned char*) e)[0xac] + 0x80] < 252.0f) {
			q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_10);
			if (q == 0) {
				break;
			}
			if (gm_CompareGameTime(&gm_GameTime, (pos14_7f4c00*) (e + 0xb8)) < 0) {
				n = ((int (*)(pos14_7f4c00*, pos14_7f4c00*, char*))
						 gm_CalcElapsedWorkMinutes)((pos14_7f4c00*) (e + 0x60), &gm_GameTime, q);
			}
			else {
				n = ((int (*)(pos14_7f4c00*, pos14_7f4c00*, char*))
						 gm_CalcElapsedWorkMinutes)((pos14_7f4c00*) (e + 0x60), (pos14_7f4c00*) (e + 0xb8), q);
				((HE_ACTION_RECORD*) e)->action_state = 1;
			}
			skill = gm_GetBuildingTechEffect(q, 0xc, 1);
			months = n * (1.0 / 30.0);
			add = ((months * 8.0) * (skill * 0.01 + 1.0));
			p = (unsigned char*) &who[((unsigned char*) e)[0xac] + 0x80];
			add = (add / (*p * (1.0f / 252.0f) + 1.0));
			if (add + *p > 252.0f) {
				add = (252.0f - *p);
			}
			cm_BeginPacketFieldDelta(who, ((ENTITY_SLOT*) who)->entity_id.s32);
			cm_AppendPacketFieldValue(1, 1, (who - cm_PacketDeltaBase + ((unsigned char*) e)[0xac] + 0x80), &add);
			cm_RequestChangeAttribute();
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			*(pos14_7f4c00*) (e + 0x60) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0x1e, 0);
			return;
		}
		((HE_ACTION_RECORD*) e)->action_state = 1;
		return;
	case 1:
		who = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
		q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_10);
		if (q == 0 || who == 0) {
			break;
		}
		r = gm_FindBuildingOwner((unsigned char*) q);
		if (r != 0 && (r[0x1b4] & 1)) {
			goto tail;
		}
		row = (BUILDING_PROTOTYPE*) lpGebaeudePROT + (unsigned char) *q;
		s = 0;
		if (row->category == 4) {
			s = gm_QueryEntities(((BUILDING_RECORD*) q)->object_list_head.s32, 1, 0, 0x60);
		}
		else if (row->category == 0x13) {
			s = gm_QueryEntities(((BUILDING_RECORD*) q)->object_list_head.s32, 1, 0, 0x145);
		}
		if (s == 0) {
			s = gm_SetupEntityQuery(q);
		}
		if (s != 0) {
			io_FormatTextBuffer(buf, 0x1bc8, ((ENTITY_SLOT*) who)->entity_index.u16, q);
			he_MessageBoxQuickjump(
				gm_EntitySlotTable[((HE_ACTION_RECORD*) e)->house].handle,
				((HE_ACTION_RECORD*) e)->f_10,
				buf,
				0,
				0x5f2,
				((BUILDING_RECORD*) q)->entity_id.s32,
				*(int*) (s + 2),
				str_empty,
				"_NACHRICHTEN_HS_81"
			);
		}
	tail:
		((void (*)(char*, int, int, int)) he_AssignActionSlot)(q, 0, ((ENTITY_SLOT*) who)->entity_index.u16, 0);
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		break;
	default:
		return;
	}
	he_FreeAction(e);
}
