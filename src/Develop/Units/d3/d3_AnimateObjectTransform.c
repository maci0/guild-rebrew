


typedef struct
{
	float a;
	float b;
	float c;
} Vec3;
// SIZE 0xc

#include "Develop/Units/d3/d3_animation.h"

/* ADDRESS: GOLDDE 0x00411580 */
void __cdecl d3_AnimateObjectTransform(char* a1, Vec3* a2, Vec3* a3, int a4, int a5)
{
	d3_AnimateObjectToTransform(a1, a2->a, a2->b, a2->c, a3->a, a3->b, a3->c, a4, a5);
}
