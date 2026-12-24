#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_shape_bank.h"

#include <string.h>

extern void* m_alloc(int, char*);
extern void m_FreeTracked(void*);
typedef struct Shape Shape;
typedef struct Bank Bank;
int d2_AppendShapeToBank(Shape* shape, Bank* bank);

/*
 * Copies a shape bank with every shape converted to 16 bit. A 24 bit bank
 * (f_34 == 2) shrinks by one byte per pixel, an 8 bit bank (0) grows by one.
 * Any other bank or mode returns the bank itself, a bank without data returns
 * 0. keepOriginal == 0 frees the source bank.
 */
/* ADDRESS: GOLDTL 0x00479660 */
/* ADDRESS: GOLDDE 0x0047c410 */
void* d2_ConvertShapeBankTo16(D2_SHAPE_BANK* bank, int mode, int keepOriginal)
{
	D2_SHAPE_BANK* n;
	char* shape;
	char* p;
	int i;
	int size;
	int sum = 0;

	size = bank->f_30;
	if (size == 0) {
		return 0;
	}
	for (i = 0; i < bank->f_2a; i++) {
		sum += *(int*) ((char*) bank + ((int*) bank->pad_45)[i] + 0x2e);
	}
	/* Both branches choose the size by f_34 again: that use gives size its native register. */
	if (bank->f_34 == 2 && mode == 1) {
		n = m_alloc(bank->f_34 == 2 ? size - sum : size + sum, "d2:shp:NewBank");
		memcpy(n, bank, sizeof(D2_SHAPE_BANK));
		n->f_30 = 0;
		n->f_34 = 1;
		n->f_2a = 0;
		for (i = 0; i < bank->f_2a; i++) {
			shape = (char*) bank + ((int*) bank->pad_45)[i];
			p = (char*) shp_ConvertTo16(shape, 1);
			d2_AppendShapeToBank((Shape*) p, (Bank*) n);
			if (p) {
				m_FreeTracked(p);
			}
		}
		if (bank->f_3e != 0) {
			n->f_3e = n->f_30;
			memcpy((char*) n + n->f_30, (char*) bank + bank->f_3e, bank->f_43 * 8);
		}
		if (keepOriginal == 0) {
			m_FreeTracked(bank);
		}
		return n;
	}
	if (bank->f_34 == 0 && mode == 1) {
		n = m_alloc(bank->f_34 == 2 ? size - sum : size + sum, "d2:shp:NewBank");
		memcpy(n, bank, sizeof(D2_SHAPE_BANK));
		n->f_30 = 0;
		n->f_34 = 1;
		n->f_2a = 0;
		for (i = 0; i < bank->f_2a; i++) {
			shape = (char*) bank + ((int*) bank->pad_45)[i];
			p = (char*) shp_ConvertTo16(shape, 1);
			d2_AppendShapeToBank((Shape*) p, (Bank*) n);
			if (p) {
				m_FreeTracked(p);
			}
		}
		if (bank->f_3e != 0) {
			n->f_3e = n->f_30;
			memcpy((char*) n + n->f_30, (char*) bank + bank->f_3e, bank->f_43 * 8);
		}
		if (keepOriginal == 0) {
			m_FreeTracked(bank);
		}
		return n;
	}
	return bank;
}
