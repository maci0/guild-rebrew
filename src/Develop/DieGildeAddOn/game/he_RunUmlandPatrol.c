#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_03.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <string.h>
extern void he_FreeAction(char*);
extern char* gm_LookupEntityRecordById(int);
extern void cm_SendCancelCharacterActions(int);
extern int ch_StartMovement(int, int, int, char*, int, char*);
extern int cm_SendSetHE(int, char*);
extern char* he_StartHandlungSearch(int, int, int);
extern char* he_fn_Handlung(void);
extern unsigned short gm_RandomMod(unsigned short);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int cm_GetCommandStatus(int);
extern char* cm_GetCommandResult(int);
extern int cut_FindCutsceneById(int);
extern char* d3_FindSceneObject(int, int, int, char*);
extern void d3_TransformPoint(char*, char*, float*);
extern void gm_AddTime(pos14_7f4c00*, int, int, int);
extern int gm_CompareGameTime(pos14_7f4c00*, pos14_7f4c00*);
extern pos14_7f4c00 gm_GameTime;

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x53a520: addresses read from its body (D18) */
#define ADDR_6A5C7C ((int) "Patrol")
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x54c110: address read from its body */
#define ADDR_6A5C7C 0x626c2c
#else
#define ADDR_6A5C7C ((int) "Patrol")
#endif
/* ADDRESS: GOLDTL 0x00554170 */
/* ADDRESS: GOLDDE 0x0054bec0 */
/* ADDRESS: GOLD 0x0054c110 */
/* ADDRESS: GOLDDETL 0x0053a520 */
void he_RunUmlandPatrol(char* obj)
{
	int _dummy_reg_60;
	int _cond_179;
	unsigned char msg[0x114];
	pos14_7f4c00 stamp;
	pos14_7f4c00* time;
	char* rec;
	register char* found;
	char* iter;
	int count;
	char* act;
	unsigned short h_found;
	unsigned short h_obj;
	int i;
	int j;
	int state;
	int added;
	_dummy_reg_60 = 0;
	count ^= count;

	found = 0;
	added = 0;

	if (((HE_ACTION_RECORD*) obj)->action_state == -2) {
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 4) {
			he_FreeAction(obj);
			return;
		}
		((HE_ACTION_RECORD*) obj)->action_state = 5;
		added = 1;
	}
	state = ((HE_ACTION_RECORD*) obj)->action_state;
	if (state == -1) {
		he_FreeAction(obj);
		return;
	}
	if (!(((HE_ACTION_RECORD*) obj)->flags.u8 & 4)) {
		time = (pos14_7f4c00*) (obj + 0x52);
		*time = gm_GameTime;
		switch (state) {
		default:
			return;
		case 0:
			iter = obj + 0x8c;
			for (count = 6; count != 0; count--) {
				rec = gm_LookupEntityRecordById(*(int*) iter);
				if (rec != 0 && *(int*) (rec + 0x184) != 0) {
					he_AssignActionSlot(0, 0, *(unsigned short*) rec, (unsigned char*) obj);
					cm_SendCancelCharacterActions(*(int*) (rec + 4));
					ch_StartMovement(*(int*) (rec + 4), -1, -1, obj + 0xac, 1, (char*) ADDR_6A5C7C);
				}
				iter += 4;
			}
			gm_AddTime(time, 0, 5, 0);
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(1, obj);
			return;
		case 1:
			iter = obj + 0x8c;
			do {
				rec = gm_LookupEntityRecordById(*(int*) iter);
				if (rec != 0 && *(int*) (rec + 0x184) != 0) {
					if (*(int*) (*(char**) (rec + 0x184) + 0x128) != 0) {
						gm_AddTime(time, 0, 4, 0);
						((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(1, obj);
						return;
					}
				}
				count++;
				iter += 4;
			} while (count < 6);
			*(pos14_7f4c00*) (obj + 0x44) = gm_GameTime;
			gm_AddTime(time, 0, 0xa, 0);
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(2, obj);
			return;
		case 2:
			stamp = *(pos14_7f4c00*) (obj + 0x44);
			gm_AddTime(&stamp, 0x18, 0, 0);
			if (gm_CompareGameTime(&gm_GameTime, &stamp) > 0) {
				gm_AddTime(time, 0, 2, 0);
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(5, obj);
				return;
			}
			found = he_StartHandlungSearch(1, 0, 0x48);
			added = (int) found;
			act = 0;
			if (found != 0) {
				do {
					if (strcmp(obj + 0xac, found + 0xac) == 0 &&
						((HE_ACTION_RECORD*) obj)->house != ((HE_ACTION_RECORD*) found)->house) {
						act = found;
						break;
					}
					found = he_fn_Handlung();
					added = (int) found;
				} while (found != 0);
			}
			found = act;
			if (found != 0 && gm_RandomMod(2) != 0) {
				h_found = ((HE_ACTION_RECORD*) found)->house;
				h_obj = ((HE_ACTION_RECORD*) obj)->house;
				if (h_found != h_obj) {
					memset(msg, 0, sizeof(msg));
					msg[8] = 3;
					msg[0x26] = 0xa2;
					((CM_CUTSCENE_PACKET_03*) msg)->f_14 = -1;
					0x30 [msg] = 2;
					msg[0x7c] = 4;
					((CM_CUTSCENE_PACKET_03*) msg)->f_c = *(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c + 4);
					((CM_CUTSCENE_PACKET_03*) msg)->f_34 = *(int*) (gm_EntitySlotTable + h_obj * 0x21c + 4);
					((CM_CUTSCENE_PACKET_03*) msg)->f_38 = *(int*) (gm_EntitySlotTable + h_found * 0x21c + 4);
					for (i = 0; i < 0x10; i++) {
						*(int*) (msg + 0xc0 + i * 4) = -1;
						*(int*) (msg + 0x80 + i * 4) = -1;
					}
					for (j = 0, i = 0; i < 8; i++) {
						if (j >= 6) {
							break;
						}
						if (*(int*) ((char*) added + 0x8c + i * 4) != -1) {
							*(int*) (msg + 0x80 + j * 4) = *(int*) ((char*) added + 0x8c + i * 4);
							j++;
						}
					}
					for (j = 0, i = 0; i < 6; i++) {
						if (j >= 6) {
							break;
						}
						if (*(int*) (obj + 0x8c + i * 4) != -1) {
							*(int*) (msg + 0xc0 + j * 4) = *(int*) (obj + 0x8c + i * 4);
							j++;
						}
					}
					((CM_CUTSCENE_PACKET_03*) msg)->f_100 = -1;
					((CM_CUTSCENE_PACKET_03*) msg)->f_104 = -1;
					((CM_CUTSCENE_PACKET_03*) msg)->f_108 = -1;
					((CM_CUTSCENE_PACKET_03*) msg)->f_10c = ((HE_ACTION_RECORD*) obj)->f_cc.s32;
					*(pos14_7f4c00*) (msg + 0x18) = gm_GameTime;
					gm_AddTime((pos14_7f4c00*) (msg + 0x18), 0, 0x1e, 0);
					((HE_ACTION_RECORD*) obj)->f_d8 = cm_EnqueueStagedPacket(msg);
					((HE_ACTION_RECORD*) obj)->action_state = 3;
					gm_AddTime(time, 0, 0xa, 0);
					((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(3, obj);
					return;
				}
			}
		not_found:
			gm_AddTime(time, 0, 0xa, 0);
			if (d3_CurrentContextIndex == 0) {
				rec = d3_FindSceneObject(0, 0x140, 0, obj + 0xac);
				if (rec != 0) {
					float pos[4];

					d3_TransformPoint(rec, rec + 0x4c, pos);
					he_CharacterBehavior(obj, (int) pos);
				}
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(2, obj);
			return;
		case 3:
			gm_AddTime(time, 0, 1, 0);
			if (cm_GetCommandStatus(((HE_ACTION_RECORD*) obj)->f_d8) == 0) {
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(3, obj);
				return;
			}
			rec = cm_GetCommandResult(((HE_ACTION_RECORD*) obj)->f_d8);
			if (rec == 0) {
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(5, (obj));
				return;
			}
			((HE_ACTION_RECORD*) obj)->f_d4 = *(int*) rec;
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(4, obj);
			return;
		case 4:
			gm_AddTime(time, 0, 5, 0);
			if (cut_FindCutsceneById(((HE_ACTION_RECORD*) obj)->f_d4) != 0) {
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(4, obj);
				return;
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(5, obj);
			return;
		case 5:
			iter = obj + 0x8c;
			for (count = 6; count != 0; count--) {
				rec = gm_LookupEntityRecordById(*(int*) iter);
				_cond_179 = (rec != 0);
				if ((_cond_179) && (*(int*) (rec + 0x184) != 0)) {
					he_AssignActionSlot(0, 0, *(unsigned short*) rec, 0);
					cm_SendCancelCharacterActions(*(int*) (rec + 4));
					ch_StartMovement(
						*(int*) (rec + 4),
						((HE_ACTION_RECORD*) obj)->f_cc.s32,
						((HE_ACTION_RECORD*) obj)->f_d0.s32,
						0,
						0,
						(char*) ADDR_6A5C7C
					);
				}
				iter += 4;
			}
			gm_AddTime(time, 0, 2, 0);
			if (added) {
				he_FreeAction(obj);
				return;
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
			return;
		}

		return NULL;
	}
	return;
}
