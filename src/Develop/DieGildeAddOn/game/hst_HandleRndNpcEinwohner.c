/* Owned (both targets) by src/Develop/DieGildeAddOn/game/he_SetActionSubject.c. */
extern char gm_EntityIdField[];

void* gm_LookupEntityRecordById(int);
void hst_SplitFormatPrefix(char*, char*, char**, int*);
int atoi(char*);
int hst_IsCandidateUnlisted(int);
int gm_IsSlotActiveBuilding(int);
void io_FormatTextBuffer(void*, int, ...);

/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x20c) and
 * addresses the 0x200 scratch buffer off ebp; section 13 of
 * archived docs/msvc6-c-shapes.md. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049dd30 */
/* ADDRESS: GOLDDE 0x004af8d0 */
int hst_HandleRndNpcEinwohner(int selectionMode, int pairs, int idx, char* text, int out)
{
	char buf[0x200];
	char* entityRecord = 0;
	int wantGender = 0;
	int n = 0x200;
	char* p = buf;
	char* slotCursor;
	int i;
	int parsedOption;
	int flag;

	/* The original's zero-fill is the 24-byte hand-written block-fill prelude
	 * (archived docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b);
	 * recorded C probes did not emit it.  Reproduced as a block-fill with ordinary
	 * named operands. */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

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
	{
		int len;

		hst_SplitFormatPrefix(text, buf, &p, &len);
		if (len != 1) {
			return 0;
		}
		parsedOption = atoi(text + (int) p);
	}
	if (parsedOption < 0 || parsedOption > 2) {
		return 0;
	}
	flag = 1;
	if (parsedOption == 0) {
		flag = 0;
	}
	else {
		wantGender = (parsedOption != 1);
	}
	if (selectionMode == 1) {
		entityRecord = gm_LookupEntityRecordById(*(int*) ((char*) pairs + idx * 8 + 4));
		if (entityRecord == 0 || *(unsigned char*) (entityRecord + 8) <= 0) {
			return 0;
		}
	}
	else {
		i = 0;
		slotCursor = gm_EntityIdField;
		while ((int) slotCursor < (int) (gm_EntityIdField + 0x65400)) {
			if (hst_IsCandidateUnlisted(*(int*) slotCursor) != 0) {
				entityRecord = slotCursor - 4;
				if (flag == 0 || *(unsigned char*) (slotCursor + 5) == wantGender) {
					if (gm_IsSlotActiveBuilding(i) != 0) {
						break;
					}
					entityRecord = 0;
				}
			}
			slotCursor += 0x21c;
			i++;
		}
		if (entityRecord == 0) {
			return 0;
		}
	}
	if (selectionMode == 0) {
		*(int*) ((char*) pairs + idx * 8 + 4) = *(int*) (entityRecord + 4);
	}
	io_FormatTextBuffer((void*) out, (int) buf, *(unsigned short*) entityRecord);
	return 1;
}
