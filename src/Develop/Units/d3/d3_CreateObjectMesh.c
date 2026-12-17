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
		__asm {
			mov edi, ib
			mov esi, src
			mov ebx, n
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L1:
			add ecx, ebx
			rep movsb
		}
		((D3_MESH_UNLOCK_METHOD) m->vtable->entries[23])(m);
	}
	if (((D3_MESH_LOCK_METHOD) m->vtable->entries[16])(m, 0, &vb) >= 0) {
		n2 = *(int*) (e + 0x4c) * 6;
		src2 = ((D3_MESH*) e)->meshVertexData;
		__asm {
			mov edi, vb
			mov esi, src2
			mov ebx, n2
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L2:
			add ecx, ebx
			rep movsb
		}
		((D3_MESH_UNLOCK_METHOD) m->vtable->entries[17])(m);
	}
	return m;
}
