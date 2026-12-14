#include "Develop/DieGildeAddOn/loadsave/hp_prod_entry.h"

extern HP_PROD_ENTRY* hp_ProdEntryList;

/* ADDRESS: GOLD 0x0062c284 */
/* ADDRESS: GOLDTL 0x006ab3f4 */
/* ADDRESS: GOLDDE 0x0065553c */
char str_hp_AddProdSetting[] = "hp_AddProdSetting";

char* hp_LookupProdEntry(char*);
char* m_alloc(int, char*);
int rand(void);
void hp_UpdateProdSetting(char*, char*);

/* 0x5b1b10 must be defined in this file ahead of 0x5b1b30: the original
 * compiler knew the callee leaves edx intact and pushed the reused `a`
 * from edx after the call. With only a prototype it reloads from the frame. */

/* ADDRESS: GOLDTL 0x005b1b10 */
/* ADDRESS: GOLDDE 0x00596510 */
char* hp_FindProdSetting(int id)
{
	char* p;

	p = (char*) hp_ProdEntryList;
	while (p != 0) {
		if (*(int*) p == id) {
			return p + 0xc;
		}
		p = *(char**) (p + 0x48);
	}
	return 0;
}

/* Both zero-fills are the original's hand-written block-fill prelude; no
 * msvc6 C memset spelling emits it (archived docs/codegen-walls.md section 6b). */
/* ADDRESS: GOLDTL 0x005b1b30 */
/* ADDRESS: GOLDDE 0x00596530 */
char* hp_AddProdSetting(char* a)
{
	char* p;
	char* r;

	if (hp_ProdEntryList == 0) {
		if (hp_LookupProdEntry(a) == 0) {
			return 0;
		}
		p = m_alloc(0x4c, str_hp_AddProdSetting);
		if (p != 0) {
			int n;

			n = 0x4c;
			__asm {
				mov edi, p
				mov ebx, n
				xor eax, eax
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short L1
				rep stosb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep stosd
			L1:
				add ecx, ebx
				rep stosb
			}
			*(int*) p = *(int*) (a + 1);
			*(int*) (p + 4) = rand();
			*(float*) (p + 0x44) = 1.0f;
			hp_UpdateProdSetting(a, p);
			hp_ProdEntryList = (HP_PROD_ENTRY*) p;
			return p + 0xc;
		}
	}
	else {
		r = hp_FindProdSetting(*(int*) (a + 1));
		if (r != 0) {
			return r;
		}
		if (hp_LookupProdEntry(a) == 0) {
			return 0;
		}
		p = m_alloc(0x4c, str_hp_AddProdSetting);
		if (p == 0) {
			return 0;
		}
		{
			int n;

			n = 0x4c;
			__asm {
				mov edi, p
				mov ebx, n
				xor eax, eax
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short L2
				rep stosb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep stosd
			L2:
				add ecx, ebx
				rep stosb
			}
			*(int*) p = *(int*) (a + 1);
			*(int*) (p + 4) = rand();
			*(float*) (p + 0x44) = 1.0f;
			hp_UpdateProdSetting(a, p);
			*(char**) (p + 0x48) = (char*) hp_ProdEntryList;
			hp_ProdEntryList = (HP_PROD_ENTRY*) p;
			return p + 0xc;
		}
	}
	return 0;
}
/* ADDRESS: GOLDTL 0x00774a78 */
/* ADDRESS: GOLD 0x006f26c0 */
/* ADDRESS: GOLDDE 0x0071db98 */
HP_PROD_ENTRY* hp_ProdEntryList;
