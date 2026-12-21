#include "Develop/Units/m_alloc/hp_prod_entry.h"

extern char str_hp_AddProdSetting[];

char* hp_LookupProdEntry(char*);
char* m_alloc(int, char*);
int rand(void);
void hp_UpdateProdSetting(char*, char*);

/* 0x5b1b10 must be defined in this file ahead of 0x5b1b30: the original
 * compiler knew the callee leaves edx intact and pushed the reused `a`
 * from edx after the call. With only a prototype it reloads from the frame. */

/* ADDRESS: GOLDTL 0x005b1b10 */
/* ADDRESS: GOLDDETL 0x00596510 */
/* ADDRESS: GOLDDE 0x005a8540 */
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
/* ADDRESS: GOLDDETL 0x00596530 */
/* ADDRESS: GOLDDE 0x005a8560 */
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
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (p);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, p           ; edi = destination
				mov ebx, n           ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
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
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (p);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, p           ; edi = destination
				mov ebx, n           ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L2         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L2:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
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
/* ADDRESS: GOLDDETL 0x0071db98 */
HP_PROD_ENTRY* hp_ProdEntryList;
