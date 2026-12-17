#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
char* gm_LookupEntityRecordById(int a1);
int gm_ResolveEntityById(char** out, int existing, int static_ptr, int entity_id);
float gm_RandomFloat01(void);
int gm_HasActiveSpecialObject(char* entity, int objId);

#pragma pack(1)
typedef struct {
	int a;
	pos14_7f4c00 timestamp;
	int b;
	int c;
	short d;
	char e;
	int reported_value;
	int location_entity_id;
	int h;
	int i;
} CRIME_REPORT_MSG;
#pragma pack()
/* ADDRESS: GOLDTL 0x004f4f60 */
/* ADDRESS: GOLDDETL 0x004e1000 */
int gm_TryRecordCrime(int idx, int id, int actorId, int targetId, int locationId)
{
	GM_LAW_ENTRY rec;
	CRIME_REPORT_MSG msg;
	char* h1;
	float f;

	if (!gm_GetLawEntry(idx, &rec)) {
		goto fail;
	}
	h1 = gm_LookupEntityRecordById(actorId);
	gm_LookupEntityRecordById(targetId);
	{
		char* ent;
		gm_ResolveEntityById(&ent, 0, 0, locationId);
	}
	switch (rec.comparison) {
	case 1:
		if (rec.value != id) {
			goto fail;
		}
		break;
	case 2:
		if (rec.value == id) {
			goto fail;
		}
		break;
	case 6:
		if (rec.value > id) {
			goto fail;
		}
		break;
	case 5:
		if (rec.value >= id) {
			goto fail;
		}
		break;
	case 4:
		if (rec.value < id) {
			goto fail;
		}
		break;
	case 3:
		if (rec.value <= id) {
			goto fail;
		}
		break;
	case 7:
		if (rec.value == id || rec.value == 2) {
			goto fail;
		}
		break;
	default:
		goto fail;
	}
	f = gm_CalcCrimeReportChance((unsigned short*) h1);
	if (f > gm_RandomFloat01()) {
		goto fail;
	}
	if (gm_HasActiveSpecialObject(h1, 0x22a) != 0) {
		if (gm_RandomFloat01() > 0.5) {
			goto fail;
		}
	}
	*(int*) &msg.timestamp = *(int*) &gm_GameTime;
	*(((int*) &msg.timestamp) + 1) = *(int*) &gm_GameTimeHour;
	*(((int*) &msg.timestamp) + 2) = *(int*) &gm_GameTimeSliceDword;
	*(short*) (((int*) &msg.timestamp) + 3) = *(short*) &gm_GameTimeTailWord;
	msg.reported_value = id;
	msg.e = rec.id;
	msg.b = targetId;
	msg.c = actorId;
	msg.d = (short) rec.initial_count;
	msg.h = 1;
	msg.location_entity_id = locationId;
	return cm_SendAddStraftat(&msg);
fail:
	return -1;
}
