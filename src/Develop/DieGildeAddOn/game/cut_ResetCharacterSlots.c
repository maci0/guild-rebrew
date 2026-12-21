#include <string.h>

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004d8b30 */
/* ADDRESS: GOLDDE 0x004d8b30 */
void cut_ResetCharacterSlots(void)
{
	memset((void*) 0x92ca80, 0, 0x40);
}
#else
#if defined(REBREW_GOLDDETL)
#define CHARACTER_SLOTS 0x958c40
#else
#define CHARACTER_SLOTS 0x9b0dc0
#endif

/* ADDRESS: GOLDTL 0x004da190 */
/* ADDRESS: GOLDDETL 0x004c6e80 */
void cut_ResetCharacterSlots(void)
{
	memset((void*) CHARACTER_SLOTS, 0, 0x40);
}
#endif
