extern char str_Game[5];
extern char str_message_filter_mask[20];
#if defined(REBREW_GOLDDETL)
#define FILTER_INI_ADDR 0x7262a0
#define FILTER_MASK_ADDR ((int) &main_MessageFilterMask)
#define PROFILE_READER_IAT 0x6150a8
#elif defined(REBREW_GOLD)
#define FILTER_INI_ADDR 0x6fa0e0
#define FILTER_MASK_ADDR ((int) &main_MessageFilterMask)
#define PROFILE_READER_IAT 0x5eb0a0
#else
#define FILTER_INI_ADDR 0x77df20
#define FILTER_MASK_ADDR ((int) &main_MessageFilterMask)
#define PROFILE_READER_IAT 0x6620b0
#endif

/* clang-format off */
#include <string.h>
extern int main_MessageFilterMask;
/* clang-format on */

#pragma intrinsic(strcpy)

typedef int(__stdcall* MAIN_FILTER_FN)(int, int, int, char*);

/* ADDRESS: GOLDDETL 0x00563bf0 */
/* ADDRESS: GOLD 0x00575880 */
/* ADDRESS: GOLDDE 0x005755c0 */
void main_LoadMessageFilterMask(char* text)
{
	strcpy((char*) FILTER_INI_ADDR, text);
	*(int*) FILTER_MASK_ADDR = (*(
		MAIN_FILTER_FN*
	) PROFILE_READER_IAT)((int) str_Game, (int) str_message_filter_mask, 0, (char*) FILTER_INI_ADDR);
}
