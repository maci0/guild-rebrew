

#include <string.h>

#ifdef REBREW_GOLD
#define VA_6620B0 0x5eb0a0
#define VA_6A81BC 0x62916c
#define VA_6A81C4 0x629174
#define VA_7749F4 0x6f263c
#define VA_77DF20 0x6fa0e0
#else
#define VA_6620B0 0x6620b0
#define VA_6A81BC 0x6a81bc
#define VA_6A81C4 0x6a81c4
#define VA_7749F4 0x7749f4
#define VA_77DF20 0x77df20
#endif


#pragma intrinsic(strcpy)

typedef int (__stdcall* fcn_0057ddc0_fn)(int, int, int, char*);

/* ADDRESS: GOLDDE 0x00563bf0 */
/* ADDRESS: GOLD 0x00575880 */
void __cdecl main_LoadMessageFilterMask(char* text)
{
	strcpy((char*) VA_77DF20, text);
	*(int*) VA_7749F4 = (*(fcn_0057ddc0_fn*) VA_6620B0)(VA_6A81BC, VA_6A81C4, 0, (char*) VA_77DF20);
}
