#pragma optimize("y", off)
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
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
	char* p;
	char* node;
	char* child;
	char* text;
	char* m;
	int result;
	int n1;
	int step;
	int offset;
	int count;
	int root;
	int n2;
	int sum;

	result = 0;
	count = 0;
	sb_ReleaseSampleBank(0);
	if (sbs_BankManager != 0) {
		n1 = sbs_CountRootSamples();
		n2 = sbs_CountSets();
		if (sbs_UpdateSampleSizes(name) == -1) {
			return -1;
		}
		text = sbs_CalcCompiledSize();
		root = (int) m_alloc(text, str_sbs_Compile);
		if (root != 0) {
			sb_BankListHead = (char*) root;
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
			offset = root + step;
			*(int*) (sb_BankListHead + 0x134) = n1 + n2;
			*(char**) (sb_BankListHead + 0x138) = (char*) offset;
			offset = ((n1 + n2) << 6) + step;
			if (n1 != 0) {
				node = *(char**) (sbs_BankManager + 0x38);
				if (node != 0) {
					n1 = 0;
					if (result == 0) {
						do {
							*(*(char**) (sb_BankListHead + 0x138) + n1 + 0x36) = 1;
							*(int*) (*(char**) (sb_BankListHead + 0x138) + n1 + 0x3c) = 0;
							*(int*) (*(char**) (sb_BankListHead + 0x138) + n1 + 0x38) = 0;
							*(int*) (*(char**) (sb_BankListHead + 0x138) + n1) = offset;
							p = (char*) (root + offset);
							result = sbs_ExtractBaseName(node, *(char**) (sb_BankListHead + 0x138) + n1 + 4, 0x32);
							if (result == 0) {
								*(int*) (p + 4) = *(int*) (node + 0x100);
								*p = sbs_GetAudioFormat(node);
								if (*p != 0) {
									*(char**) (p + 8) = (char*) (root + offset + 0xc);
									strcpy(buf, node);
									if ((m = strstr(buf, str_pct_lang)) != 0) {
										*m = 0;
										strcat(buf, name);
										strcat(buf, &node[5 + (m - buf)]);
									}
									result = sbs_ReadSampleFile(buf, p);
									if (result == 0) {
										offset = offset + *(int*) (node + 0x100) + 0xc;
									}
								}
								else {
									result = -1;
								}
							}
							count++;
							n1 += 0x40;
							node = *(char**) (node + 0x104);
						} while (node != 0 && result == 0);
					}
				}
			}
			if (n2 != 0) {
				node = *(char**) (sbs_BankManager + 0x3c);
				if (node != 0) {
					n2 = count << 6;
					do {
						if (result != 0) {
							break;
						}
						*(*(char**) (sb_BankListHead + 0x138) + n2 + 0x36) = 2;
						*(int*) (*(char**) (sb_BankListHead + 0x138) + n2) = offset;
						*(int*) (*(char**) (sb_BankListHead + 0x138) + n2 + 0x38) = 0;
						*(int*) (*(char**) (sb_BankListHead + 0x138) + n2 + 0x3c) = 0;
						p = (char*) (root + offset);
						*(int*) p = sbs_CountSetEntries(node);
						*(int*) (p + 8) = sbs_CalcSetDataSize(node);
						strncpy(*(char**) (sb_BankListHead + 0x138) + n2 + 4, node, 0x32);
						offset += 0xc;
						if (*(int*) p != 0) {
							sum = 0;
							*(int*) (p + 4) = root + offset;
							child = *(char**) (node + 0x38);
							if (child != 0) {
								n1 = 0;
								if (result == 0) {
									do {
										*(char*) (*(int*) (p + 4) + n1) = sbs_GetAudioFormat(child);
										if (*(char*) (*(int*) (p + 4) + n1) != 0) {
											*(int*) (*(int*) (p + 4) + n1 + 4) = *(int*) (child + 0x100);
											*(int*) (*(int*) (p + 4) + n1 + 8) = root + *(int*) p * 12 + sum + offset;
											sum += *(int*) (child + 0x100);
											strcpy(buf, child);
											if ((m = strstr(buf, str_pct_lang)) != 0) {
												*m = 0;
												strcat(buf, name);
												strcat(buf, &child[5 + (m - buf)]);
											}
											result = sbs_ReadSampleFile(buf, (char*) (*(int*) (p + 4) + n1));
										}
										else {
											result = -1;
										}
										child = *(char**) (child + 0x104);
										n1 += 0xc;
									} while (child != 0 && result == 0);
								}
							}
							offset += sum + *(int*) p * 12;
						}
						n2 += 0x40;
						node = *(char**) (node + 0x3c);
					} while (node != 0);
				}
			}
			if (result == -1) {
				sb_ReleaseSampleBank(0);
			}
			else {
				result = 0;
			}
		}
		else {
			result = 0;
		}
	}
	else {
		result = -1;
	}
	return result;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_6b72b4[2756];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_6b72b4[2700];
#endif
