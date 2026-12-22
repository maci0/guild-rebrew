#pragma optimize("y", off)
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#include "Develop/Units/Msx/sb_sample_bank.h"
extern char* sb_BankListHead;
extern char str_pct_lang[];    /* %lang */
extern char str_sbs_Compile[]; /* sbs_Compile */

int sb_ReleaseSampleBank(char*);
char* sbs_CalcCompiledSize(void);
int sbs_ExtractBaseName(char*, char*, int);
int sbs_GetAudioFormat(char*);
int sbs_ReadSampleFile(char*, char*);
int sbs_CalcSetDataSize(char*);
int sbs_CountRootSamples(void);
int sbs_CountSets(void);
int sbs_CountSetEntries(char*);
char* m_alloc(char*, char*);
int sbs_UpdateSampleSizes(char*);

/* ADDRESS: GOLDTL 0x004248a0 */
int sbs_Compile(char* name)
{
	char buf[0x100];
	SB_SAMPLE_BLOCK_HEADER* p;
	SB_SAMPLE_BLOCK_HEADER* group;
	char* node;
	char* set;
	char* text;
	char* m;
	char* root;
	int result;
	int n1;
	int step;
	int offset;
	int count;
	int n2;
	int sum;
	int index;

	result = 0;
	count = 0;
	offset = 0;
	sum = 0;
	sb_ReleaseSampleBank(0);
	if (sbs_BankManager != 0) {
		n1 = sbs_CountRootSamples();
		n2 = sbs_CountSets();
		if (sbs_UpdateSampleSizes(name) == -1) {
			return -1;
		}
		text = sbs_CalcCompiledSize();
		root = m_alloc(text, str_sbs_Compile);
		if (root != 0) {
			sb_BankListHead = root;
			MemUsed += (int) text;
			step = 0x144;
			/* Reviewed original operand-homed fill (inline fill/copy block). */
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (sb_BankListHead);
				int fill_len_ = (int) (step);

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
				mov edi, sb_BankListHead ; edi = destination
				mov ebx, step            ; ebx = byte count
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
			strncpy(sb_BankListHead, sbs_BankManager, 0x32);
			((SB_SAMPLE_BANK*) sb_BankListHead)->sample_count = n2 + n1;
			((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots = (SB_BANK_SAMPLE_SLOT*) (root + 0x144);
			offset = (n2 + n1) * 0x40 + 0x144;
			if (n1 != 0) {
				node = *(char**) (sbs_BankManager + 0x38);
				while (node != 0 && result == 0) {
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].sample_type = 1;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].bank_file_offset = offset;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].loaded_payload = 0;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].last_play_tick = 0;
					p = (SB_SAMPLE_BLOCK_HEADER*) (root + offset);
					result = sbs_ExtractBaseName(
						node,
						((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].sample_name,
						0x32
					);
					if (result == 0) {
						p->sample_size_or_entries.s32 = *(int*) (node + 0x100);
						p->type_or_variation_count.u8 = sbs_GetAudioFormat(node);
						if (p->type_or_variation_count.u8 != 0) {
							p->sample_data_or_group_size.vp = root + offset + 0xc;
							strcpy(buf, node);
							if ((m = strstr(buf, str_pct_lang)) != 0) {
								*m = 0;
								strcat(buf, name);
								strcat(buf, node + (m - buf) + 5);
							}
							result = sbs_ReadSampleFile(buf, (char*) p);
							if (result == 0) {
								offset += *(int*) (node + 0x100) + 0xc;
							}
						}
						else {
							result = -1;
						}
					}
					count++;
					node = *(char**) (node + 0x104);
				}
			}
			if (n2 != 0) {
				set = *(char**) (sbs_BankManager + 0x3c);
				while (set != 0 && result == 0) {
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].sample_type = 2;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].bank_file_offset = offset;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].loaded_payload = 0;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].last_play_tick = 0;
					group = (SB_SAMPLE_BLOCK_HEADER*) (root + offset);
					group->type_or_variation_count.s32 = sbs_CountSetEntries(set);
					group->sample_data_or_group_size.s32 = sbs_CalcSetDataSize(set);
					strncpy(((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].sample_name, set, 0x32);
					offset += 0xc;
					if (group->type_or_variation_count.s32 != 0) {
						sum = 0;
						index = 0;
						group->sample_size_or_entries.p = root + offset;
						node = *(char**) (set + 0x38);
						while (node != 0 && result == 0) {
							((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
								.type_or_variation_count.u8 = sbs_GetAudioFormat(node);
							if (((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
									.type_or_variation_count.u8 != 0) {
								((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
									.sample_size_or_entries.s32 = *(int*) (node + 0x100);
								((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
									.sample_data_or_group_size.vp =
									root + group->type_or_variation_count.s32 * 12 + sum + offset;
								sum += *(int*) (node + 0x100);
								strcpy(buf, node);
								if ((m = strstr(buf, str_pct_lang)) != 0) {
									*m = 0;
									strcat(buf, name);
									strcat(buf, node + (m - buf) + 5);
								}
								result = sbs_ReadSampleFile(
									buf,
									(char*) &((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
								);
							}
							else {
								result = -1;
							}
							index++;
							node = *(char**) (node + 0x104);
						}
						offset += sum + group->type_or_variation_count.s32 * 12;
					}
					count++;
					set = *(char**) (set + 0x3c);
				}
			}
			if (result == -1) {
				sb_ReleaseSampleBank(0);
			}
		}
	}
	else {
		result = -1;
	}
	if (result != -1) {
		result = 0;
	}
	return result;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_6b72b4[2756];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_6b72b4[2700];
#endif
