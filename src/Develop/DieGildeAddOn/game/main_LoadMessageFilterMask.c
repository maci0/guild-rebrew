#if defined(REBREW_GOLDDE)
#define FILTER_INI_ADDR 0x7262a0
#define FILTER_MASK_ADDR 0x71db14
#define PROFILE_READER_IAT 0x6150a8
#define FILTER_SECTION_ADDR 0x65242c
#define FILTER_KEY_ADDR 0x652434
#elif defined(REBREW_GOLD)
#define FILTER_INI_ADDR 0x6fa0e0
#define FILTER_MASK_ADDR 0x6f263c
#define PROFILE_READER_IAT 0x5eb0a0
#define FILTER_SECTION_ADDR 0x62916c
#define FILTER_KEY_ADDR 0x629174
#else
#define FILTER_INI_ADDR 0x77df20
#define FILTER_MASK_ADDR 0x7749f4
#define PROFILE_READER_IAT 0x6620b0
#define FILTER_SECTION_ADDR 0x6a81bc
#define FILTER_KEY_ADDR 0x6a81c4
#endif


#include <string.h>


#pragma intrinsic(strcpy)

typedef int (__stdcall* fcn_0057ddc0_fn)(int, int, int, char*);

/* ADDRESS: GOLDDE 0x00563bf0 */
/* ADDRESS: GOLD 0x00575880 */
void __cdecl main_LoadMessageFilterMask(char* text)
{
	strcpy((char*) FILTER_INI_ADDR, text);
	*(int*) FILTER_MASK_ADDR = (*(fcn_0057ddc0_fn*) PROFILE_READER_IAT)(FILTER_SECTION_ADDR, FILTER_KEY_ADDR, 0, (char*) FILTER_INI_ADDR);
}
