#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/DieGildeAddOn/game/he_message_envelope.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_EntityIdField[];
extern char gm_EntitySlotTable[];

char* he_StartHandlungSearch(int, int, int, int, int);
char* he_fn_Handlung(void);
char* gm_FindBuildingPrimarySlot(unsigned char*);
char* gm_QueryEntities(int, int, int, ...);
#include "Develop/DieGildeAddOn/game/he_action.h"
void cm_SendCopyEntityData(char*);

/* Entity slot (0x21c bytes), the fields the worker scans read. */
typedef struct {
	unsigned short id; /* +0x000, 0xffff = free slot */
	char pad_2[2];
	int handle; /* +0x004 */
	char pad_8[0x15d];
	char active; /* +0x165 */
	char pad_166[6];
	int home; /* +0x16c */
	char pad_170[0xc];
	int busy; /* +0x17c */
	char pad_180[4];
	int place; /* +0x184 */
	char pad_188[0x94];
} MEISTER_WORKER;

#define WORKERS ((MEISTER_WORKER*) gm_EntitySlotTable)

/* Message layout (0xf8 bytes).  The type byte at +4 selects the payload:
   +8/+0xc entity ids, +0x10 selection counter, +0x28..+0x36 stamp, +0x38
   entity id list, +0x58 count/length, +0x5a..+0x6c per-type fields. */
typedef struct {
	char pad_0[4];
	char kind; /* +0x04 */
	char pad_5[3];
	int f_8;
	int f_c;
	int target_count; /* +0x10 */
	int f_14;
	char pad_18[0x10];
	pos14_7f4c00 when; /* +0x28 */
	char f_36;
	char pad_37;
	int targets[8]; /* +0x38 */
	union {         /* +0x58 */
		int i;
		short s;
		char c;
		struct {
			short lo;
			short hi;
		} w;
	} f_58;
	int f_5c;
	int f_60;
	int f_64;
	int f_68;
	int f_6c;
	char pad_70[0x88];
} MEISTER_MESSAGE;

