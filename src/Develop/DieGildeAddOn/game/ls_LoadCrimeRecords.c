void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

typedef struct {
	int id;
	char pad4[0x20];
} CRIME_SLOT_STUB;
/* SIZE 0x24 */

#pragma pack(push, 1)
typedef struct {
	int id;
	char timestamp[0xe];
	int owner_id;
	int target_id;
	short count;
	char kind;
	int reported_value;
	int location_entity_id;
	int state;
	char random_seed[4];
} CRIME_RECORD;
/* SIZE 0x2d */
#pragma pack(pop)

typedef struct {
	int owner_entity_id;
	int crime_record_id;
} CRIME_PAIR;

#include "Develop/client_types.h"
extern Slot_68ff80 g_68ff80[29];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern Rec2d_9a3800 cm_CrimeRecords[512];
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];

#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x004f2b30 */
/* ADDRESS: GOLDTL 0x004f4c40 */
/* ADDRESS: GOLDDETL 0x004e0d00 */
/* ADDRESS: GOLDDE 0x004f2b30 */
int ls_LoadCrimeRecords(void* stream)
{
	int saveFormatVersion;
	unsigned int activeCrimeCount;
	unsigned int evidenceLinkCount;
	int entryIndex;

	activeCrimeCount = 0x80;
	evidenceLinkCount = 0x200;
	if (stream == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&saveFormatVersion, 4, 1, stream) == 0) {
		return 0;
	}
	if (saveFormatVersion != 0x1d) {
		return 0;
	}
	for (entryIndex = 0; entryIndex < 0x1d; entryIndex++) {
		if (ls_ReadVfsDataChecked(&((CRIME_SLOT_STUB*) g_68ff80)[entryIndex].id, 4, 1, stream) == 0) {
			return 0;
		}
	}
	if (ls_ReadVfsDataChecked(&cm_LastCrimeId, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_SaveVersion >= 0x10041) {
		if (ls_ReadVfsDataChecked(&activeCrimeCount, 4, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&evidenceLinkCount, 4, 1, stream) == 0) {
			return 0;
		}
	}
	for (entryIndex = 0; (unsigned int) entryIndex < activeCrimeCount; entryIndex++) {
		if (ls_ReadVfsDataChecked(&((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].id, 4, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].timestamp, 0xe, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].owner_id, 4, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].target_id, 4, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].count, 2, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].kind, 1, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].reported_value, 4, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].location_entity_id, 4, 1, stream) ==
			0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].state, 4, 1, stream) == 0) {
			return 0;
		}
	}
	for (; entryIndex < 0x200; entryIndex++) {
		((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].id = -1;
		((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].owner_id = -1;
		((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].target_id = -1;
		((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].count = 0;
		((CRIME_RECORD*) cm_CrimeRecords)[entryIndex].state = 0;
	}
	memset(((CRIME_PAIR*) cm_CrimeEvidenceLinks), 0xff, 0x800 * sizeof(CRIME_PAIR));
	for (entryIndex = 0; (unsigned int) entryIndex < evidenceLinkCount; entryIndex++) {
		if (ls_ReadVfsDataChecked(&((CRIME_PAIR*) cm_CrimeEvidenceLinks)[entryIndex].owner_entity_id, 4, 1, stream) ==
			0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&((CRIME_PAIR*) cm_CrimeEvidenceLinks)[entryIndex].crime_record_id, 4, 1, stream) ==
			0) {
			return 0;
		}
	}
	return 1;
}
#if defined(REBREW_GOLD)
unsigned char _dpad_91f6e0[32];
#elif defined(REBREW_GOLDDETL)
unsigned char _dpad_94b8a0[32];
#endif
