#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef struct D3_MESH_INTERFACE D3_MESH_INTERFACE;

/* SIZE 0x60 */
typedef struct {
	void* entries[24];
} D3_MESH_VTABLE;

struct D3_MESH_INTERFACE {
	D3_MESH_VTABLE* vtable;
};

typedef long(__stdcall* D3_MESH_LOCK_METHOD)(D3_MESH_INTERFACE* m, int flags, void** out);
typedef long(__stdcall* D3_MESH_UNLOCK_METHOD)(D3_MESH_INTERFACE* m);

long __stdcall D3DXCreateMeshFVF(int nfaces, int nverts, int opts, int fvf, void* dev, D3_MESH_INTERFACE** out);

/* ADDRESS: GOLDDETL 0x0042e9d0 */
D3_MESH_INTERFACE* d3_CreateObjectMesh(char* e)
{
	D3_MESH_INTERFACE* m;
	void* vb;
	void* ib;
	void* src;
	int n;
	int n2;
	void* src2;

	D3DXCreateMeshFVF(*(int*) (e + 0x4c), *(int*) (e + 0x290), 0x6c0, 0x112, d3_Direct3DDevice8, &m);
	if (((D3_MESH_LOCK_METHOD) m->vtable->entries[22])(m, 0, &ib) >= 0) {
		n = *(int*) (e + 0x4c) * 4;
		src = ((D3_MESH*) e)->faceTextureIndices;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (ib);
			const char* copy_src_ = (const char*) (src);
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
			mov edi, ib          ; edi = destination
			mov esi, src         ; esi = source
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
		((D3_MESH_UNLOCK_METHOD) m->vtable->entries[23])(m);
	}
	if (((D3_MESH_LOCK_METHOD) m->vtable->entries[16])(m, 0, &vb) >= 0) {
		n2 = *(int*) (e + 0x4c) * 6;
		src2 = ((D3_MESH*) e)->meshVertexData;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (vb);
			const char* copy_src_ = (const char*) (src2);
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
			mov edi, vb          ; edi = destination
			mov esi, src2        ; esi = source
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
		((D3_MESH_UNLOCK_METHOD) m->vtable->entries[17])(m);
	}
	return m;
}
