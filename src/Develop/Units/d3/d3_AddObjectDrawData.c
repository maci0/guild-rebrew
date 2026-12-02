#ifdef REBREW_GOLD
#include "Develop/Units/m_alloc/m_alloc.h"
void __cdecl d3_ResetObjectAnimationContext(unsigned char*, int);

/* ADDRESS: GOLD 0x0043cfb0 */
void __cdecl d3_AddObjectDrawData(char* o)
{
    int i;

    if (*(char**)(o + 0x1ec) == 0) {
        *(char**)(o + 0x1ec) = m_alloc(0x970, (char*)0x5fb708);
        for (i = 0; i <= 3; ++i) {
            d3_ResetObjectAnimationContext((unsigned char*)(*(char**)(o + 0x1ec) + i * 0x198 + 0xf4), (int)o);
        }
        for (i = 0; i < 4; ++i) {
            *(int*)(*(char**)(o + 0x1ec) + i * 0x80 + 0x76c) = 0;
            *(int*)(*(char**)(o + 0x1ec) + i * 0x80 + 0x770) = 0;
            *(int*)(*(char**)(o + 0x1ec) + i * 0x80 + 0x774) = 0;
            *(int*)(*(char**)(o + 0x1ec) + i * 0x80 + 0x758) = 0;
            *(int*)(*(char**)(o + 0x1ec) + i * 0x80 + 0x754) = 0;
        }
        *(unsigned char*)(*(char**)(o + 0x1ec) + 0x96c) = 0;
        **(int**)(o + 0x1ec) = 0;
        *(int*)(*(char**)(o + 0x1ec) + 0x960) = 0;
        *(int*)(*(char**)(o + 0x1ec) + 0x964) = 0;
        *(int*)(*(char**)(o + 0x1ec) + 0x968) = 0;
        *(int*)(*(char**)(o + 0x1ec) + 0x954) = 0;
        *(float*)(*(char**)(o + 0x1ec) + 0x958) = 1.0f;
        *(int*)(*(char**)(o + 0x1ec) + 0x95c) = 0;
        *(int*)(*(char**)(o + 0x1ec) + 0xb0) = -1;
        *(unsigned char*)(*(char**)(o + 0x1ec) + 0x96d) |= 0x40;
    }
}
#else
#include "Develop/Units/d3/d3_object.h"


extern char g_67a3e4[];

void* __cdecl m_alloc(int, void*);

/* ADDRESS: GOLDDE 0x00432eb0 */
void __cdecl d3_AddObjectDrawData(char* o)
{
	int i;

	if (*(char**) (o + 0x1ec) == 0) {
		*(char**) (o + 0x1ec) = (char*) m_alloc(0x1640, g_67a3e4);
		for (i = 0; i <= 3; i++) {
			d3_ResetMorphExt(*(char**) (o + 0x1ec) + i * 0x4a4 + 0xf4, o);
		}
		for (i = 0; i < 4; i++) {
			*(int*) (*(char**) (o + 0x1ec) + i * 0x9c + 0x13a0) = 0;
			*(int*) (*(char**) (o + 0x1ec) + i * 0x9c + 0x13a4) = 0;
			*(int*) (*(char**) (o + 0x1ec) + i * 0x9c + 0x13a8) = 0;
			*(int*) (*(char**) (o + 0x1ec) + i * 0x9c + 0x138c) = 0;
			*(int*) (*(char**) (o + 0x1ec) + i * 0x9c + 0x1384) = 0;
		}
		*(unsigned char*) (*(char**) (o + 0x1ec) + 0x163c) = 0;
		**(int**) (o + 0x1ec) = 0;
		*(int*) (*(char**) (o + 0x1ec) + 0x15f4) = 0;
		*(float*) (*(char**) (o + 0x1ec) + 0x15f8) = 1.0f;
		*(int*) (*(char**) (o + 0x1ec) + 0xb0) = -1;
		*(unsigned char*) (*(char**) (o + 0x1ec) + 0x163d) |= 0x40;
	}
}

#endif
