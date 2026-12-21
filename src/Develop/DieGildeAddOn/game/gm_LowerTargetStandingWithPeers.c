/* Pick three free building sites around the selected plot and place the
 * scene objects there. */

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern __int64 gm_TargetPersonTypeMask;
extern int gm_TargetPersonFilter;
char* gm_LookupEntityRecordById(int);
int io_FormatTextBuffer(char*, int, ...);
int d2_OpenTargetPicker(int*, char*, int, int);
int gm_HasActiveSpecialObject(void*, int);
unsigned int gm_RandomMod(int);
void cm_RequestCopyEntityData(int, int, int, int);
void he_PostEntityMessage(int, int, char*, int, int, char*);
int gm_LookupSpecialObjectRecord(int, char*);

/* ADDRESS: GOLDTL 0x005dd5a0 */
/* ADDRESS: GOLDDETL 0x005beb40 */
/* ADDRESS: GOLDDE 0x005d0f20 */
unsigned int gm_LowerTargetStandingWithPeers(ENTITY_RECORD_VIEW* actor, unsigned int* request)
{
	char pickerTitle[256];
	char messageText[2048];
	unsigned int query[20];
	ENTITY_RECORD_VIEW* peers[3];
	char itemSlot[4];
	int remaining;
	int zeroFlag;
	int remainingSecond;
	int targetIndexSecond;
	int targetIndexThird;
	int remainingThird;
	ENTITY_RECORD_VIEW* target;
	int slotIdx;
	int idxOrDelta;
	unsigned char entityType;

	request[4] = 1;
	zeroFlag = 0;
	entityType = actor->entity_type;
	if (entityType == 6) {
		for (idxOrDelta = 0; idxOrDelta < 0x14; idxOrDelta++) {
			query[idxOrDelta] = 0;
		}
		for (idxOrDelta = 0; idxOrDelta < 8; idxOrDelta++) {
			query[idxOrDelta + 7] = 0xffffffff;
		}
		io_FormatTextBuffer(pickerTitle, 0x9c);
		query[1] = 0x400;
		query[0] = zeroFlag;
		query[2] = *(unsigned int*) &gm_TargetPersonTypeMask;
		query[4] = 6;
		query[3] = gm_TargetPersonFilter;
		target = (ENTITY_RECORD_VIEW*) d2_OpenTargetPicker((int*) query, pickerTitle, zeroFlag, zeroFlag);
	}
	else {
		target = (ENTITY_RECORD_VIEW*) gm_LookupEntityRecordById(request[1]);
	}
	if (target != zeroFlag) {
		idxOrDelta = (gm_HasActiveSpecialObject(actor, 0x2c5) != 0) + 1;
		slotIdx = gm_RandomMod(0x300) & 0xffff;
		remaining = 0x300;
		do {
			if (slotIdx != target->entity_index && slotIdx != actor->entity_index) {
				if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].entity_index != 0xffff &&
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].entity_type < 10 &&
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].class_166 != 0) {
					peers[0] = &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx];
					break;
				}
			}
			remaining -= 1;
			slotIdx = (slotIdx + 1) % 0x300;
		} while (remaining != 0);
		slotIdx = gm_RandomMod(0x300) & 0xffff;
		remainingSecond = 0x300;
		targetIndexSecond = target->entity_index;
		do {
			if (slotIdx != targetIndexSecond && slotIdx != actor->entity_index && slotIdx != peers[0]->entity_index) {
				if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].entity_index != 0xffff &&
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].entity_type < 10 &&
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].class_166 != 0) {
					peers[1] = &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx];
					break;
				}
			}
			remainingSecond -= 1;
			slotIdx = (slotIdx + 7) % 0x300;
		} while (remainingSecond != 0);
		slotIdx = gm_RandomMod(0x300) & 0xffff;
		remainingThird = 0x300;
		targetIndexThird = target->entity_index;
		do {
			if (slotIdx != targetIndexThird && slotIdx != actor->entity_index && slotIdx != peers[0]->entity_index &&
				slotIdx != peers[1]->entity_index) {
				if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].entity_index != 0xffff &&
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].entity_type < 10 &&
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx].class_166 != 0) {
					peers[2] = &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slotIdx];
					break;
				}
			}
			remainingThird -= 1;
			slotIdx = (slotIdx + 0xd) % 0x300;
		} while (remainingThird != 0);
		idxOrDelta *= -0x14;
		cm_RequestCopyEntityData(target->entity_id, peers[0]->entity_id, idxOrDelta, 1);
		cm_RequestCopyEntityData(target->entity_id, peers[1]->entity_id, idxOrDelta, 1);
		cm_RequestCopyEntityData(target->entity_id, peers[2]->entity_id, idxOrDelta, 1);
		if (target->entity_type == 6 || target->entity_type == 7) {
			io_FormatTextBuffer(
				messageText,
				0xfec,
				peers[0]->entity_index,
				peers[1]->entity_index,
				peers[2]->entity_index
			);
			he_PostEntityMessage(target->entity_id, 0xffffffff, messageText, 1, 0x5fb, 0);
		}
		io_FormatTextBuffer(messageText, 0xfed, target->entity_index);
		for (idxOrDelta = 0; idxOrDelta < 3; idxOrDelta++) {
			entityType = peers[idxOrDelta]->entity_type;
			if (entityType == 6 || entityType == 7) {
				he_PostEntityMessage(peers[idxOrDelta]->entity_id, 0xffffffff, messageText, 0, 0x5fb, 0);
			}
		}
		if (actor->entity_type != 6) {
			return 1;
		}
		idxOrDelta = gm_LookupSpecialObjectRecord(*(unsigned short*) *request, itemSlot);
		io_FormatTextBuffer(
			messageText,
			0xfe8,
			*(unsigned short*) (idxOrDelta + 0x18) + 1,
			peers[0]->entity_index,
			peers[1]->entity_index,
			peers[2]->entity_index
		);
		d2_ShowUseObjDialog(messageText);
		return 1;
	}
	return zeroFlag;
}
