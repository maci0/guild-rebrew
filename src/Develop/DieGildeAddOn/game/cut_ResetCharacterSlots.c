#include <string.h>
extern char* cut_CutsceneSpectators[];

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004d8b30 */
/* ADDRESS: GOLDDE 0x004d8b30 */
void cut_ResetCharacterSlots(void)
{
	memset((void*) cut_CutsceneSpectators, 0, 0x40);
}
#else
#if defined(REBREW_GOLDDETL)
#define CHARACTER_SLOTS ((int) cut_CutsceneSpectators)
#else
#define CHARACTER_SLOTS ((int) cut_CutsceneSpectators)
#endif

/* ADDRESS: GOLDTL 0x004da190 */
/* ADDRESS: GOLDDETL 0x004c6e80 */
void cut_ResetCharacterSlots(void)
{
	memset((void*) CHARACTER_SLOTS, 0, 0x40);
}
#endif
