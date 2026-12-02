

void __cdecl d3_RemoveObjectAnimation(char*, int);
void __cdecl d3_InvalidateSubTreeFlags(char*, int);

#if defined(REBREW_GOLD)
#include <string.h>
#define strcmpi(a, b) _strcmpi((const char*) (a), (const char*) (b))
#define D3_ANIMATION_SLOT_OFFSET 0x178
#else
#define D3_ANIMATION_SLOT_OFFSET 0x484
#endif

/* ADDRESS: GOLDDE 0x00411820 */
/* ADDRESS: GOLD 0x00411b00 */
int __cdecl d3_ClearSlotAnimation(char* p, int a2)
{
	int i;
	char* q;
	int e;

	for (i = 0; i < 3; i++) {
		q = *(char**) (p + 0x1ec);
		if (q != 0) {
			e = *(int*) (q + i * 0x7c + D3_ANIMATION_SLOT_OFFSET);
			if (e != 0 && strcmpi(e, a2) == 0) {
				d3_RemoveObjectAnimation(*(char**) (p + 0x1ec) + 0xf4, a2);
				d3_InvalidateSubTreeFlags(p, 0);
			}
		}
	}
	return 1;
}
