/* Locks, clears and re-creates the render surfaces of the 64 tile records
 * that start at object offset 0x244, then flushes the tile cache. */

/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
/* clang-format on */

extern void* d3_Direct3DDevice8;
extern unsigned long d3_LastReleaseRefCount;

long __stdcall D3DXCreateMeshFVF(int a0, int a1, int a2, int a3, char* a4, char* a5);

/* ADDRESS: GOLDTL 0x0043b990 */
/* ADDRESS: GOLDDETL 0x00434740 */
void d3_RebuildFloorMeshes(char* terrainObject)
{
	char* rec;
	char* start;
	char* q;
	char* srf2;
	void* buf;
	int i;
	int j;
	int k;
	int n;
	int m;

	start = terrainObject + 0x244;
	i = 8;
	do {
		rec = start;
		j = 8;
		do {
			if (*(unsigned char*) (rec + 0x18) != 0 && *(int*) rec == 0) {
				(*(void(__stdcall**)(void*, int, int, int, int, void*))(*(char**) d3_Direct3DDevice8 + 0x5c))(
					d3_Direct3DDevice8,
					*(int*) (rec + 8) * 6 * 4,
					0x208,
					0x142,
					0,
					rec
				);
			}
			q = rec - 0x190;
			k = 8;
			do {
				n = *(int*) q;
				if (n != 0) {
					d3_LastReleaseRefCount = (*(int(__stdcall**)(int))(*(int*) n + 8))(n);
					*(int*) q = 0;
				}
				n = *(int*) (q + 0x18);
				if ((unsigned int) n > 0) {
					m = *(int*) (q + 0xc);
					if ((unsigned int) m > 0) {
						D3DXCreateMeshFVF(n, m, 0x6c0, 0x142, (char*) d3_Direct3DDevice8, q);

						(*(void(__stdcall**)(void*, int, void**))(*(int*) *(int*) q + 0x40))(*(void**) q, 0, &buf);
						{
							int copy_count;
							void* copy_src;

							copy_count = *(int*) (q + 0x18) * 6;
							copy_src = *(void**) (q - 8);
#ifdef NOASM
							{
								char* copy_dst_ = (char*) (buf);
								const char* copy_src_ = (const char*) (copy_src);
								int copy_len_ = (int) (copy_count);

								while (copy_len_-- > 0) {
									*copy_dst_++ = *copy_src_++;
								}
							}
#else
							/* Block copy: copy ebx bytes from esi to edi:
							 * bytewise up to a 4-byte destination boundary,
							 * then dwords, then the tail. Inputs: edi
							 * destination, esi source, ebx byte count.
							 * Clobbers ebx, ecx, esi and edi; the compiler
							 * saves the ebx, esi and edi it sees used. Asm
							 * because the original likely used an inline asm
							 * copy macro, and no MSVC 6 memcpy spelling emits
							 * this sequence (docs/handwritten-asm.md). */
							/* clang-format off */
							__asm {
								mov edi, buf            ; edi = destination
								mov esi, copy_src       ; esi = source
								mov ebx, copy_count     ; ebx = byte count
								lea ecx, [edi+edi*2]    ; ecx = 3 * destination
								and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
								sub ebx, ecx            ; bytes left after the head
								jle short L_copy_0x18_6 ; too short for the aligned path: do it all bytewise
								rep movsb               ; copy one byte at a time
								mov ecx, ebx            ; ecx = bytes after the head
								and ebx, 3              ; ebx = tail bytes
								shr ecx, 2              ; ecx = whole dwords
								rep movsd               ; copy four bytes at a time
							L_copy_0x18_6:
								add ecx, ebx            ; ecx = remaining bytes
								rep movsb               ; copy one byte at a time
							}
							/* clang-format on */
#endif
						}
						(*(void(__stdcall**)(void*))(*(int*) *(int*) q + 0x44))(*(void**) q);
					}
				}
				srf2 = q + 4;
				if (*(int*) srf2 != 0) {
					d3_LastReleaseRefCount = (*(int(__stdcall**)(int))(*(int*) *(int*) srf2 + 8))(*(int*) srf2);
					*(int*) srf2 = 0;
				}
				n = *(int*) (q + 0x1c);
				if ((unsigned int) n > 0) {
					m = *(int*) (q + 0x10);
					if ((unsigned int) m > 0) {
						D3DXCreateMeshFVF(n, m, 0x6c0, 0x142, (char*) d3_Direct3DDevice8, srf2);

						(*(void(__stdcall**)(void*, int, void**))(*(int*) *(int*) srf2 + 0x40))(
							*(void**) srf2,
							0,
							&buf
						);
						{
							int copy_count;
							void* copy_src;

							copy_count = *(int*) (q + 0x1c) * 6;
							copy_src = *(void**) (q - 4);
#ifdef NOASM
							{
								char* copy_dst_ = (char*) (buf);
								const char* copy_src_ = (const char*) (copy_src);
								int copy_len_ = (int) (copy_count);

								while (copy_len_-- > 0) {
									*copy_dst_++ = *copy_src_++;
								}
							}
#else
							/* Block copy: copy ebx bytes from esi to edi:
							 * bytewise up to a 4-byte destination boundary,
							 * then dwords, then the tail. Inputs: edi
							 * destination, esi source, ebx byte count.
							 * Clobbers ebx, ecx, esi and edi; the compiler
							 * saves the ebx, esi and edi it sees used. Asm
							 * because the original likely used an inline asm
							 * copy macro, and no MSVC 6 memcpy spelling emits
							 * this sequence (docs/handwritten-asm.md). */
							/* clang-format off */
							__asm {
								mov edi, buf            ; edi = destination
								mov esi, copy_src       ; esi = source
								mov ebx, copy_count     ; ebx = byte count
								lea ecx, [edi+edi*2]    ; ecx = 3 * destination
								and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
								sub ebx, ecx            ; bytes left after the head
								jle short L_copy_0x1c_6 ; too short for the aligned path: do it all bytewise
								rep movsb               ; copy one byte at a time
								mov ecx, ebx            ; ecx = bytes after the head
								and ebx, 3              ; ebx = tail bytes
								shr ecx, 2              ; ecx = whole dwords
								rep movsd               ; copy four bytes at a time
							L_copy_0x1c_6:
								add ecx, ebx            ; ecx = remaining bytes
								rep movsb               ; copy one byte at a time
							}
							/* clang-format on */
#endif
						}
						(*(void(__stdcall**)(void*))(*(int*) *(int*) srf2 + 0x44))(*(void**) srf2);
						if (*(int*) (q - 0x14) != 0) {
							void* buf2;

							(*(void(__stdcall**)(void*, int, void**))(*(int*) *(int*) srf2 + 0x58))(
								*(void**) srf2,
								0x2000,
								&buf2
							);
							{
								int copy_count;
								void* copy_src;

								copy_count = *(int*) (q + 0x1c) * 4;
								copy_src = *(void**) (q - 0x14);
#ifdef NOASM
								{
									char* copy_dst_ = (char*) (buf2);
									const char* copy_src_ = (const char*) (copy_src);
									int copy_len_ = (int) (copy_count);

									while (copy_len_-- > 0) {
										*copy_dst_++ = *copy_src_++;
									}
								}
#else
								/* Block copy: copy ebx bytes from esi to edi:
								 * bytewise up to a 4-byte destination
								 * boundary, then dwords, then the tail.
								 * Inputs: edi destination, esi source, ebx
								 * byte count. Clobbers ebx, ecx, esi and edi;
								 * the compiler saves the ebx, esi and edi it
								 * sees used. Asm because the original likely
								 * used an inline asm copy macro, and no MSVC 6
								 * memcpy spelling emits this sequence
								 * (docs/handwritten-asm.md). */
								/* clang-format off */
								__asm {
									mov edi, buf2           ; edi = destination
									mov esi, copy_src       ; esi = source
									mov ebx, copy_count     ; ebx = byte count
									lea ecx, [edi+edi*2]    ; ecx = 3 * destination
									and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
									sub ebx, ecx            ; bytes left after the head
									jle short L_copy_0x1c_4 ; too short for the aligned path: do it all bytewise
									rep movsb               ; copy one byte at a time
									mov ecx, ebx            ; ecx = bytes after the head
									and ebx, 3              ; ebx = tail bytes
									shr ecx, 2              ; ecx = whole dwords
									rep movsd               ; copy four bytes at a time
								L_copy_0x1c_4:
									add ecx, ebx            ; ecx = remaining bytes
									rep movsb               ; copy one byte at a time
								}
								/* clang-format on */
#endif
							}
							(*(void(__stdcall**)(void*))(*(int*) *(int*) srf2 + 0x5c))(*(void**) srf2);
						}
					}
				}
				q += 0x34;
			} while (--k);
			rec += 0x1f4;
		} while (--j);
		start = rec;
	} while (--i);
	d3_UpdateFloorLighting(terrainObject);
}
