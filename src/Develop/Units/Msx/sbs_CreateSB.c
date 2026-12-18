#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern char str_sbs_CreateSB[];
int sbs_DestroySB(void);

/* ADDRESS: GOLDTL 0x00423d50 */
int sbs_CreateSB(char* root_set_name)
{
	int clear_bytes;

	sbs_DestroySB();
	if (sbs_BankManager == 0 && root_set_name != 0) {
		sbs_BankManager = m_alloc(sizeof(SBS_SET_RECORD), str_sbs_CreateSB);
		if (sbs_BankManager != 0) {
			clear_bytes = sizeof(SBS_SET_RECORD);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (sbs_BankManager);
				int fill_len_ = (int) (clear_bytes);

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
				mov edi, sbs_BankManager ; edi = destination
				mov ebx, clear_bytes     ; ebx = byte count
				xor eax, eax             ; fill value 0
				lea ecx, [edi+edi*2]     ; ecx = 3 * destination
				and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx             ; bytes left after the head
				jle short L1             ; too short for the aligned path: do it all bytewise
				rep stosb                ; fill one byte at a time
				mov ecx, ebx             ; ecx = bytes after the head
				and ebx, 3               ; ebx = tail bytes
				shr ecx, 2               ; ecx = whole dwords
				rep stosd                ; fill four bytes at a time
			L1:
				add ecx, ebx             ; ecx = remaining bytes
				rep stosb                ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(
				((SBS_SET_RECORD*) sbs_BankManager)->set_name,
				root_set_name,
				sizeof(((SBS_SET_RECORD*) sbs_BankManager)->set_name)
			);
			sbs_BankCount++;
			return 0;
		}
	}
	return -1;
}
