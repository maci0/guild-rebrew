#include "Develop/DieGildeAddOn/game/game_data.h"
#ifdef REBREW_GOLD
#define VA_100AF80 0xf86900
#else
#define VA_100AF80 0x100af80
#endif

#if defined(REBREW_GOLDDE)
#define ACTIVE_METHOD_STACK 0xfb2ac0
#else
#define ACTIVE_METHOD_STACK VA_100AF80
#endif

/* ADDRESS: GOLD 0x00495760 */
/* ADDRESS: GOLDTL 0x00495120 */
/* ADDRESS: GOLDDE 0x00483be0 */
void __cdecl ai_PushActiveMethod(int methodType)
{
	int i;

	i = ai_ActiveMethodCount;
	((int*) ACTIVE_METHOD_STACK)[i] = methodType;
	ai_ActiveMethodCount = i + 1;
}
