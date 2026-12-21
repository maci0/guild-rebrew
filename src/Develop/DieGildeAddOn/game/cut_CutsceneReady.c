#include "Develop/DieGildeAddOn/game/event_callbacks.h"

#include <string.h>

/* SIZE 0x40 */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct {
	int id[16];
} CUTSCENE_PARTICIPANT_IDS;

/* SIZE 0x48 */
typedef struct {
	int cutscene_id;
	CUTSCENE_PARTICIPANT_IDS participant_ids;
	int pad;
} CUTSCENE_READY_PACKET;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int cm_RequestRemoveCutsceneParticipant(int, int);
int cm_GetCommandStatus(int);
void cm_StepCommandQueue(void);
void cm_SendLogAction(char*);
int cm_RequestCutsceneReady(CUTSCENE_READY_PACKET*);
void cm_SendTraceEnd(char*);

/* ADDRESS: GOLD 0x004e4b50 */
/* ADDRESS: GOLDTL 0x004e64e0 */
/* ADDRESS: GOLDDETL 0x004d2d30 */
/* ADDRESS: GOLDDE 0x004e4b50 */
int cut_CutsceneReady(int* cutscene)
{
	CUTSCENE_READY_PACKET packet;
	ENTITY_SLOT* participant;
	int participant_index;
	int command_id;

	memset(&packet, 0, sizeof(packet));
	if ((*((unsigned char*) cutscene + 0x26) & 0x80) == 0) {
		command_id = -1;
		for (participant_index = 0; participant_index < *((unsigned char*) cutscene + 0x30); participant_index++) {
			if (cutscene[13 + participant_index] != -1) {
				participant = gm_LookupEntityRecordById(cutscene[13 + participant_index]);
				if (participant == 0 || (participant->cutscene_id != -1 && participant->cutscene_id != cutscene[0] &&
										 (participant->entity_state.c == 6 || participant->entity_state.c == 7))) {
					command_id = cm_RequestRemoveCutsceneParticipant(cutscene[0], cutscene[13 + participant_index]);
				}
			}
		}
		if (command_id != -1) {
			do {
				if (cm_GetCommandStatus(command_id) != 0) {
					break;
				}
				cm_StepCommandQueue();
			} while (1);
		}
	}
	else {
		for (participant_index = 0; participant_index < *((unsigned char*) cutscene + 0x30); participant_index++) {
			if (cutscene[13 + participant_index] != -1) {
				participant = gm_LookupEntityRecordById(cutscene[13 + participant_index]);
				if (participant != 0 && participant->cutscene_id != -1 && participant->cutscene_id != cutscene[0] &&
					(participant->entity_state.c == 6 || participant->entity_state.c == 7)) {
					return 0;
				}
			}
		}
	}
	if (cut_CheckMaster(cutscene) == 0) {
		return -1;
	}
	packet.cutscene_id = cutscene[0];
	packet.participant_ids = *(CUTSCENE_PARTICIPANT_IDS*) (cutscene + 13);
	cm_SendLogAction("cut_CutsceneReady");
	command_id = cm_RequestCutsceneReady(&packet);
	cm_SendTraceEnd("cut_CutsceneReady");
	while (cm_GetCommandStatus(command_id) == 0) {
		cm_StepCommandQueue();
	}
	return cm_GetCommandStatus(command_id) != 2;
}
