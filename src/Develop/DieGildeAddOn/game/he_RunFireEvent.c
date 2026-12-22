/* Native Gold fire-event sound operands at 0x005647b9/0x00564a6d. */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern char str_Brand_Beginn[13];
extern char str_Brand_Ende[11];

#include "Develop/client_types.h"

#include <math.h>

extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_EntityIdField[];

int* d3snd_QueueSound(int, int, char*, int, int);
char* gm_StartFilteredEntitySearch(int, int, int);
void d3_TransformPoint(char*, char*, float*);
char* he_fn_Handlung(void);
char* he_StartHandlungSearch(int, ...);
int he_FreeAction(char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void cm_SendCopyEntityData(char*);

/* ADDRESS: GOLDTL 0x0056caf0 */
/* ADDRESS: GOLDDETL 0x00552af0 */
/* Five-state job machine. State 0 queues the search request, state 1 picks
 * the nearest of the sixteen stored entity ids and stores it as the new
 * target, state 2 drops that target and reports the removal, state 3
 * re-resolves an existing target and copies its clock position. States -2
 * and -1 share the release body. */
/* ADDRESS: GOLDDE 0x005644e0 */
void he_RunFireEvent(char* a0)
{
	int zero;
	float best;
	BUILDING_RECORD* found;
	int i;
	int n;
	float p1[4];
	float p2[4];
	float d;
	float dx;
	float dy;
	float dz;
	char* rec;
	BUILDING_RECORD* cand;
	char* e;
	int hi;

	zero = 0;
	found = (BUILDING_RECORD*) zero;
	best = 1.0e8f;
	n = 0;
	switch (((HE_ACTION_RECORD*) a0)->action_state) {
	case 0:
		d3snd_QueueSound(-8, zero, str_Brand_Beginn, -1, 100);
		((HE_ACTION_RECORD*) a0)->action_state += 1;
		return;
	case 1:
		rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) a0)->f_ec);
		for (i = 0x10, e = a0 + 0xac; i != 0; i--, e += 4) {
			if (rec == 0) {
				continue;
			}
			if (*(int*) e == -1) {
				continue;
			}
			if (*(int*) e == *(int*) (rec + 1)) {
				continue;
			}
			cand = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) e);
			if (cand == 0) {
				continue;
			}
			d3_TransformPoint((char*) *(int*) (rec + 0x61), (char*) (*(int*) (rec + 0x61) + 0x4c), p1);
			d3_TransformPoint((char*) cand->scene_object.s32, (char*) (cand->scene_object.s32 + 0x4c), p2);
			dx = p1[0] - p2[0];
			dy = p1[1] - p2[1];
			dz = p1[2] - p2[2];
			d = sqrt(dz * dz + dy * dy + dx * dx);
			if (d < best) {
				best = d;
				found = cand;
			}
		}
		if (found != 0) {
			((HE_ACTION_RECORD*) a0)->f_ec = found->entity_id.s32;
		}
		else {
			((HE_ACTION_RECORD*) a0)->f_ec = -1;
		}
		*(pos14_7f4c00*) (a0 + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) a0)->action_state += 1;
		return;
	case 2:
		if (((HE_ACTION_RECORD*) a0)->f_ec != -1) {
			rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) a0)->f_ec);
			n = zero;
			if (rec != (char*) zero) {
				e = a0 + 0xac;
				while (1) {
					if (n >= 0x10) {
						break;
					}
					if (*(int*) e == *(int*) (rec + 1)) {
						struct {
							int f_0;
							char type;
							char pad_5[3];
							int sender;
							int recipient;
							char pad_10[0x18];
							pos14_7f4c00 when; /* +0x028 */
							char mode;         /* +0x036 */
							char pad_37[0x21];
							int target; /* +0x058 */
							int f_5c;
							char pad_60[0x44];
							int f_a4;
							char pad_a8[0x8];
							char f_b0;
							char pad_b1[0x47];
						} m; /* 0xf8 */

						*(int*) e = -1;
						hi =((HE_ACTION_RECORD*) a0)->house;
						m.type = 0x4f;
						m.sender = *(int*) (gm_EntityIdField + hi * 0x21c);
						hi = *(int*) (rec + 1);
						m.recipient = hi;
						m.when = gm_GameTime;
						m.mode = 2;
						m.target = hi;
						m.f_5c = 0x19;
						m.f_b0 = 1;
						m.f_a4 = ((HE_ACTION_RECORD*) a0)->serial;
						cm_SendCopyEntityData((char*) &m);
					}
					n++;
					e += 4;
				}
			}
			*(pos14_7f4c00*) (a0 + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (a0 + 0x52), zero, 10, zero);
			((HE_ACTION_RECORD*) a0)->action_state = 1;
			return;
		}
		((HE_ACTION_RECORD*) a0)->action_state += 1;
		return;
	case 3:
		rec = he_StartHandlungSearch(1, zero, 0x4f);
		if (rec != (char*) zero) {
			do {
				if (*(int*) (rec + 0xf8) == ((HE_ACTION_RECORD*) a0)->serial) {
					break;
				}
				rec = he_fn_Handlung();
			} while (rec != (char*) zero);
		}
		if (rec == (char*) zero) {
			d3snd_QueueSound(-8, zero, str_Brand_Ende, -1, 100);
			he_FreeAction(a0);
			return;
		}
		*(pos14_7f4c00*) (a0 + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (a0 + 0x52), zero, 10, zero);
		return;
	case -2:
	case -1:
		he_FreeAction(a0);
		return;
	}
}
