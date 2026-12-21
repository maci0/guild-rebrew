/* clang-format off */
#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
/* clang-format on */
extern char str_d3_AddObjectDrawData[21];
#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
void d3_ResetObjectAnimationContext(unsigned char*, int);

/* ADDRESS: GOLD 0x0043cfb0 */
/* ADDRESS: GOLDDE 0x0043cfb0 */
void d3_AddObjectDrawData(D3_OBJECT_VIEW_GOLD* o)
{
	int i;

	if (o->f_1ec.p == 0) {
		o->f_1ec.p = m_alloc(0x970, str_d3_AddObjectDrawData);
		for (i = 0; i <= 3; ++i) {
			d3_ResetObjectAnimationContext((unsigned char*) (o->f_1ec.p + i * 0x198 + 0xf4), (int) o);
		}
		for (i = 0; i < 4; ++i) {
			*(int*) (o->f_1ec.p + i * 0x80 + 0x76c) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x770) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x774) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x758) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x754) = 0;
		}
		*(unsigned char*) (o->f_1ec.p + 0x96c) = 0;
		*o->f_1ec.ip = 0;
		*(int*) (o->f_1ec.p + 0x960) = 0;
		*(int*) (o->f_1ec.p + 0x964) = 0;
		*(int*) (o->f_1ec.p + 0x968) = 0;
		*(int*) (o->f_1ec.p + 0x954) = 0;
		*(float*) (o->f_1ec.p + 0x958) = 1.0f;
		*(int*) (o->f_1ec.p + 0x95c) = 0;
		*(int*) (o->f_1ec.p + 0xb0) = -1;
		*(unsigned char*) (o->f_1ec.p + 0x96d) |= 0x40;
	}
}
#else
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern char str_d3_AddObjectDrawData[];

void* m_alloc(int, void*);

/* ADDRESS: GOLDDETL 0x00432eb0 */
void d3_AddObjectDrawData(D3_OBJECT_VIEW_TL* o)
{
	int i;

	if (o->zeichendaten.p == 0) {
		o->zeichendaten.p = m_alloc(0x1640, str_d3_AddObjectDrawData);
		for (i = 0; i <= 3; i++) {
			d3_ResetMorphExt(o->zeichendaten.p + i * 0x4a4 + 0xf4, (int) (char*) o);
		}
		for (i = 0; i < 4; i++) {
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x13a0) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x13a4) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x13a8) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x138c) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x1384) = 0;
		}
		*(unsigned char*) (o->zeichendaten.p + 0x163c) = 0;
		*o->zeichendaten.ip = 0;
		*(int*) (o->zeichendaten.p + 0x15f4) = 0;
		*(float*) (o->zeichendaten.p + 0x15f8) = 1.0f;
		*(int*) (o->zeichendaten.p + 0xb0) = -1;
		*(unsigned char*) (o->zeichendaten.p + 0x163d) |= 0x40;
	}
}

#endif
