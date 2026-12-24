#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;

char* gm_LookupEntityRecordById(int a1);
int gm_ResolveEntityById(char** out, int existing, int static_ptr, int entity_id);
float gm_RandomFloat01(void);
int gm_HasActiveSpecialObject(char* entity, int objId);

typedef struct {
	int a;
	pos14_7f4c00 timestamp;
	char b[4];
	char c[4];
	char d[2];
	char e;
	char reported_value[4];
	char location_entity_id[4];
	char h[4];
	char i[4];
} CRIME_REPORT_MSG;

/* Inferred name. */
/* ADDRESS: GOLDTL 0x004f4f60 */
/* ADDRESS: GOLDDETL 0x004e1000 */
/* ADDRESS: GOLD 0x004f2e30 */
/* ADDRESS: GOLDDE 0x004f2e30 */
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
	if (gm_RandomFloat01() < f) {
		goto fail;
	}
	if (gm_HasActiveSpecialObject(h1, 0x22a) != 0) {
		if (gm_RandomFloat01() > 0.5) {
			goto fail;
		}
	}
	msg.timestamp = gm_GameTime;
	*(int*) msg.reported_value = id;
	msg.e = rec.id;
	*(int*) msg.b = targetId;
	*(int*) msg.c = actorId;
	*(short*) msg.d = (short) rec.initial_count;
	*(int*) msg.h = 1;
	*(int*) msg.location_entity_id = locationId;
	return cm_SendAddStraftat(&msg);
fail:
	return -1;
}
