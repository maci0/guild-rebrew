#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern char str_sbs_AddVar[11];

char* sbs_FindSet(char* set_name);

/* ADDRESS: GOLDTL 0x00423e10 */
int sbs_CreateSet(char* set_name)
{
	SBS_SET_RECORD* last_set;
	char* new_set;

	if (sbs_BankManager == 0 || sbs_FindSet(set_name) != 0) {
		return -1;
	}
	last_set = sbs_GetLastSet();
	if (last_set != 0) {
		new_set = m_alloc(sizeof(SBS_SET_RECORD), str_sbs_AddVar);
		last_set->next_set.p = new_set;
		if (new_set != 0) {
			int zero_byte_count = sizeof(SBS_SET_RECORD);
			char* zero_destination = new_set;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (zero_destination);
				int fill_len_ = (int) (zero_byte_count);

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
				mov edi, zero_destination ; edi = destination
				mov ebx, zero_byte_count  ; ebx = byte count
				xor eax, eax              ; fill value 0
				lea ecx, [edi+edi*2]      ; ecx = 3 * destination
				and ecx, 3                ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx              ; bytes left after the head
				jle short L34             ; too short for the aligned path: do it all bytewise
				rep stosb                 ; fill one byte at a time
				mov ecx, ebx              ; ecx = bytes after the head
				and ebx, 3                ; ebx = tail bytes
				shr ecx, 2                ; ecx = whole dwords
				rep stosd                 ; fill four bytes at a time
			L34:
				add ecx, ebx              ; ecx = remaining bytes
				rep stosb                 ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(last_set->next_set.p, set_name, sizeof(last_set->set_name));
			sbs_BankCount++;
			return 0;
		}
	}
	else {
		char* zero_destination;
		new_set = m_alloc(sizeof(SBS_SET_RECORD), str_sbs_AddVar);
		zero_destination = new_set;
		if (new_set != 0) {
			int zero_byte_count = sizeof(SBS_SET_RECORD);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (zero_destination);
				int fill_len_ = (int) (zero_byte_count);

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
				mov edi, zero_destination ; edi = destination
				mov ebx, zero_byte_count  ; ebx = byte count
				xor eax, eax              ; fill value 0
				lea ecx, [edi+edi*2]      ; ecx = 3 * destination
				and ecx, 3                ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx              ; bytes left after the head
				jle short L44             ; too short for the aligned path: do it all bytewise
				rep stosb                 ; fill one byte at a time
				mov ecx, ebx              ; ecx = bytes after the head
				and ebx, 3                ; ebx = tail bytes
				shr ecx, 2                ; ecx = whole dwords
				rep stosd                 ; fill four bytes at a time
			L44:
				add ecx, ebx              ; ecx = remaining bytes
				rep stosb                 ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(new_set, set_name, sizeof(last_set->set_name));
			((SBS_SET_RECORD*) sbs_BankManager)->next_set.p = new_set;
			sbs_BankCount++;
			return 0;
		}
	}
	return -1;
}
