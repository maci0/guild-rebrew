#include "Develop/client_types.h"




#include "Develop/DieGildeAddOn/command/cm_crime_report.h"
int __cdecl gm_GetLawEntry(int idx, void* dst);
char* __cdecl gm_LookupEntityRecordById(int a1);
int __cdecl gm_ResolveEntityById(char** out, int a2, int a3, int a4);
float __cdecl gm_CalcCrimeReportChance(unsigned short* key);
double __cdecl gm_RandomFloat01(void);
int __cdecl gm_HasActiveSpecialObject(char* a1, int a2);
int __cdecl cm_SendAddStraftat(void* a1);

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

/* Inferred name; native Gold crime-report submission. */
/* ADDRESS: GOLD 0x004f2e30 */
int __cdecl gm_SubmitCrimeReport(int idx, int id, int actorId, int targetId, int locationId)
{
	char rec[36];
	CM_CRIME_REPORT* rec_record = (CM_CRIME_REPORT*) rec;
	CRIME_REPORT_MSG msg;
	char* h1;
	int origActorId;

	float f;


	if (!gm_GetLawEntry(idx, rec)) {
		goto fail;
	}
	origActorId = actorId;
	h1 = gm_LookupEntityRecordById(origActorId);
	gm_LookupEntityRecordById(targetId);
	gm_ResolveEntityById((char**)&actorId, 0, 0, locationId);
	switch ((unsigned char) rec_record->f_14) {
	case 1:
		if (rec_record->f_18 != id) {
			goto fail;
		}
		break;
	case 2:
		if (rec_record->f_18 == id) {
			goto fail;
		}
		break;
	case 6:
		if (rec_record->f_18 > id) {
			goto fail;
		}
		break;
	case 5:
		if (rec_record->f_18 >= id) {
			goto fail;
		}
		break;
	case 4:
		if (rec_record->f_18 < id) {
			goto fail;
		}
		break;
	case 3:
		if (rec_record->f_18 <= id) {
			goto fail;
		}
		break;
	case 7:
		if (rec_record->f_18 == id || rec_record->f_18 == 2) {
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
	msg.pos = *(pos14_7f4c00*)0x770ae0;
	msg.f = id;
	msg.e = rec[0];
	msg.b = targetId;
	msg.c = origActorId;
	msg.d = rec_record->f_10;
	msg.h = 1;
	msg.g = locationId;
	return cm_SendAddStraftat(&msg);
fail:
	return -1;
}
