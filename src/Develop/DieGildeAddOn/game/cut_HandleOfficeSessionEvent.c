#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char str_empty[];
int sprintf(char* buf, const char* fmt, ...);

char* gm_LookupEntityRecordById(int a1);
int amt_IsNextOfficeStep(char* entity, int role);
int ai_CompareOfficeCandidates(
	unsigned short* subjectEntity,
	unsigned short* candidateA,
	unsigned short* candidateB,
	int* comparisonOut
);
int ai_SelectOfficeCandidate(char officeKey, unsigned short* referenceId, int* candidateIds, int* unusedOut);

/* ADDRESS: GOLDTL 0x004dc6e0 */
/* ADDRESS: GOLD 0x004dae90 */
/* ADDRESS: GOLDDETL 0x004c91b0 */
/* ADDRESS: GOLDDE 0x004dae90 */
void cut_HandleOfficeSessionEvent(char* obj, int* request)
{
	char* entity;
	char* firstEntity;
	char* secondEntity;
	int tmp;
	int r;

	*(int*) (obj + 0x94) = -1;
	*(int*) (obj + 0x98) = -1;
	if (*(int*) (obj + 0x9c) != 0) {
		return;
	}
	entity = gm_LookupEntityRecordById(*(int*) (obj + 0x10));
	if (entity == 0) {
		return;
	}
	if (entity[0x166] == 0) {
		return;
	}
	if (((ENTITY_SLOT*) entity)->f_1b1.u8 > 0) {
		return;
	}
	if (request[0] == 1) {
		firstEntity = gm_LookupEntityRecordById(request[3]);
		secondEntity = gm_LookupEntityRecordById(request[4]);
		if (firstEntity == 0 || secondEntity == 0) {
			return;
		}
		r = ai_CompareOfficeCandidates(
			(unsigned short*) entity,
			(unsigned short*) firstEntity,
			(unsigned short*) secondEntity,
			&tmp
		);
		*(int*) (obj + 0x98) = tmp;
		*(int*) (obj + 0x94) = r;
		obj += 0x14;
		sprintf(obj, str_empty);
		return;
	}
	if (request[0] == 2) {
		r = amt_IsNextOfficeStep(entity, request[2]);
		if (r == 0) {
			return;
		}
		r = ai_SelectOfficeCandidate(*(char*) (request + 1), (unsigned short*) entity, request + 3, &tmp);
		*(int*) (obj + 0x98) = tmp;
		*(int*) (obj + 0x94) = r;
		obj += 0x14;
		sprintf(obj, str_empty);
		return;
	}
}
