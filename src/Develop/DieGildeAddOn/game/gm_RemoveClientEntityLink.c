#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
int cm_SendSetHE(int a, char* q);
int d3_GetContextIndex(int x);
void d3_SelectSceneContext(int a, int b);
void ch_DestroyCharacter(char* r);
char* gm_EntityAccumulate(char* p);
int gm_RemoveLinkedNodeById(char* list, int id);

/* ADDRESS: GOLDDETL 0x004f1680 */
/* ADDRESS: GOLDDE 0x005034b0 */
void gm_RemoveClientEntityLink(char* p)
{
	int save;
	char* q;
	char* r;
	char* e;

	save = d3_CurrentContextIndex;
	q = *(char**) (p + 0x24);
	if (q != 0 && (q[0x78] & 2)) {
		((HE_ACTION_RECORD*) q)->pending_command_id = cm_SendSetHE(-1, q);
	}
	r = *(char**) (p + 0x3b);
	if (r != 0) {
		d3_SelectSceneContext(d3_GetContextIndex(((CH_CHARACTER_RECORD*) r)->f_88), 1);
		ch_DestroyCharacter(r);
		d3_SelectSceneContext(save, 1);
	}
	e = gm_EntityAccumulate(p);
	if (e != 0) {
		gm_RemoveLinkedNodeById(e + 0x5d, *(int*) (p + 2));
	}
}
