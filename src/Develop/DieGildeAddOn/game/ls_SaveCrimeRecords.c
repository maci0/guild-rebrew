#pragma pack(1)
/* SIZE 0x2d */
typedef struct {
	int id;
	char timestamp[0xe];
	int owner_id;
	int target_id;
	short count;
	unsigned char kind;
	int reported_value;
	int location_entity_id;
	int state;
	char random_seed[4];
} SAVED_CRIME_RECORD;
#pragma pack()

/* SIZE 0x8 */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/client_types.h"
typedef struct {
	int owner_entity_id;
	int crime_record_id;
} CRIME_EVIDENCE_LINK_RECORD;

/* SIZE 0x24 */
typedef Slot_68ff80 Slot;

extern Slot_68ff80 g_68ff80[29];
extern Rec2d_9a3800 cm_CrimeRecords[512];
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];

int vfs_fwrite(void*, int, int, int);

/* ADDRESS: GOLDDETL 0x004e0aa0 */
/* ADDRESS: GOLD 0x004f28d0 */
/* ADDRESS: GOLDDE 0x004f28d0 */
int ls_SaveCrimeRecords(int fp)
{
	int n1;
	int n2;
	int ver;
	int i;

	ver = 0x1d;
	n1 = 0;
	n2 = 0;
	if (fp == 0) {
		return 0;
	}
	if (vfs_fwrite(&ver, 4, 1, fp) == 0) {
		return 0;
	}
	for (i = 0; i < 29; i++) {
		if (vfs_fwrite(&g_68ff80[i].v, 4, 1, fp) == 0) {
			return 0;
		}
	}
	if (vfs_fwrite(&cm_LastCrimeId, 4, 1, fp) == -1) {
		return 0;
	}
	for (i = 0; i < 512; i++) {
		if (((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].id != -1) {
			n1++;
		}
	}
	for (i = 0; i < 0x800; i++) {
		if (((CRIME_EVIDENCE_LINK_RECORD*) cm_CrimeEvidenceLinks)[i].owner_entity_id != -1 &&
			((CRIME_EVIDENCE_LINK_RECORD*) cm_CrimeEvidenceLinks)[i].crime_record_id != -1) {
			n2++;
		}
	}
	if (vfs_fwrite(&n1, 4, 1, fp) == -1) {
		return 0;
	}
	if (vfs_fwrite(&n2, 4, 1, fp) == -1) {
		return 0;
	}
	for (i = 0; i < 512; i++) {
		if (((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].id != -1) {
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].id, 4, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].timestamp, 0xe, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].owner_id, 4, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].target_id, 4, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].count, 2, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].kind, 1, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].reported_value, 4, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].location_entity_id, 4, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((SAVED_CRIME_RECORD*) cm_CrimeRecords)[i].state, 4, 1, fp) == -1) {
				return 0;
			}
		}
	}
	for (i = 0; i < 0x800; i++) {
		if (((CRIME_EVIDENCE_LINK_RECORD*) cm_CrimeEvidenceLinks)[i].owner_entity_id != -1 &&
			((CRIME_EVIDENCE_LINK_RECORD*) cm_CrimeEvidenceLinks)[i].crime_record_id != -1) {
			if (vfs_fwrite(&((CRIME_EVIDENCE_LINK_RECORD*) cm_CrimeEvidenceLinks)[i].owner_entity_id, 4, 1, fp) == -1) {
				return 0;
			}
			if (vfs_fwrite(&((CRIME_EVIDENCE_LINK_RECORD*) cm_CrimeEvidenceLinks)[i].crime_record_id, 4, 1, fp) == -1) {
				return 0;
			}
		}
	}
	return 1;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_99f5e0[544];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_99f5f0[20];
unsigned char _dpad_99f608[24];
unsigned char _dpad_99f688[24];
unsigned char _dpad_99f6a4[60];
unsigned char _dpad_99f6e4[64];
unsigned char _dpad_99f728[64];
unsigned char _dpad_99f76c[64];
unsigned char _dpad_99f7b0[64];
unsigned char _dpad_99f7f4[12];
#endif
