#include "Develop/Units/m_alloc/m_alloc.h"
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005962c0 */
void d2_DestroyMapDialog(int* obj)
{
	int i;

	d2_DestroyForm(*obj);
	for (i = 0; i < 0x300; i++) {
		if (obj[0x637 + i] != -1) {
			d2_DestroyElement(obj[0x637 + i]);
			obj[0x637 + i] = -1;
		}
	}
	*obj = -1;
}
