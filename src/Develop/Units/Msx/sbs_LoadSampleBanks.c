#include "Develop/Units/Msx/sbs_set_record.h"
#pragma optimize("y", off)

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
int sbs_GetFileSize(char*);

/* ADDRESS: GOLDTL 0x00424de0 */
int sbs_LoadSampleBanks(char* sampleListPath, char* languageSuffix)
{
	void* list_file;
	char token_buffer[0x100];
	int result;
	void* last_sample;
	SBS_SET_RECORD* last_set;
	void* sample_set;
	char* token_cursor;

	result = 0;
	last_sample = 0;
	if (sbs_BankManager == 0) {
		list_file = fopen(sampleListPath, "rt");
		if (list_file != 0) {
			sbs_BankManager = m_alloc(0x40, "sbs_Load");

			if (sbs_BankManager != 0) {
				{
					int zero_byte_count = 0x40;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (sbs_BankManager);
						int fill_len_ = (int) (zero_byte_count);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
	__asm {
		mov edi, sbs_BankManager ; edi = destination
		mov ebx, zero_byte_count ; ebx = byte count
		xor eax, eax             ; fill value 0
		lea ecx, [edi+edi*2]     ; ecx = 3 * destination
		and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx             ; bytes left after the head
		jle short L49            ; too short for the aligned path: do it all bytewise
		rep stosb                ; fill one byte at a time
		mov ecx, ebx             ; ecx = bytes after the head
		and ebx, 3               ; ebx = tail bytes
		shr ecx, 2               ; ecx = whole dwords
		rep stosd                ; fill four bytes at a time
	L49:
		add ecx, ebx             ; ecx = remaining bytes
		rep stosb                ; fill one byte at a time
	}
	/* clang-format on */
#endif
				}
				if (fscanf(list_file, "%s", sbs_BankManager) != -1) {
					for (token_cursor = strstr(sbs_BankManager, "~"); token_cursor != 0;
						 token_cursor = strstr(token_cursor + 1, "~")) {
						*token_cursor = 0x20;
					}
					while (result == 0) {
						if (fscanf(list_file, "%s", token_buffer) != -1) {
							if (strcmp(token_buffer, "{EndOfSamples}") == 0) {
								break;
							}
							if (last_sample != 0) {
								*(void**) ((char*) last_sample + 0x104) = m_alloc(0x108, "sbs_Load");
								last_sample = *(void**) ((char*) last_sample + 0x104);
							}
							else {
								last_sample = m_alloc(0x108, "sbs_Load");
								*(void**) (sbs_BankManager + 0x38) = last_sample;
							}
							if (last_sample != 0) {
								{
									int zero_byte_count = 0x108;
#ifdef NOASM
									{
										char* fill_dst_ = (char*) (last_sample);
										int fill_len_ = (int) (zero_byte_count);

										while (fill_len_-- > 0) {
											*fill_dst_++ = 0;
										}
									}
#else
									/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
									/* clang-format off */
		__asm {
			mov edi, last_sample     ; edi = destination
			mov ebx, zero_byte_count ; ebx = byte count
			xor eax, eax             ; fill value 0
			lea ecx, [edi+edi*2]     ; ecx = 3 * destination
			and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx             ; bytes left after the head
			jle short L77            ; too short for the aligned path: do it all bytewise
			rep stosb                ; fill one byte at a time
			mov ecx, ebx             ; ecx = bytes after the head
			and ebx, 3               ; ebx = tail bytes
			shr ecx, 2               ; ecx = whole dwords
			rep stosd                ; fill four bytes at a time
		L77:
			add ecx, ebx             ; ecx = remaining bytes
			rep stosb                ; fill one byte at a time
		}
		/* clang-format on */
#endif
								}
								for (token_cursor = strstr(token_buffer, "~"); token_cursor != 0;
									 token_cursor = strstr(token_cursor + 1, "~")) {
									*token_cursor = 0x20;
								}
								strncpy(last_sample, token_buffer, 0x100);
								token_cursor = strstr(token_buffer, "%lang");
								if (token_cursor != 0) {
									*token_cursor = 0;
									strcat(token_buffer, languageSuffix);
									strcat(token_buffer, (char*) last_sample + (token_cursor - token_buffer) + 5);
								}
								*(int*) ((char*) last_sample + 0x100) = sbs_GetFileSize(token_buffer);
							}
							else {
								result = -1;
								break;
							}
						}
						else {
							result = -1;
							break;
						}
					}
				}
				else {
					result = -1;
				}
				last_set = 0;
				while (result == 0) {
					last_sample = 0;
					if (fscanf(list_file, "%s", token_buffer) != -1) {
						if (strcmp(token_buffer, "{EndOfSampleBank}") == 0) {
							break;
						}
						if (last_set != 0) {
							last_set->next_set.vp = m_alloc(0x40, "sbs_Load");
							sample_set = last_set->next_set.vp;
						}
						else {
							sample_set = m_alloc(0x40, "sbs_Load");
							*(void**) (sbs_BankManager + 0x3c) = sample_set;
						}
						if (sample_set != 0) {
							{
								int zero_byte_count = 0x40;
#ifdef NOASM
								{
									char* fill_dst_ = (char*) (sample_set);
									int fill_len_ = (int) (zero_byte_count);

									while (fill_len_-- > 0) {
										*fill_dst_++ = 0;
									}
								}
#else
								/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
								/* clang-format off */
		__asm {
			mov edi, sample_set      ; edi = destination
			mov ebx, zero_byte_count ; ebx = byte count
			xor eax, eax             ; fill value 0
			lea ecx, [edi+edi*2]     ; ecx = 3 * destination
			and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx             ; bytes left after the head
			jle short L116           ; too short for the aligned path: do it all bytewise
			rep stosb                ; fill one byte at a time
			mov ecx, ebx             ; ecx = bytes after the head
			and ebx, 3               ; ebx = tail bytes
			shr ecx, 2               ; ecx = whole dwords
			rep stosd                ; fill four bytes at a time
		L116:
			add ecx, ebx             ; ecx = remaining bytes
			rep stosb                ; fill one byte at a time
		}
		/* clang-format on */
#endif
							}
							for (token_cursor = strstr(token_buffer, "~"); token_cursor != 0;
								 token_cursor = strstr(token_cursor + 1, "~")) {
								*token_cursor = 0x20;
							}
							strncpy(sample_set, token_buffer, 0x32);
							for (;;) {
								if (fscanf(list_file, "%s", token_buffer) != -1) {
									if (strcmp(token_buffer, "{EndOfVariation}") == 0) {
										break;
									}
									if (last_sample != 0) {
										*(void**) ((char*) last_sample + 0x104) = m_alloc(0x108, "sbs_Load");
										last_sample = *(void**) ((char*) last_sample + 0x104);
									}
									else {
										*(void**) ((char*) sample_set + 0x38) = m_alloc(0x108, "sbs_Load");
										last_sample = *(void**) ((char*) sample_set + 0x38);
									}
									if (last_sample != 0) {
										{
											int zero_byte_count = 0x108;
#ifdef NOASM
											{
												char* fill_dst_ = (char*) (last_sample);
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
				mov edi, last_sample     ; edi = destination
				mov ebx, zero_byte_count ; ebx = byte count
				xor eax, eax             ; fill value 0
				lea ecx, [edi+edi*2]     ; ecx = 3 * destination
				and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx             ; bytes left after the head
				jle short L141           ; too short for the aligned path: do it all bytewise
				rep stosb                ; fill one byte at a time
				mov ecx, ebx             ; ecx = bytes after the head
				and ebx, 3               ; ebx = tail bytes
				shr ecx, 2               ; ecx = whole dwords
				rep stosd                ; fill four bytes at a time
			L141:
				add ecx, ebx             ; ecx = remaining bytes
				rep stosb                ; fill one byte at a time
			}
			/* clang-format on */
#endif
										}
										for (token_cursor = strstr(token_buffer, "~"); token_cursor != 0;
											 token_cursor = strstr(token_cursor + 1, "~")) {
											*token_cursor = 0x20;
										}
										strncpy(last_sample, token_buffer, 0x100);
										token_cursor = strstr(token_buffer, "%lang");
										if (token_cursor != 0) {
											*token_cursor = 0;
											strcat(token_buffer, languageSuffix);
											strcat(
												token_buffer,
												(char*) last_sample + (token_cursor - token_buffer) + 5
											);
										}
										*(int*) ((char*) last_sample + 0x100) = sbs_GetFileSize(token_buffer);
										if (*(int*) ((char*) last_sample + 0x100) != 0) {
											*(int*) (sbs_BankManager + 0x34) += *(int*) ((char*) last_sample + 0x100);
											*(int*) ((char*) sample_set + 0x34) +=
												*(int*) ((char*) last_sample + 0x100);
										}
									}
									else {
										result = -1;
										goto done;
									}
								}
								else {
									result = -1;
									goto done;
								}
							}
							last_set = sample_set;
						}
						else {
							result = -1;
							break;
						}
					}
					else {
						result = -1;
						break;
					}
				}
			}
			else {
				result = -1;
			}
		done:
			fclose(list_file);
			return result;
		}
	}
	return -1;
}
