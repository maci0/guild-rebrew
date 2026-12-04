#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"

#include "Develop/Units/d2.v1/d2_shape_bank.h"
extern char s_67da58[];

extern void* __cdecl m_alloc(int, char*);
extern void __cdecl m_FreeTracked(void*);
extern void __cdecl d2_AppendShapeToBank(void*, void*);


/* Clones a packed record tree. a1 == 1 selects the copy path; the record
 * header decides whether the clone is placed before or after the base region.
 * a2 == 0 frees the source. Returns 0 for a record without a payload. */
/* ADDRESS: GOLDTL 0x00479660 */
void* __cdecl d2_ConvertShapeBankTo16(D2_SHAPE_BANK* bank, int mode, int keepOriginal)
{
	int size = bank->f_30;
	int sum = 0;
	char* n;
	char* p;
	int total;

	if (size == 0)
		return 0;
	for (total = 0; total < bank->f_2a.u16; total++) {
		sum += *(int*) (((char *) bank) + ((int*) (((char *) bank) + 0x45))[total] + 0x2e);
	}
	if (bank->f_34 == 2 && mode == 1) {
		n = (char*) m_alloc(size - sum, s_67da58);
		memcpy(n, bank, 0x845);
		*(int*) (n + 0x30) = 0;
		*(unsigned char*) (n + 0x34) = 1;
		*(unsigned short*) (n + 0x2a) = 0;
		for (total = 0; total < bank->f_2a.u16; total++) {
			p = (char*) shp_ConvertTo16(((char *) bank) + ((int*) (((char *) bank) + 0x45))[total], 1);
			d2_AppendShapeToBank(p, n);
			if (p)
				m_FreeTracked(p);
		}
		if (bank->f_3e != 0) {
			*(int*) (n + 0x3e) = *(int*) (n + 0x30);
			memcpy(n + *(int*) (n + 0x30), ((char *) bank) + bank->f_3e,
				bank->f_43 * 8);
		}
		if (keepOriginal == 0)
			m_FreeTracked(bank);
		return n;
	}
	if (bank->f_34 != 0 || mode != 1)
		return bank;
	n = (char*) m_alloc(size + sum, s_67da58);
	memcpy(n, bank, 0x845);
	*(int*) (n + 0x30) = 0;
	*(unsigned char*) (n + 0x34) = 1;
	*(unsigned short*) (n + 0x2a) = 0;
	for (total = 0; total < bank->f_2a.u16; total++) {
		p = (char*) shp_ConvertTo16(((char *) bank) + ((int*) (((char *) bank) + 0x45))[total], 1);
		d2_AppendShapeToBank(p, n);
		if (p)
			m_FreeTracked(p);
	}
	if (bank->f_3e != 0) {
		*(int*) (n + 0x3e) = *(int*) (n + 0x30);
		memcpy(n + *(int*) (n + 0x30), ((char *) bank) + bank->f_3e,
			bank->f_43 * 8);
	}
	if (keepOriginal == 0)
		m_FreeTracked(bank);
	return n;
}
