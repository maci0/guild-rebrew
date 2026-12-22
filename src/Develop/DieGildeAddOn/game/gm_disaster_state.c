/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Rec24_99f5a0 gm_DisasterState;

void cm_SendRandomEventState(void* msg);

extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDTL 0x004fb650 */
/* ADDRESS: GOLD 0x004f9190 */
/* ADDRESS: GOLDDETL 0x004e7360 */
/* ADDRESS: GOLDDE 0x004f9190 */
void gm_InitDisasterState(int enabled, int scaleA, int scaleB, int duration)
{
	int buf[10];

	{
		int len;
		char* p;

		len = 0x24;
		p = (char*) buf;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (p);
			const char* copy_src_ = (const char*) (&gm_DisasterState);
			int copy_len_ = (int) (len);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p                       ; edi = destination
			mov esi, offset gm_DisasterState ; esi = source
			mov ebx, len                     ; ebx = byte count
			lea ecx, [edi+edi*2]             ; ecx = 3 * destination
			and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                     ; bytes left after the head
			jle short L1                     ; too short for the aligned path: do it all bytewise
			rep movsb                        ; copy one byte at a time
			mov ecx, ebx                     ; ecx = bytes after the head
			and ebx, 3                       ; ebx = tail bytes
			shr ecx, 2                       ; ecx = whole dwords
			rep movsd                        ; copy four bytes at a time
		L1:
			add ecx, ebx                     ; ecx = remaining bytes
			rep movsb                        ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	buf[9] = 0x696e6974;
	buf[0] = enabled;
	buf[1] = 0;
	buf[2] = (*(int*) &gm_GameTime);
	buf[3] = scaleA;
	buf[4] = scaleB;
	buf[5] = 0;
	buf[6] = duration;
	buf[7] = 0;
	buf[8] = 0;
	cm_SendRandomEventState(buf);
}

/* ADDRESS: GOLDTL 0x004fb6e0 */
void gm_EnableDisasterState(void)
{
	int buf[10];

	{
		int len;
		char* p;

		len = 0x24;
		p = (char*) buf;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (p);
			const char* copy_src_ = (const char*) (&gm_DisasterState);
			int copy_len_ = (int) (len);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p                       ; edi = destination
			mov esi, offset gm_DisasterState ; esi = source
			mov ebx, len                     ; ebx = byte count
			lea ecx, [edi+edi*2]             ; ecx = 3 * destination
			and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                     ; bytes left after the head
			jle short L1                     ; too short for the aligned path: do it all bytewise
			rep movsb                        ; copy one byte at a time
			mov ecx, ebx                     ; ecx = bytes after the head
			and ebx, 3                       ; ebx = tail bytes
			shr ecx, 2                       ; ecx = whole dwords
			rep movsd                        ; copy four bytes at a time
		L1:
			add ecx, ebx                     ; ecx = remaining bytes
			rep movsb                        ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	buf[0] = 1;
	buf[9] = 0x656e626c;
	cm_SendRandomEventState(buf);
}

/* ADDRESS: GOLDTL 0x004fb740 */
void gm_DisableDisasterState(void)
{
	int buf[10];

	{
		int len;
		char* p;

		len = 0x24;
		p = (char*) buf;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (p);
			const char* copy_src_ = (const char*) (&gm_DisasterState);
			int copy_len_ = (int) (len);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p                       ; edi = destination
			mov esi, offset gm_DisasterState ; esi = source
			mov ebx, len                     ; ebx = byte count
			lea ecx, [edi+edi*2]             ; ecx = 3 * destination
			and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                     ; bytes left after the head
			jle short L1                     ; too short for the aligned path: do it all bytewise
			rep movsb                        ; copy one byte at a time
			mov ecx, ebx                     ; ecx = bytes after the head
			and ebx, 3                       ; ebx = tail bytes
			shr ecx, 2                       ; ecx = whole dwords
			rep movsd                        ; copy four bytes at a time
		L1:
			add ecx, ebx                     ; ecx = remaining bytes
			rep movsb                        ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	buf[0] = 0;
	buf[9] = 0x6473626c;
	cm_SendRandomEventState(buf);
}

/* ADDRESS: GOLDTL 0x004fbc90 */
/* ADDRESS: GOLDDETL 0x004e78e0 */
/* ADDRESS: GOLDDE 0x004f9710 */
int gm_DispatchDisasterCommand(unsigned int* msg)
{
	int len;

	switch (msg[9]) {
	case 0x656e626c:
		gm_DisasterState.head = 1;
		break;
	case 0x6473626c:
		gm_DisasterState.head = 0;
		break;
	case 0x696e6974:
	case 0x73657420:
		len = 0x24;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (&gm_DisasterState);
			const char* copy_src_ = (const char*) (msg);
			int copy_len_ = (int) (len);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, offset gm_DisasterState ; edi = destination
			mov esi, msg                     ; esi = source
			mov ebx, len                     ; ebx = byte count
			lea ecx, [edi+edi*2]             ; ecx = 3 * destination
			and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                     ; bytes left after the head
			jle short L1                     ; too short for the aligned path: do it all bytewise
			rep movsb                        ; copy one byte at a time
			mov ecx, ebx                     ; ecx = bytes after the head
			and ebx, 3                       ; ebx = tail bytes
			shr ecx, 2                       ; ecx = whole dwords
			rep movsd                        ; copy four bytes at a time
		L1:
			add ecx, ebx                     ; ecx = remaining bytes
			rep movsb                        ; copy one byte at a time
		}
		/* clang-format on */
#endif
		break;
	default:
		return 0;
	}
	return 1;
}
