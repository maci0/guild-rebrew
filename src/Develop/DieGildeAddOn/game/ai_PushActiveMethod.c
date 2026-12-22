#include "Develop/DieGildeAddOn/game/game_data.h"
extern int ai_ActiveMethodStack[];
#ifdef REBREW_GOLD
#define VA_100AF80 ((int) ai_ActiveMethodStack)
#else
#define VA_100AF80 ((int) ai_ActiveMethodStack)
#endif

#if defined(REBREW_GOLDDETL)
#define ACTIVE_METHOD_STACK 0xfb2ac0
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
