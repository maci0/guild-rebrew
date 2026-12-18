/* Builds the stock-object D3DX mesh: copies positions, attributes and indices
 * into the locked buffers, welds and optimizes it, then clones it to FVF 0x112. */

#include "Develop/Units/d3/d3_mesh.h"

#include <string.h>
typedef unsigned short u16;
typedef unsigned char u8;

long __stdcall D3DXCreateMeshFVF(int a, int b, int c, int d, int e, int* f);
long __stdcall D3DXWeldVertices(void* mesh, void* eps, int* adj_in, int* adj_out, int* face_remap, void** vert_remap);
void* m_alloc(int size, char* tag);
void m_FreeTracked(void* p);
extern void* d3_Direct3DDevice8;
extern unsigned long d3_LastReleaseRefCount;

typedef long(__stdcall* LockFn)(void*, int, void*);
typedef long(__stdcall* UnlockFn)(void*);

/* ADDRESS: GOLDTL 0x0044aec0 */
/* ADDRESS: GOLDDETL 0x004414a0 */
int d3_BuildStockObjectMesh(D3_MESH* o)
{
	int** mesh;
	int i;
	int j;
	int k;
	int* buf;
	int* vb;
	u16* ib;
	int eps[11];
	int r;
	int fill_len;
	void* fill_dst;

	r = 0;
	if (D3DXCreateMeshFVF(
			o->triangleCount,
			o->triangleCount * 3,
			0x110,
			0x112,
			(int) d3_Direct3DDevice8,
			(int*) &mesh
		) < 0) {
		return r;
	}
	o->vertexPositions = m_alloc(o->vertexCount * 0xc, "d3io:StockObjectVertices");
	for (i = 0; i < o->vertexCount; i++) {
		((int*) o->vertexPositions)[i * 3 + 0] = ((int*) (o->f_40 + i * 0x18))[0];
		((int*) o->vertexPositions)[i * 3 + 1] = ((int*) (o->f_40 + i * 0x18))[1];
		((int*) o->vertexPositions)[i * 3 + 2] = ((int*) (o->f_40 + i * 0x18))[2];
	}
	o->triangleIndices = m_alloc(o->triangleCount * 6, "d3io:Indices");
	if (((LockFn) (*mesh)[0x58 / 4])(mesh, 0, &buf) >= 0) {
		for (i = 0; i < o->triangleCount; i++) {
			buf[i] = *(int*) (o->f_48 + i * 0x38 + 0x28);
			for (j = 0; j < 3; j++) {
				((u16*) o->triangleIndices)[i * 3 + j] = *(u16*) (o->f_48 + i * 0x38 + 0x18 + j * 4);
			}
		}
		((UnlockFn) (*mesh)[0x5c / 4])(mesh);
	}
	if (((LockFn) (*mesh)[0x38 / 4])(mesh, 0, &vb) >= 0) {
		for (i = 0; i < o->triangleCount; i++) {
			for (j = 0; j < 3; j++) {
				k = *(int*) (o->f_48 + i * 0x38 + 0x18 + j * 4);
				vb[(i * 3 + j) * 8 + 0] = *(int*) (o->f_40 + k * 0x18 + 0x00);
				vb[(i * 3 + j) * 8 + 1] = *(int*) (o->f_40 + k * 0x18 + 0x04);
				vb[(i * 3 + j) * 8 + 2] = *(int*) (o->f_40 + k * 0x18 + 0x08);
				vb[(i * 3 + j) * 8 + 3] = *(int*) (o->f_40 + k * 0x18 + 0x0c);
				vb[(i * 3 + j) * 8 + 4] = *(int*) (o->f_40 + k * 0x18 + 0x10);
				vb[(i * 3 + j) * 8 + 5] = *(int*) (o->f_40 + k * 0x18 + 0x14);
				vb[(i * 3 + j) * 8 + 6] = *(int*) (o->f_48 + i * 0x38 + j * 8);
				vb[(i * 3 + j) * 8 + 7] = *(int*) (o->f_48 + i * 0x38 + j * 8 + 4);
			}
		}
		((UnlockFn) (*mesh)[0x3c / 4])(mesh);
	}
	if (((LockFn) (*mesh)[0x40 / 4])(mesh, 0, &ib) >= 0) {
		for (i = 0; i < o->triangleCount; i++) {
			for (j = 0; j < 3; j++) {
				ib[i * 3 + j] = (i * 3 + j);
			}
		}
		((UnlockFn) (*mesh)[0x44 / 4])(mesh);
	}
	buf = m_alloc(o->triangleCount * 0xc, "d3io:Adjacency");
	fill_len = sizeof(eps);
	fill_dst = eps;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill_dst);
		int fill_len_ = (int) (fill_len);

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
        mov edi, fill_dst       ; edi = destination
        mov ebx, fill_len       ; ebx = byte count
        xor eax, eax            ; fill value 0
        lea ecx, [edi+edi*2]    ; ecx = 3 * destination
        and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx            ; bytes left after the head
        jle short eps_fill_done ; too short for the aligned path: do it all bytewise
        rep stosb               ; fill one byte at a time
        mov ecx, ebx            ; ecx = bytes after the head
        and ebx, 3              ; ebx = tail bytes
        shr ecx, 2              ; ecx = whole dwords
        rep stosd               ; fill four bytes at a time
    eps_fill_done:
        add ecx, ebx            ; ecx = remaining bytes
        rep stosb               ; fill one byte at a time
	}
	/* clang-format on */
#endif
	D3DXWeldVertices(mesh, eps, 0, buf, 0, 0);
	((long(__stdcall*)(void*, int, int*, int*, int*, void**))(*mesh)[0x64 / 4])(mesh, 0x6000000, buf, 0, 0, 0);
	m_FreeTracked(buf);
	buf = 0;
	((long(__stdcall*)(void*, int, int, int, int*))(*mesh)[0x28 / 4])(mesh, 0x660, 0x112, (int) d3_Direct3DDevice8, &r);
	d3_LastReleaseRefCount = ((UnlockFn) (*mesh)[8 / 4])(mesh);
	return r;
}
