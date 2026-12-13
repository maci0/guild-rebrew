#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/game_law_record.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
char* gm_LookupEntityRecordById(int a1);
int gm_ResolveEntityById(char** out, int a2, int a3, int a4);
float gm_RandomFloat01(void);
int gm_HasActiveSpecialObject(char* a1, int a2);

#pragma pack(1)
typedef struct {
	int a;
	pos14_7f4c00 pos;
	int b;
	int c;
	short d;
	char e;
	int f;
	int g;
	int h;
	int i;
} CRIME_REPORT_MSG;
#pragma pack()

/* ADDRESS: GOLDTL 0x004f4f60 */
/* ADDRESS: GOLDDE 0x004e1000 */
int gm_TryRecordCrime(int idx, int id, int actorId, int targetId, int locationId)
{
	extern int _g_current_year;
	GM_LAW_ENTRY rec;
	CRIME_REPORT_MSG msg;
	char* h1;
	int origActorId;

	float f;

	origActorId = actorId;
	if (!gm_GetLawEntry(idx, &rec)) {
		goto fail;
	}
	h1 = gm_LookupEntityRecordById(origActorId);
	gm_LookupEntityRecordById(targetId);
	gm_ResolveEntityById((char**) &actorId, 0, 0, locationId);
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
	*(int*) &msg.pos = _g_current_year;
	*(int*) ((char*) &msg.pos + 4) = *(int*) &gm_GameTimeHour;
	*(int*) ((char*) &msg.pos + 8) = *(int*) &gm_GameTimeSliceDword;
	*(short*) ((char*) &msg.pos + 12) = *(short*) &gm_GameTimeTailWord;
	msg.f = id;
	msg.e = rec.id;
	msg.b = targetId;
	msg.c = origActorId;
	msg.d = (short) rec.initial_count;
	msg.h = 1;
	msg.g = locationId;
	return cm_SendAddStraftat(&msg);
fail:
	return -1;
}