/* ADDRESS: GOLDTL 0x00487f90 */
/* ADDRESS: GOLDDETL 0x00476e60 */
/* ADDRESS: GOLDDE 0x004889f0 */
void ai_DispatchMeisterAction(int* actionCtx_)
{
	int* actionCtx = actionCtx_;
	char* rec;
	char* free_rec;
	int n;
	int base;
	int k;
	int v;
	int w;
	int extra;

	if (actionCtx[0] == 0x28) {
		base = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x71);
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] % actionCtx[5];
			extra = actionCtx[6] / actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5];
			extra = actionCtx[8];
		}
		n += extra;
		for (rec = he_StartHandlungSearch(2, 0, 0x28, 3, *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1)); rec != 0;
			 rec = he_fn_Handlung()) {
			v = (int) plt_FindRecordById((char*) base, *(int*) (rec + 0xb8));
			if (v != 0 && *(unsigned short*) (v + 0xa) == *(int*) actionCtx[2]) {
				n--;
			}
		}
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0 && WORKERS[w].place != 0 &&
				*(int*) (WORKERS[w].place + 0x2c) == *(int*) (WORKERS[w].home + 1)) {
				MEISTER_MESSAGE m;

				free_rec = 0;
				for (k = 0; free_rec == 0 && k < 0x40; k++) {
					if (*((char*) base + k * 0x18 + 0xd) > 1 && *(int*) ((char*) base + k * 0x18 + 0x10) == -1) {
						free_rec = (char*) base + k * 0x18;
					}
				}
				if (free_rec == 0) {
					return;
				}
				memset(&m, 0, sizeof(m));
				m.kind = actionCtx[0];
				m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
				m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
				m.target_count = 1;
				m.f_14 = 0;
				m.when = gm_GameTime;
				m.f_36 = 1;
				m.f_64 = *(int*) free_rec;
				m.f_58.i = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
				m.f_5c = WORKERS[w].handle;
				cm_SendCopyEntityData((char*) &m);
				actionCtx[8]++;
			}
		}
		actionCtx[7]++;
		return;
	}
	if (actionCtx[0] == 0x14) {
		MEISTER_MESSAGE m;

		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
			n = n + actionCtx[6] % actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		memset(&m, 0, sizeof(m));
		m.kind = actionCtx[0];
		m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
		m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		m.target_count = 0;
		m.f_14 = 0;
		m.when = gm_GameTime;
		m.f_36 = 1;
		m.f_58.w.hi = *(short*) actionCtx[2];
		m.f_5c = *(int*) (gm_FindBuildingPrimarySlot((unsigned char*) *(int*) (actionCtx[1] + 0x16c)) + 2);
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0 && WORKERS[w].place != 0 &&
				*(int*) (WORKERS[w].place + 0x2c) == *(int*) (WORKERS[w].home + 1)) {
				m.targets[m.target_count++] = WORKERS[w].handle;
				actionCtx[8]++;
			}
		}
		m.f_58.c = m.target_count;
		if (m.target_count == 0) {
			actionCtx[7]++;
			return;
		}
		if (m.f_58.w.hi == 0) {
			actionCtx[7]++;
			return;
		}
		cm_SendCopyEntityData((char*) &m);
		actionCtx[7]++;
		return;
	}
	if (actionCtx[0] == 0x15) {
		MEISTER_MESSAGE m;

		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] % actionCtx[5] + actionCtx[6] / actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		rec = gm_QueryEntities(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 2, 6, 0, 0xdd);
		memset(&m, 0, sizeof(m));
		m.kind = actionCtx[0];
		m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
		m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		m.target_count = 0;
		m.f_14 = 0;
		m.when = gm_GameTime;
		m.f_36 = 1;
		m.f_58.w.hi = *(short*) actionCtx[2];
		if (rec != 0) {
			m.f_60 = *(int*) (rec + 2);
		}
		else {
			rec = gm_FindBuildingPrimarySlot((unsigned char*) *(int*) (actionCtx[1] + 0x16c));
			if (rec != 0) {
				m.f_60 = *(int*) (rec + 2);
			}
			else {
				m.f_60 = -1;
			}
		}
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0 && WORKERS[w].place != 0 &&
				*(int*) (WORKERS[w].place + 0x2c) == *(int*) (WORKERS[w].home + 1)) {
				m.targets[m.target_count++] = WORKERS[w].handle;
				actionCtx[8]++;
			}
		}
		m.f_58.c = m.target_count;
		if (m.target_count != 0 && m.f_58.w.hi != 0) {
			cm_SendCopyEntityData((char*) &m);
		}
		actionCtx[7]++;
		return;
	}
	if (actionCtx[0] == 0x8c) {
		MEISTER_MESSAGE m;

		rec = gm_QueryEntities(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 1, 0, 0xfd);
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] % actionCtx[5] + actionCtx[6] / actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		memset(&m, 0, sizeof(m));
		m.kind = actionCtx[0];
		m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
		m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		m.target_count = 0;
		m.f_14 = 0;
		m.when = gm_GameTime;
		m.f_36 = 1;
		m.f_58.s = *(short*) actionCtx[2];
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0 && WORKERS[w].place != 0 &&
				*(int*) (WORKERS[w].place + 0x2c) == *(int*) (WORKERS[w].home + 1)) {
				m.targets[m.target_count++] = WORKERS[w].handle;
				actionCtx[8]++;
			}
		}
		if (m.target_count == 0) {
			actionCtx[7]++;
			return;
		}
		if (m.f_58.s == 0) {
			actionCtx[7]++;
			return;
		}
		cm_SendCopyEntityData((char*) &m);
		actionCtx[7]++;
		return;
	}
	rec = he_StartHandlungSearch(2, 0, actionCtx[0], 3, *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1));
	while (rec != 0) {
		if ((actionCtx[0] == 4 && *(unsigned short*) (rec + 0xac) == *(int*) actionCtx[2]) ||
			(actionCtx[0] == 8 && *(unsigned short*) (rec + 0xac) == *(int*) actionCtx[2]) ||
			(actionCtx[0] == 3 && *(unsigned short*) (rec + 0xac) == *(int*) actionCtx[2])) {
			break;
		}
		rec = he_fn_Handlung();
	}
	if (rec == 0) {
		MEISTER_MESSAGE m;

		memset(&m, 0, sizeof(m));
		m.kind = actionCtx[0];
		m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
		m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		m.target_count = 0;
		m.f_14 = 0;
		m.when = gm_GameTime;
		m.f_36 = 1;
		if (actionCtx[0] == 4) {
			m.f_58.s = *(short*) actionCtx[2];
			m.f_5c = -1;
			m.f_68 = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			m.f_6c = *(int*) (actionCtx[3] + 2);
		}
		if (actionCtx[0] == 8) {
			m.f_58.s = *(short*) actionCtx[2];
			m.f_5c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			m.f_60 = *(int*) (actionCtx[4] + 2);
		}
		if (actionCtx[0] == 3) {
			m.f_58.s = *(short*) actionCtx[2];
			m.f_64 = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			m.f_6c = *(int*) (actionCtx[3] + 2);
			m.f_68 = *(int*) (actionCtx[4] + 2);
		}
		cm_SendCopyEntityData((char*) &m);
	}
	else {
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] / actionCtx[5] + actionCtx[6] % actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		v = 0;
		if (actionCtx[0] == 8 || actionCtx[0] == 3) {
			v = (int) gm_QueryEntities(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 1, 0, 0x37);
		}
		else if (actionCtx[0] == 4) {
			v = (int) gm_FindBuildingPrimarySlot((unsigned char*) *(int*) (actionCtx[1] + 0x16c));
		}
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0) {
				((void (*)(int, int, unsigned int, int))
					 he_AssignActionSlot)(*(int*) (actionCtx[1] + 0x16c), v, WORKERS[w].id, (int) rec);
				actionCtx[8]++;
			}
		}
	}
	actionCtx[7]++;
}
