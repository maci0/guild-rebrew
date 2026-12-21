unsigned short* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
unsigned short gm_RandomMod(int n);
#include "Develop/DieGildeAddOn/game/trial_event_view.h"

/* ADDRESS: GOLDTL 0x00493800 */
/* ADDRESS: GOLDDETL 0x00482650 */
/* ADDRESS: GOLDDE 0x004941e0 */
int ai_ShouldSpareTrialTorture(TRIAL_EVENT_VIEW* trial)
{
	TRIAL_EVENT_VIEW* event;
	unsigned short* torturerRecord;
	unsigned short* accusedRecord;
	unsigned short* accuserRecord;
	float accusedFavor;
	float accuserFavor;

	event = (TRIAL_EVENT_VIEW*) trial;
	torturerRecord = gm_LookupEntityRecordById(event->torturer_id);
	if (!torturerRecord) {
		return 1;
	}
	accusedRecord = gm_LookupEntityRecordById(event->accused_id);
	accuserRecord = gm_LookupEntityRecordById(event->accuser_id);
	accusedFavor = gm_CalcEntityFavor(*accusedRecord, *torturerRecord, 1);
	accuserFavor = gm_CalcEntityFavor(*accuserRecord, *torturerRecord, 1);
	if (accusedFavor - accuserFavor > 20.0f) {
		return 1;
	}
	if (accuserFavor - accusedFavor > 20.0f) {
		return 0;
	}
	return gm_RandomMod(2);
}
