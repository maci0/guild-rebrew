#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern char str_sbs_AddSample[14];

char* sbs_FindRootSample(char* sample_name);
int* sbs_GetLastRootSample(void);
long sbs_GetFileSize(char* path);

/* ADDRESS: GOLDTL 0x00424420 */
unsigned int sbs_AddSample(char* sample_path)
{
	SBS_SAMPLE_ENTRY* last_sample;
	char* new_sample;
	long file_size;

	if (sbs_BankManager == 0) {
		return 0xffffffff;
	}
	if (sbs_FindRootSample(sample_path) != 0) {
		return 0xffffffff;
	}
	last_sample = (SBS_SAMPLE_ENTRY*) sbs_GetLastRootSample();
	if (last_sample != 0) {
		new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), str_sbs_AddSample);
		last_sample->next_sample = new_sample;
		if (new_sample != 0) {
			int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
			char* clear_target = new_sample;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (clear_target);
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
				mov edi, clear_target ; edi = destination
				mov ebx, clear_bytes  ; ebx = byte count
				xor eax, eax          ; fill value 0
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short Fill0       ; too short for the aligned path: do it all bytewise
				rep stosb             ; fill one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep stosd             ; fill four bytes at a time
			Fill0:
				add ecx, ebx          ; ecx = remaining bytes
				rep stosb             ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(
				((SBS_SAMPLE_ENTRY*) last_sample->next_sample)->sample_name,
				sample_path,
				sizeof(last_sample->sample_name)
			);
			file_size = sbs_GetFileSize(sample_path);
			((SBS_SAMPLE_ENTRY*) last_sample->next_sample)->file_size_bytes = file_size;
			((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
				((SBS_SAMPLE_ENTRY*) last_sample->next_sample)->file_size_bytes;
			sbs_BankCount = sbs_BankCount + 1;
			return 0;
		}
	}
	else {
		new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), str_sbs_AddSample);
		((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p = new_sample;
		new_sample = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p;
		if (new_sample != 0) {
			int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
			char* clear_target = new_sample;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (clear_target);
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
				mov edi, clear_target ; edi = destination
				mov ebx, clear_bytes  ; ebx = byte count
				xor eax, eax          ; fill value 0
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short Fill1       ; too short for the aligned path: do it all bytewise
				rep stosb             ; fill one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep stosd             ; fill four bytes at a time
			Fill1:
				add ecx, ebx          ; ecx = remaining bytes
				rep stosb             ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(
				((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p)->sample_name,
				sample_path,
				sizeof(last_sample->sample_name)
			);
			file_size = sbs_GetFileSize(sample_path);
			((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p)->file_size_bytes = file_size;
			((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
				((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p)->file_size_bytes;
			sbs_BankCount = sbs_BankCount + 1;
			return 0;
		}
	}
	return 0xffffffff;
}
