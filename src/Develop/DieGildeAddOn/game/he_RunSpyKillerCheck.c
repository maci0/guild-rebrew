#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <math.h>
char* gm_LookupEntityRecordById(int id);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void io_FormatTextBuffer(char* buf, char* fmt, ...);
void he_PostEntityMessage();

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x55dd40: addresses read from its body (D18) */
#define ADDR_6A7EA8 ((int) "_NACHRICHTEN_DOMIZIL_10")
#define ADDR_6A7E3C ((int) "Spy Killer")
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x56f9d0: lea at 0x56fabc, pushes at 0x56fb52/0x56fb83/0x56fbd7 */
extern char g_628e58[];
#define ADDR_6A7EA8 g_628e58
extern char g_628dec[];
#define ADDR_6A7E3C g_628dec
#else
#define ADDR_6A7EA8 ((int) "_NACHRICHTEN_DOMIZIL_10")
#define ADDR_6A7E3C ((int) "Spy Killer")
#endif
/* ADDRESS: GOLDTL 0x00577e70 */
/* ADDRESS: GOLDDETL 0x0055dd40 */
/* ADDRESS: GOLD 0x0056f9d0 */
/* ADDRESS: GOLDDE 0x0056f740 */
unsigned int he_RunSpyKillerCheck(ENTITY_SLOT* assassin, char* action, char* spyAction)
{
	char message[1024];
	char* v3;
	char* ent;
	ENTITY_SLOT* v1;
	ENTITY_SLOT* v8;
	struct {
		float p1[4], p2[4];
	} positions;
	float dy;
	float dz;
	float t0;
	float t1;
	float s0;
	float s1;

	if (spyAction != 0 && *spyAction == 0x18) {
		if (((HE_ACTION_RECORD*) action)->f_c4.u32 < 0x14) {
			((HE_ACTION_RECORD*) action)->f_c4.u32 = ((HE_ACTION_RECORD*) action)->f_c4.u32 + 1;
			ent = gm_LookupEntityRecordById(*(unsigned int*) (spyAction + 0xd8));
			if (ent != 0 && *(int*) (ent + 0x184) != 0) {
				v3 = (char*) *(int*) (assassin->character_instance.s32 + 0x34);
				positions.p1[0] = (float) (double) (*(float*) (v3 + 0x4c));
				positions.p1[1] = (float) (double) (*(float*) (v3 + 0x50));
				positions.p1[2] = (float) (double) (*(float*) (v3 + 0x54));
				ent = (char*) *(int*) (*(int*) (ent + 0x184) + 0x34);
				positions.p2[0] = (float) (double) (*(float*) (ent + 0x4c));
				positions.p2[1] = (float) (double) (*(float*) (ent + 0x50));
				positions.p2[2] = (float) (double) (*(float*) (ent + 0x54));
				positions.p1[0] = positions.p1[0] - positions.p2[0];
				dy = positions.p1[1] - positions.p2[1];
				dz = positions.p1[2] - positions.p2[2];
				if ((float) sqrt(dz * dz + dy * dy + positions.p1[0] * positions.p1[0]) < 1850.0f) {
					v1 = (ENTITY_SLOT*) ((int) gm_EntitySlotTable + ((HE_ACTION_RECORD*) spyAction)->house * 0x21c);
					v8 = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) spyAction)->f_c4.u32);
					t0 = (float) (((HE_ACTION_RECORD*) spyAction)->f_e8 + 1) * 0.5f;
					t1 = (float) (((HE_ACTION_RECORD*) action)->f_c0 + 1) * 0.5f;
					s0 = gm_GetEntitySkill((char*) v1, 2);
					s1 = gm_GetEntitySkill((char*) v8, 2);
					if (s1 + t1 > s0 + t0) {
						*(unsigned int*) (spyAction + 0x84) = cm_SendSetHE(-1, (unsigned char*) spyAction);
						io_FormatTextBuffer(message, (char*) 0x4028, v8->entity_index.u16);
						he_PostEntityMessage(v1->entity_id.u32, -1, message, 1, 0x5fb, (char*) ADDR_6A7EA8);
						io_FormatTextBuffer(message, (char*) 0x4029, v1->entity_index.u16);
						he_PostEntityMessage(v8->entity_id.u32, -1, message, 1, 0x5fb, (char*) ADDR_6A7EA8);
						return 1;
					}
				}
				else {
					if (((HE_ACTION_RECORD*) spyAction)->f_b4.s32 != ((HE_ACTION_RECORD*) action)->f_ac.s32) {
						((HE_ACTION_RECORD*) action)->f_ac.s32 = ((HE_ACTION_RECORD*) spyAction)->f_b4.s32;
						cm_SendCancelCharacterActions(assassin->entity_id.u32);
						ch_StartMovement(
							assassin->entity_id.u32,
							((HE_ACTION_RECORD*) spyAction)->f_b4.u32,
							-1,
							0,
							1,
							(char*) ADDR_6A7E3C
						);
					}
					return 0;
				}
			}
		}
	}
	return 0xffffffff;
}
