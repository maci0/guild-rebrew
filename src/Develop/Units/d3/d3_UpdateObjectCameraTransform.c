#include "Develop/Units/d3/d3_object.h"
void d3_BuildViewMatrix(char* object, int a, int b, float* output);
void d3_ComposeObserverMatrix(char* obj, char* a, int b, char* m);
float* __stdcall D3DXMatrixMultiply(float* out, const float* a, const float* b);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00439870 */
/* ADDRESS: GOLDDE 0x00439870 */
void d3_UpdateObjectCameraTransform(char* object, char* parent, int force)
{
	float matrix[16];
	char* source;
	char* destination;
	char* source2;
	char* destination2;
	if (!(object[0x212] & 0x80) || (char) force != 0) {
		d3_BuildViewMatrix(object, 0, 0, (float*) (*(char**) (object + 0x1ec) + 8));
		object[0x212] |= 0x80;
	}
	if ((object[0x213] & 1) && (char) force == 0 && *(char**) (*(char**) (object + 0x1ec) + 4) == parent) {
		return;
	}
	if (parent != 0 && !(object[0x210] & 0x80)) {
		force = 0x40;
		source = *(char**) (object + 0x1ec) + 8;
		destination = (char*) matrix;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (destination);
			const char* copy_src_ = (const char*) (source);
			int copy_len_ = (int) (force);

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
			mov edi, destination     ; edi = destination
			mov esi, source          ; esi = source
			mov ebx, force           ; ebx = byte count
			lea ecx, [edi+edi*2]     ; ecx = 3 * destination
			and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx             ; bytes left after the head
			jle short first_copy_end ; too short for the aligned path: do it all bytewise
			rep movsb                ; copy one byte at a time
			mov ecx, ebx             ; ecx = bytes after the head
			and ebx, 3               ; ebx = tail bytes
			shr ecx, 2               ; ecx = whole dwords
			rep movsd                ; copy four bytes at a time
		first_copy_end:
			add ecx, ebx             ; ecx = remaining bytes
			rep movsb                ; copy one byte at a time
		}
		/* clang-format on */
#endif
		matrix[12] = matrix[12] - *(float*) (parent + 0x4c);
		matrix[13] = matrix[13] - *(float*) (parent + 0x50);
		matrix[14] = matrix[14] - *(float*) (parent + 0x54);
		matrix[12] = matrix[12] - *(float*) (parent + 0x78);
		matrix[13] = matrix[13] - *(float*) (parent + 0x7c);
		matrix[14] = matrix[14] - *(float*) (parent + 0x80);
		d3_MultiplyAffineMatrices(matrix, (float*) (parent + 0x18c), (float*) (*(char**) (object + 0x1ec) + 0x48));
	}
	else {
		force = 0x40;
		source2 = *(char**) (object + 0x1ec) + 8;
		destination2 = *(char**) (object + 0x1ec) + 0x48;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (destination2);
			const char* copy_src_ = (const char*) (source2);
			int copy_len_ = (int) (force);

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
			mov edi, destination2     ; edi = destination
			mov esi, source2          ; esi = source
			mov ebx, force            ; ebx = byte count
			lea ecx, [edi+edi*2]      ; ecx = 3 * destination
			and ecx, 3                ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx              ; bytes left after the head
			jle short second_copy_end ; too short for the aligned path: do it all bytewise
			rep movsb                 ; copy one byte at a time
			mov ecx, ebx              ; ecx = bytes after the head
			and ebx, 3                ; ebx = tail bytes
			shr ecx, 2                ; ecx = whole dwords
			rep movsd                 ; copy four bytes at a time
		second_copy_end:
			add ecx, ebx              ; ecx = remaining bytes
			rep movsb                 ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	*(char**) (*(char**) (object + 0x1ec) + 4) = parent;
	object[0x213] |= 1;
}
#else
/* ADDRESS: GOLDTL 0x00438100 */
/* ADDRESS: GOLDDETL 0x00431350 */
void d3_UpdateObjectCameraTransform(char* obj, char* cam, char force)
{
	float m[16];
	int n;
	char* s;
	float* d;
	int n2;
	char* s2;
	char* d2;

	if (!(obj[0x216] & 0x20) || force) {
		d3_ComposeObserverMatrix(obj, 0, 0, *(char**) (obj + 0x1ec) + 8);
		obj[0x216] |= 0x20;
	}
	if ((obj[0x216] & 0x40) && !force && *(char**) (*(char**) (obj + 0x1ec) + 4) == cam) {
		return;
	}
	if (cam != 0 && !(obj[0x214] & 0x20)) {
		n = 0x40;
		s = *(char**) (obj + 0x1ec) + 8;
		d = m;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (d);
			const char* copy_src_ = (const char*) (s);
			int copy_len_ = (int) (n);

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
			mov edi, d           ; edi = destination
			mov esi, s           ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
		m[12] -= *(float*) (cam + 0x4c);
		m[13] -= *(float*) (cam + 0x50);
		m[14] -= *(float*) (cam + 0x54);
		m[12] -= *(float*) (cam + 0x78);
		m[13] -= *(float*) (cam + 0x7c);
		m[14] -= *(float*) (cam + 0x80);
		D3DXMatrixMultiply((float*) (*(char**) (obj + 0x1ec) + 0x48), m, (float*) (cam + 0x18c));
	}
	else {
		n2 = 0x40;
		s2 = *(char**) (obj + 0x1ec) + 8;
		d2 = *(char**) (obj + 0x1ec) + 0x48;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (d2);
			const char* copy_src_ = (const char*) (s2);
			int copy_len_ = (int) (n2);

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
			mov edi, d2          ; edi = destination
			mov esi, s2          ; esi = source
			mov ebx, n2          ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	*(char**) (*(char**) (obj + 0x1ec) + 4) = cam;
	obj[0x216] |= 0x40;
}
#endif
