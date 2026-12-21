#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/m_alloc/m_alloc.h"
struct D3_MESH_COM_IFACE;

/* SIZE 0xc */
struct D3_MESH_COM_VTBL {
	long(__stdcall* QueryInterface)(struct D3_MESH_COM_IFACE*, void*, void**);
	unsigned long(__stdcall* AddRef)(struct D3_MESH_COM_IFACE*);
	unsigned long(__stdcall* Release)(struct D3_MESH_COM_IFACE*);
};

/* SIZE 0x4 */
struct D3_MESH_COM_IFACE {
	struct D3_MESH_COM_VTBL* vtbl;
};

extern unsigned long d3_LastReleaseRefCount;

void d3_ReleaseTexture(char*);

/* ADDRESS: GOLDTL 0x0044a120 */
/* ADDRESS: GOLDDETL 0x00440800 */
void d3_ReleaseAGFMesh(char* e)
{
	char* p;
	int i;

	if (--*(int*) (e + 0x1e0) > 0) {
		return;
	}
	*(int*) (*(int*) (e + 0x1f8) + 0x1fc) = *(int*) (e + 0x1fc);
	*(int*) (*(int*) (e + 0x1fc) + 0x1f8) = *(int*) (e + 0x1f8);
	i = 0;
	if (*(int*) (e + 0x1e4) > 0) {
		do {
			p = ((char**) ((D3_MESH*) e)->textures)[i];
			if (p != 0) {
				d3_ReleaseTexture(p);
			}
			i++;
		} while (i < *(int*) (e + 0x1e4));
	}
	m_FreeTracked(*(void**) (e + 0x200));
	*(int*) (e + 0x200) = 0;
	m_FreeTracked(((D3_MESH*) e)->textures);
	((D3_MESH*) e)->textures = 0;
	p = ((D3_MESH*) e)->originalMesh;
	if (p != 0) {
		d3_LastReleaseRefCount = (*(struct D3_MESH_COM_IFACE**) &p)->vtbl->Release((struct D3_MESH_COM_IFACE*) p);
		((D3_MESH*) e)->originalMesh = 0;
	}
	m_FreeTracked(*(void**) (e + 0x27c));
	*(int*) (e + 0x27c) = 0;
	m_FreeTracked(*(void**) (e + 0x280));
	*(int*) (e + 0x280) = 0;
	m_FreeTracked(((D3_MESH*) e)->faceTextureIndices);
	((D3_MESH*) e)->faceTextureIndices = 0;
	m_FreeTracked(((D3_MESH*) e)->faceCornerUVs);
	((D3_MESH*) e)->faceCornerUVs = 0;
	if ((*(unsigned char*) (e + 0x2a1) & 2) != 0) {
		p = ((D3_MESH*) e)->blendedMesh;
		if (p != 0) {
			d3_LastReleaseRefCount = (*(struct D3_MESH_COM_IFACE**) &p)->vtbl->Release((struct D3_MESH_COM_IFACE*) p);
			((D3_MESH*) e)->blendedMesh = 0;
		}
		m_FreeTracked(((D3_MESH*) e)->vertexIdPairs);
		((D3_MESH*) e)->vertexIdPairs = 0;
		m_FreeTracked(((D3_MESH*) e)->meshVertexData);
		((D3_MESH*) e)->meshVertexData = 0;
		m_FreeTracked(((D3_MESH*) e)->cellVertexCounts);
		((D3_MESH*) e)->cellVertexCounts = 0;
	}
	m_FreeTracked(e);
}
