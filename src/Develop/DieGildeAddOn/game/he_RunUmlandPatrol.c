#include <string.h>

#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_03.h"
extern void __cdecl he_FreeAction(char*);
extern char* __cdecl gm_LookupEntityRecordById(int);
extern void __cdecl he_AssignActionSlot(int, int, int, char*);
extern void __cdecl cm_SendCancelCharacterActions(int);
extern int __cdecl ch_StartMovement(int, int, int, char*, int, char*);
extern int __cdecl cm_SendSetHE(int, char*);
extern char* __cdecl he_StartHandlungSearch(int, int, int);
extern char* __cdecl he_fn_Handlung(void);
extern unsigned short __cdecl gm_RandomMod(unsigned short);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int __cdecl cm_GetCommandStatus(int);
extern char* __cdecl cm_GetCommandResult(int);
extern int __cdecl cut_FindCutsceneById(int);
extern char* __cdecl d3_FindSceneObject(int, int, int, char*);
extern void __cdecl d3_TransformPoint(char*, char*, float*);
extern void __cdecl he_CharacterBehavior(char*, int);
extern void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
extern int __cdecl gm_CompareGameTime(pos14_7f4c00*, pos14_7f4c00*);
extern pos14_7f4c00 gm_GameTime;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x53a520: addresses read from its body (D18) */
#define ADDR_6A5C7C 0x64feec
#else
#define ADDR_6A5C7C 0x6a5c7c
#endif
/* ADDRESS: GOLDTL 0x00554170 */
/* ADDRESS: GOLDDE 0x0053a520 */
void __cdecl he_RunUmlandPatrol(HE_ACTION_RECORD* obj)
{
	unsigned char msg[0x114];
	pos14_7f4c00 stamp;
	pos14_7f4c00* time;
	char* rec;
	char* found;
	char* iter;
	int count = 0;
	int idx;
	int i;
	int added;

	found = 0;
	added = 0;

	if (obj->f_70 == -2) {
		if (obj->flags.u8 & 4) {
			he_FreeAction((char *) obj);
			return;
		}
		obj->f_70 = 5;
		added = 1;
	}
	if (obj->f_70 == -1) {
		he_FreeAction((char *) obj);
		return;
	}
	if (obj->flags.u8 & 4)
		return;
	time = (pos14_7f4c00*) (((char *) obj) + 0x52);
	*(pos14_7f4c00*) (((char *) obj) + 0x52) = gm_GameTime;
	switch (obj->f_70) {
	case 0:
		iter = ((char *) obj) + 0x8c;
		for (count = 6; count != 0; count--) {
			rec = gm_LookupEntityRecordById(*(int*) iter);
			if (rec != 0 && *(int*) (rec + 0x184) != 0) {
				he_AssignActionSlot(0, 0, *(unsigned short*) rec, (char *) obj);
				cm_SendCancelCharacterActions(*(int*) (rec + 4));
				ch_StartMovement(*(int*) (rec + 4), -1, -1, ((char *) obj) + 0xac, 1, (char*) ADDR_6A5C7C);
			}
			iter += 4;
		}
		gm_AddTime(time, 0, 5, 0);
		obj->f_84 = cm_SendSetHE(1, (char *) obj);
		return;
	case 1:
		iter = ((char *) obj) + 0x8c;
		while (count < 6) {
			rec = gm_LookupEntityRecordById(*(int*) iter);
			if (rec != 0 && *(int*) (rec + 0x184) != 0 && *(int*) (*(char**) (rec + 0x184) + 0x128) != 0) {
				gm_AddTime(time, 0, 4, 0);
				obj->f_84 = cm_SendSetHE(1, (char *) obj);
				return;
			}
			count++;
			iter += 4;
		}
		*(pos14_7f4c00*) (((char *) obj) + 0x44) = gm_GameTime;
		gm_AddTime(time, 0, 0xa, 0);
		obj->f_84 = cm_SendSetHE(2, (char *) obj);
		return;
	case 2:
		stamp = *(pos14_7f4c00*) (((char *) obj) + 0x44);
		gm_AddTime(&stamp, 0x18, 0, 0);
		if (gm_CompareGameTime(&gm_GameTime, &stamp) > 0) {
			gm_AddTime(time, 0, 2, 0);
			obj->f_84 = cm_SendSetHE(5, (char *) obj);
			return;
		}
		found = he_StartHandlungSearch(1, 0, 0x48);
		if (found != 0) {
			for (;;) {
				if (strcmp(((char *) obj) + 0xac, found + 0xac) == 0 &&
				    obj->house != ((HE_ACTION_RECORD*) found)->house)
					break;
				found = he_fn_Handlung();
				if (found == 0)
					goto not_found;
			}
			if (gm_RandomMod(2) != 0 &&
			    obj->house != ((HE_ACTION_RECORD*) found)->house) {
				memset(msg, 0, sizeof(msg));
				msg[8] = 3;
				msg[0x26] = 0xa2;
				((CM_CUTSCENE_PACKET_03*) msg)->f_c = *(int*) ((unsigned int) *(unsigned short*) 0x774970 * 0x21c + 0x7f4ca4);
				((CM_CUTSCENE_PACKET_03*) msg)->f_14 = -1;
				msg[0x30] = 2;
				msg[0x7c] = 4;
				((CM_CUTSCENE_PACKET_03*) msg)->f_34 = *(int*) ((unsigned int) obj->house * 0x21c + 0x7f4ca4);
				((CM_CUTSCENE_PACKET_03*) msg)->f_38 = *(int*) ((unsigned int) ((HE_ACTION_RECORD*) found)->house * 0x21c + 0x7f4ca4);
				for (i = 0; i < 0x10; i++) {
					*(int*) (msg + 0x80 + i * 4) = -1;
					*(int*) (msg + 0xc0 + i * 4) = -1;
				}
				for (i = 0, idx = 0; i < 8; i++) {
					if (idx >= 6)
						break;
					if (*(int*) (found + 0x8c + i * 4) != -1) {
						*(int*) (msg + 0x80 + idx * 4) = *(int*) (found + 0x8c + i * 4);
						idx++;
					}
				}
				for (i = 0, idx = 0; i < 6; i++) {
					if (idx >= 6)
						break;
					if (*(int*) (((char *) obj) + 0x8c + i * 4) != -1) {
						*(int*) (msg + 0xc0 + idx * 4) = *(int*) (((char *) obj) + 0x8c + i * 4);
						idx++;
					}
				}
				*(pos14_7f4c00*) (msg + 0x18) = gm_GameTime;
				((CM_CUTSCENE_PACKET_03*) msg)->f_100 = -1;
				((CM_CUTSCENE_PACKET_03*) msg)->f_104 = -1;
				((CM_CUTSCENE_PACKET_03*) msg)->f_108 = -1;
				((CM_CUTSCENE_PACKET_03*) msg)->f_10c = obj->f_cc.s32;
				gm_AddTime((pos14_7f4c00*) (msg + 0x18), 0x1e, 0, 0);
				obj->f_d8 = cm_EnqueueStagedPacket(msg);
				obj->f_70 = 3;
				gm_AddTime(time, 0, 0xa, 0);
				obj->f_84 = cm_SendSetHE(3, (char *) obj);
				return;
			}
		}
	not_found:
		gm_AddTime(time, 0, 0xa, 0);
		if (d3_CurrentContextIndex == 0) {
			rec = d3_FindSceneObject(0, 0x140, 0, ((char *) obj) + 0xac);
			if (rec != 0) {
				float pos[4];

				d3_TransformPoint(rec, rec + 0x4c, pos);
				he_CharacterBehavior((char *) obj, (int) pos);
			}
		}
		obj->f_84 = cm_SendSetHE(2, (char *) obj);
		return;
	case 3:
		gm_AddTime(time, 0, 1, 0);
		if (cm_GetCommandStatus(obj->f_d8) != 0) {
			rec = cm_GetCommandResult(obj->f_d8);
			if (rec != 0) {
				obj->f_d4 = *(int*) rec;
				obj->f_84 = cm_SendSetHE(4, (char *) obj);
				return;
			}
			obj->f_84 = cm_SendSetHE(5, (char *) obj);
			return;
		}
		obj->f_84 = cm_SendSetHE(3, (char *) obj);
		return;
	case 4:
		gm_AddTime(time, 0, 5, 0);
		if (cut_FindCutsceneById(obj->f_d4) != 0) {
			obj->f_84 = cm_SendSetHE(4, (char *) obj);
			return;
		}
		obj->f_84 = cm_SendSetHE(5, (char *) obj);
		return;
	case 5:
		iter = ((char *) obj) + 0x8c;
		for (count = 6; count != 0; count--) {
			rec = gm_LookupEntityRecordById(*(int*) iter);
			if (rec != 0 && *(int*) (rec + 0x184) != 0) {
				he_AssignActionSlot(0, 0, *(unsigned short*) rec, 0);
				cm_SendCancelCharacterActions(*(int*) (rec + 4));
				ch_StartMovement(*(int*) (rec + 4), obj->f_cc.s32, obj->f_d0.s32, 0, 0,
					     (char*) ADDR_6A5C7C);
			}
			iter += 4;
		}
		gm_AddTime(time, 0, 2, 0);
		if (added) {
			he_FreeAction((char *) obj);
			return;
		}
		obj->f_84 = cm_SendSetHE(-1, (char *) obj);
		return;
	default:
		return;
	}
}
