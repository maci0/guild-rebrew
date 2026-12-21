#include "Develop/DieGildeAddOn/game/event_deal.h"
unsigned int vfs_fwrite(void* data, int size, int count, void* stream);

#pragma pack(1)
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_ap_event.h"
#pragma pack()

/* ADDRESS: GOLDTL 0x00520d90 */
/* ADDRESS: GOLDDETL 0x0050a060 */
/* ADDRESS: GOLDDE 0x0051bdc0 */
int he_SaveEvents(void* stream)
{
	int record_count;
	int i;
	int actor_index;

	record_count = 0;
	for (i = 0; i < 1024; i++) {
		if (he_ActionSlots[i].kind != 0) {
			record_count++;
		}
	}
	if (vfs_fwrite(&record_count, 4, 1, stream) <= 0) {
		return 0;
	}
	i = 0xa0;
	if (vfs_fwrite(&i, 4, 1, stream) <= 0) {
		return 0;
	}
	for (i = 0; i < 1024; i++) {
		if (he_ActionSlots[i].kind != 0) {
			HE_ACTION* action = &he_ActionSlots[i];
			if (vfs_fwrite(&action->kind, 1, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->serial, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->house, 2, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->owner, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->unk_10, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(action->request_params, 0x30, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(action->position, 0xe, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(action->due_time, 0xe, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(action->unk_60, 0xe, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->action_state, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->flags, 1, 1, stream) <= 0) {
				return 0;
			}
			for (actor_index = 0; actor_index < 8; actor_index++) {
				if (vfs_fwrite(&action->actor_entity_ids[actor_index], 4, 1, stream) <= 0) {
					return 0;
				}
			}
			if (action->data != 0 && action->data_size != 0) {
				if (vfs_fwrite(&action->data_size, 4, 1, stream) <= 0) {
					return 0;
				}
				if (vfs_fwrite(action->data, action->data_size, 1, stream) <= 0) {
					return 0;
				}
			}
			else {
				int empty_data_size = 0;
				if (vfs_fwrite(&empty_data_size, 4, 1, stream) <= 0) {
					return 0;
				}
			}
			if (vfs_fwrite(action->request_payload, 0xa0, 1, stream) <= 0) {
				return 0;
			}
		}
	}
	record_count = 0;
	for (i = 0; i < 256; i++) {
		if (he_EventDeals[i].id != 0) {
			record_count++;
		}
	}
	if (vfs_fwrite(&record_count, 4, 1, stream) <= 0) {
		return 0;
	}
	for (i = 0; i < 256; i++) {
		if (he_EventDeals[i].id == 0) {
			continue;
		}
		if (vfs_fwrite((void*) (he_EventDeals[i].id + 4), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_EventDeals[i].state, 1, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_EventDeals[i].has_amount, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_EventDeals[i].owner, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_EventDeals[i].amount, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_EventDeals[i].pos, 0xe, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(he_EventDeals[i].name, 0x80, 1, stream) <= 0) {
			return 0;
		}
	}
	record_count = 0;
	for (i = 0; i < 256; i++) {
		if (he_ApEvents[i].health_delta != 0 || he_ApEvents[i].currency_delta != 0 || he_ApEvents[i].name[0] != 0) {
			record_count++;
		}
	}
	if (vfs_fwrite(&record_count, 4, 1, stream) <= 0) {
		return 0;
	}
	for (i = 0; i < 256; i++) {
		if (he_ApEvents[i].health_delta == 0 && he_ApEvents[i].currency_delta == 0 && he_ApEvents[i].name[0] == 0) {
			continue;
		}
		if (vfs_fwrite(&he_ApEvents[i].lifetime, 1, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_ApEvents[i].subject_slot_index, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_ApEvents[i].health_delta, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_ApEvents[i].currency_delta, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(he_ApEvents[i].name, 0x40, 1, stream) <= 0) {
			return 0;
		}
	}
	return 1;
}
unsigned char _dpad_7d1d80[672];
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_7d2020[41984];
unsigned char _dpad_7dc440[1696];
unsigned char _dpad_7dcae0[21648];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7d2420[7536];
unsigned char _dpad_7d4194[33420];
unsigned char _dpad_7dc444[668];
unsigned char _dpad_7dc7e0[768];
unsigned char _dpad_7dcee0[19456];
unsigned char _dpad_7e1ae1[255];
unsigned char _dpad_7e1be1[287];
unsigned char _dpad_7e1d02[62];
unsigned char _dpad_7e1d44[28];
unsigned char _dpad_7e1f64[12];
#endif
