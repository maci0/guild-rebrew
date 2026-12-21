#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_shape_bank.h"

#include <string.h>
extern char s_67da58[];

extern void* m_alloc(int, char*);
extern void m_FreeTracked(void*);
typedef struct Shape Shape;
typedef struct Bank Bank;
int d2_AppendShapeToBank(Shape* shape, Bank* bank);

/* Clones a packed record tree. a1 == 1 selects the copy path; the record
 * header decides whether the clone is placed before or after the base region.
 * a2 == 0 frees the source. Returns 0 for a record without a payload. */
/* ADDRESS: GOLDTL 0x00479660 */
/* ADDRESS: GOLDDE 0x0047c410 */
void* d2_ConvertShapeBankTo16(D2_SHAPE_BANK* bank, int mode, int keepOriginal)
{
	int _t312;
	char* p;
	int total;
	int size = 0;
	int sum = 0;
	D2_SHAPE_BANK* n;

	size = bank->f_30;
	if (size == 0) {
		return 0;
	}
	for (total = 0; total < bank->f_2a; total++) {
		sum += *(int*) (((char*) bank) + ((int*) (((char*) bank) + 0x45))[total] + 0x2e);
	}
	if (bank->f_34 == 2 && mode == 1) {
		n = m_alloc(size - sum, s_67da58);
		memcpy(n, bank, 0x845);
		n->f_30 = 0;
		n->f_34 = 1;
		n->f_2a = 0;
		for (total = 0; total < bank->f_2a; total++) {
			p = (char*) shp_ConvertTo16(((char*) bank) + ((int*) (((char*) bank) + 0x45))[total], 1);
			d2_AppendShapeToBank(p, n);
			if (p) {
				m_FreeTracked(p);
			}
		}
		if (bank->f_3e != 0) {
			n->f_3e = n->f_30;
			memcpy(((char*) n) + n->f_30, ((char*) bank) + bank->f_3e, bank->f_43 * 8);
		}
		if (keepOriginal == 0) {
			m_FreeTracked(bank);
		}
		return n;
	}
	if (bank->f_34 != 0 || mode != 1) {
		return bank;
	}
	n = m_alloc(sum + size, s_67da58);
	memcpy(n, bank, 0x845);
	n->f_30 = 0;
	n->f_34 = 1;
	n->f_2a = 0;
	for (total = 0; total < bank->f_2a; total++) {
		_t312 = ((char*) bank) + ((int*) (((char*) bank) + 0x45))[total];
		p = (char*) shp_ConvertTo16(_t312, 1);
		d2_AppendShapeToBank(p, n);
		if (p) {
			m_FreeTracked(p);
		}
	}
	if (bank->f_3e != 0) {
		n->f_3e = n->f_30;
		memcpy(((char*) n) + n->f_30, ((char*) bank) + bank->f_3e, bank->f_43 * 8);
	}
	if (keepOriginal == 0) {
		m_FreeTracked(bank);
	}
	return n;
}
