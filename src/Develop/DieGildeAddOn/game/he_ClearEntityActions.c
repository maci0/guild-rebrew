/* SIZE 0x1 */
/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
struct bits {
	unsigned char a : 1;
	unsigned char b : 1;
	unsigned char rest : 6;
};

char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
char* gm_LookupEntityRecordById(int);

/* ADDRESS: GOLDDETL 0x00541ee0 */
/* ADDRESS: GOLDDE 0x005538b0 */
void he_ClearEntityActions(char* h)
{
	char* e;

	if (h == 0 || *(unsigned short*) h == 0xffff) {
		return;
	}
	for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b)) {
			if (((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
				he_AbortActionIfFlag2(e);
			}
			else if (((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
				he_AbortActionIfFlag2(e);
			}
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x6f); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b)) {
			if (((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
				he_AbortActionIfFlag2(e);
			}
			else if (((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
				he_AbortActionIfFlag2(e);
			}
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x45); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b)) {
			if (((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
				he_AbortActionIfFlag2(e);
			}
			else if (((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4)) {
				gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
				he_AbortActionIfFlag2(e);
			}
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x2c); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b)) {
			if (((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4) ||
				((HE_ACTION_RECORD*) e)->f_b4.s32 == *(int*) (h + 4) ||
				((HE_ACTION_RECORD*) e)->f_c0 == *(int*) (h + 4)) {
				cm_RequestUpdateStraftatState(
					((HE_ACTION_RECORD*) e)->f_ac.s32,
					((HE_ACTION_RECORD*) e)->f_b0,
					((HE_ACTION_RECORD*) e)->serial,
					0
				);
				he_AbortActionIfFlag2(e);
			}
			else if (((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4)) {
				he_AbortActionIfFlag2(e);
			}
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x47); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b) &&
			(((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4) ||
			 ((HE_ACTION_RECORD*) e)->f_b0 == *(int*) (h + 4))) {
			he_AbortActionIfFlag2(e);
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x5e); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b) &&
			((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
			he_AbortActionIfFlag2(e);
		}
	}
	for (e = he_StartHandlungSearch(1, 0, 0x5f); e != 0; e = he_fn_Handlung()) {
		if ((((struct bits*) (e + 0x78))->a || ((struct bits*) (e + 0x78))->b) &&
			((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (h + 4)) {
			he_AbortActionIfFlag2(e);
		}
	}
}
