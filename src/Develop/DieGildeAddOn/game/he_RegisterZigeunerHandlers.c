/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int he_RegisterHandler(int, void*, void*);
void he_InitEvent09e(void);
typedef struct Node Node;
void he_UpdateEvent09e(Node* o);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void he_InitEvent0a3(void);
void he_UpdateEvent0a3(char* a);
void he_InitEvent0a4(void);
void he_UpdateEvent0a4(void);

/* ADDRESS: GOLDDETL 0x005619f0 */
/* ADDRESS: GOLDDE 0x005733c0 */
int he_RegisterZigeunerHandlers(void)
{
	if (he_RegisterHandler(0x9d, (void*) he_StartAction0x9d, (void*) he_RunAction0x9d) != 0 ||
		he_RegisterHandler(0x9e, (void*) he_InitEvent09e, (void*) he_UpdateEvent09e) != 0 ||
		he_RegisterHandler(0x9f, (void*) he_ScheduleZigeunerActionExpiry, (void*) he_RunAction0x9f) != 0 ||
		he_RegisterHandler(0xa0, (void*) he_InitEvent0a0, (void*) he_UpdateEvent0a0) != 0 ||
		he_RegisterHandler(0xa1, (void*) he_InitEvent0a1, (void*) he_UpdateEvent0a1) != 0 ||
		he_RegisterHandler(0xa3, (void*) he_InitEvent0a3, (void*) he_UpdateEvent0a3) != 0 ||
		he_RegisterHandler(0xa4, (void*) he_InitEvent0a4, (void*) he_UpdateEvent0a4) != 0) {
		return 1;
	}
	he_RegisterActionMeta(0xa1, 0, 0, 0x50f, -1);
	return 0;
}
