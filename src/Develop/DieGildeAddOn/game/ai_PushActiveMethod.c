#include "Develop/DieGildeAddOn/game/game_data.h"
extern int ai_ActiveMethodStack[];
#define VA_100AF80 ((int) ai_ActiveMethodStack)

#if defined(REBREW_GOLDDETL)
#define ACTIVE_METHOD_STACK ((int) ai_ActiveMethodStack)
#else
#define ACTIVE_METHOD_STACK VA_100AF80
#endif

/* ADDRESS: GOLD 0x00495760 */
/* ADDRESS: GOLDTL 0x00495120 */
/* ADDRESS: GOLDDETL 0x00483be0 */
/* ADDRESS: GOLDDE 0x00495770 */
void ai_PushActiveMethod(int methodType)
{
	int i;

	i = ai_ActiveMethodCount;
	((int*) ACTIVE_METHOD_STACK)[i] = methodType;
	ai_ActiveMethodCount = i + 1;
}
