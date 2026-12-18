#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>
extern char str_sbs_AddSampleToV[17];

#include "Develop/Units/m_alloc/m_alloc.h"
char* sbs_FindSet(int set_name_address);
long sbs_GetFileSize(char* path);

#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x00424270 */
unsigned int sbs_AddSampleToSet(unsigned int set_name_address, char* sample_path)
{
	char* new_sample;
	char* last_sample;
	char* sample_set;

	sample_set = sbs_FindSet(set_name_address);
	if (sample_set) {
		if (!sbs_FindSetSample(set_name_address, (const char*) sample_path)) {
			last_sample = sbs_GetLastSetSample(set_name_address);

			if (last_sample) {
				new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), str_sbs_AddSampleToV);
				((SBS_SAMPLE_ENTRY*) last_sample)->next_sample = new_sample;
				if (((SBS_SAMPLE_ENTRY*) last_sample)->next_sample) {
					int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
					char* clear_target = new_sample;
					/* Native fill core at 0x4242e4-0x424304. */
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (clear_target);
						int fill_len_ = (int) (clear_bytes);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
			mov edi, clear_target ; edi = destination
			mov ebx, clear_bytes  ; ebx = byte count
			xor eax, eax          ; fill value 0
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short L1          ; too short for the aligned path: do it all bytewise
			rep stosb             ; fill one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep stosd             ; fill four bytes at a time
		L1:
			add ecx, ebx          ; ecx = remaining bytes
			rep stosb             ; fill one byte at a time
					}
					/* clang-format on */
#endif
					strncpy(
						((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->sample_name,
						sample_path,
						0x100
					);
					((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->file_size_bytes =
						sbs_GetFileSize(sample_path);
					((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->file_size_bytes;
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->file_size_bytes;
					sbs_BankCount++;
					return 0;
				}
			}
			else {
				new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), str_sbs_AddSampleToV);
				((SBS_SET_RECORD*) sample_set)->first_sample.p = new_sample;
				if (((SBS_SET_RECORD*) sample_set)->first_sample.p) {
					int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
					char* clear_target = new_sample;
					/* Native fill core at 0x424389-0x4243a9. */
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (clear_target);
						int fill_len_ = (int) (clear_bytes);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
			mov edi, clear_target ; edi = destination
			mov ebx, clear_bytes  ; ebx = byte count
			xor eax, eax          ; fill value 0
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short L2          ; too short for the aligned path: do it all bytewise
			rep stosb             ; fill one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep stosd             ; fill four bytes at a time
		L2:
			add ecx, ebx          ; ecx = remaining bytes
			rep stosb             ; fill one byte at a time
					}
					/* clang-format on */
#endif
					strncpy(
						((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->sample_name,
						sample_path,
						0x100
					);
					((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->file_size_bytes =
						sbs_GetFileSize(sample_path);
					((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->file_size_bytes;
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->file_size_bytes;
					sbs_BankCount++;
					return 0;
				}
			}
		}
	}
	return 0xffffffff;
}
