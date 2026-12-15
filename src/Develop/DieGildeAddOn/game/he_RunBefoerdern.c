#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <string.h>
extern char str_Effekte_befoerdern_esc[23];
extern int d3_CurrentContextIndex;
extern char str_empty[];

int cm_GetCommandStatus(int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
char* gm_SearchTable67(int);
int gm_ApplyPromotionRoleChange(char*);
int cm_SendSetHE(int, char*);
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);
int d3_GetContextIndex(int);
void d3_SelectSceneContext(int, int);
void ch_DestroyCharacter(char*);
char* ch_SpawnEntityCharacter(char*, int, float*, float*, int, int);
void ch_SetBodyAttachment(int, int, char*);
char* evt_LoadGfxScript(char*);
void evt_CallScriptFunction(char*, int, ...);
void cm_RequestChangeBits(int, int, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDTL 0x00566360 */
/* ADDRESS: GOLDDE 0x0054c470 */
void he_RunBefoerdern(char* action)
{
	int v3;
	int v15;
	int v6;
	float pos[4];
	float rot[4];
	int v7;
	char name[0x80];
	char* o;
	ENTITY_SLOT* ent;
	char* handle;
	char* p;
	int v30;
	char* s;
	char* d;

	o = action;
	if (((HE_ACTION_RECORD*) o)->pending_command_id != -1) {
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) o)->pending_command_id)) {
			return;
		}
	}
	ent = gm_LookupEntityRecordById(*(unsigned int*) (o + 0xac));
	if (ent != 0) {
		if (ent->character_instance.s32 != 0) {
			p = gm_SearchTable67(*(unsigned int*) (o + 0x10));
			if (p != 0 && *(int*) (ent->character_instance.s32 + 0x2c) != *(int*) (p + 1)) {
				return;
			}
		}

		switch (((HE_ACTION_RECORD*) o)->action_state) {
		case 0:
			if ((unsigned char) o[0x78] & 2) {
				((HE_ACTION_RECORD*) o)->f_b0 = gm_ApplyPromotionRoleChange((char*) ent);
			}
			((HE_ACTION_RECORD*) o)->action_state = ((HE_ACTION_RECORD*) o)->action_state + 1;
			return;
		case 1:
			if ((unsigned char) o[0x78] & 4) {
				return;
			}
			handle = (char*) ((HE_ACTION_RECORD*) o)->f_b0;
			if (handle != (char*) -1 && !cm_GetCommandStatus((int) handle)) {
				return;
			}
			((HE_ACTION_RECORD*) o)->f_b0 = -1;
			((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(2, o);
			return;
		case 2:
			if (ent->character_instance.s32 == 0) {
				if ((unsigned char) o[0x78] & 2) {
					cm_RequestChangeBits(ent->entity_id.u32, 0x1cc, 4, 0, 0x1000000);
				}
				break;
			}
			handle = (char*) *(int*) (ent->character_instance.s32 + 0x28);
			if (handle != (char*) -1) {
				evt_RequestScriptExit(evt_FindScriptById((int) handle));
			}
			((HE_ACTION_RECORD*) o)->action_state = ((HE_ACTION_RECORD*) o)->action_state + 1;
			return;
		case 3:
			v6 = ent->character_instance.s32;
			if (*(int*) (v6 + 0x28) != -1) {
				return;
			}
			if (ent->character_instance.s32 != 0) {
				v15 = d3_CurrentContextIndex;
				v7 = d3_GetContextIndex(*(unsigned int*) (v6 + 0x88));
				name[0] = str_empty[0];
				memset(name + 1, 0, 0x7f);
				d3_SelectSceneContext(v7, 1);
				v6 = ent->character_instance.s32;
				pos[0] = *(float*) (*(int*) (v6 + 0x34) + 0x4c);
				pos[1] = *(float*) (*(int*) (v6 + 0x34) + 0x50);
				pos[2] = *(float*) (*(int*) (v6 + 0x34) + 0x54);
				rot[0] = *(float*) (*(int*) (v6 + 0x34) + 0x84);
				rot[1] = *(float*) (*(int*) (v6 + 0x34) + 0x88);
				rot[2] = *(float*) (*(int*) (v6 + 0x34) + 0x8c);
				v3 = *(int*) (v6 + 0x2c);
				v30 = *(int*) (v6 + 0x30);
				s = (char*) (v6 + 0x1a8);
				d = name;
				while ((*d++ = *s++) != 0)
					;
				ch_DestroyCharacter((char*) v6);
				ent->character_instance.u32 = 0;
				ent->f_1f4.c = 0;
				p = ch_SpawnEntityCharacter((char*) ent, v7, pos, rot, 0, 0);
				ent->character_instance.p = p;
				if (p != 0) {
					*(unsigned int*) (p + 0x2c) = v3;
					*(int*) (ent->character_instance.s32 + 0x30) = v30;
					if (name[0]) {
						ch_SetBodyAttachment(ent->character_instance.s32, 2, name);
					}
					p = evt_LoadGfxScript(str_Effekte_befoerdern_esc);
					if (p != 0) {
						evt_CallScriptFunction(p, 5, (int) pos[0], (int) pos[1], (int) pos[2], 0x28, 0xb4);
						if (v30 != -1) {
							*(int*) (p + 0x104) = v30;
						}
						else {
							*(unsigned int*) (p + 0x104) = v3;
						}
						*(unsigned int*) (p + 0xc8c) = 1;
					}
				}
				d3_SelectSceneContext(v15, 1);
				o = action;
			}
			if ((unsigned char) o[0x78] & 2) {
				cm_RequestChangeBits(ent->entity_id.u32, 0x1cc, 4, 0, 0x1000000);
			}
			break;
		case -2:
		case -1:
			if ((unsigned char) o[0x78] & 2) {
				cm_RequestChangeBits(ent->entity_id.u32, 0x1cc, 4, 0, 0x1000000);
			}
			break;
		default:
			return;
		}
	}
	he_FreeAction(o);
}
