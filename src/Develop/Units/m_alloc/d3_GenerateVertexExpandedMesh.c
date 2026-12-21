#include "Develop/Units/m_alloc/m_alloc.h"

#include <math.h>
extern char str_d3io_GenerateVertexExpandedMesh_PointRef[42];
extern char str_d3io_StockObjectIndices[24];

typedef struct {
	float u;
	float v;
} D3_UV_PAIR;

/* SIZE 0x38 */
typedef struct {
	D3_UV_PAIR uv[3];
	int idx[3];
	int mat;
	int tex;
	int n[3];
} D3_MESH_FACE;

typedef struct {
	char pad0[0x40];
	void* verts;
	int nverts;
	D3_MESH_FACE* faces;
	int nfaces;
	char pad50[0x240];
	int total;
	D3_UV_PAIR* uvs;
	unsigned short* indices;
	int* vrepeat;
} D3_MESH_OBJ;

extern char str_d3io_StockObjectVertexRepeat[29];
extern char str_d3io_StockObjectUV[19];
/* ADDRESS: GOLDTL 0x0044a9f0 */
/* ADDRESS: GOLDDETL 0x00440fd0 */
void d3_GenerateVertexExpandedMesh(D3_MESH_OBJ* mesh)
{
	int* counts;
	int* repeat;
	int* list;
	int* p;
	int maxRefsPerVertex;
	int vertexIndex;
	int faceIndex;
	int cornerIndex;
	int i;
	int j;
	int referenceCount;
	int total;
	int packedReference;
	int otherReference;
	int faceIndexFromReference;
	int cornerReference;
	int uvIndex;
	int stride;
	int otherFaceIndex;
	int otherCornerIndex;
	unsigned short* ip;

	counts = m_alloc(mesh->nverts * 4, str_d3io_GenerateVertexExpandedMesh_PointRef);
	mesh->indices = m_alloc(mesh->nfaces * 6, str_d3io_StockObjectIndices);
	for (faceIndex = 0; faceIndex < mesh->nfaces; faceIndex++) {
		for (cornerIndex = 0; cornerIndex < 3; cornerIndex++) {
			mesh->indices[faceIndex * 3 + cornerIndex] = mesh->faces[faceIndex].idx[cornerIndex];
		}
	}
	for (faceIndex = 0; faceIndex < mesh->nfaces; faceIndex++) {
		for (cornerIndex = 0; cornerIndex < 3; cornerIndex++) {
			counts[mesh->faces[faceIndex].idx[cornerIndex]]++;
		}
	}
	maxRefsPerVertex = 0;
	for (vertexIndex = 0; vertexIndex < mesh->nverts; vertexIndex++) {
		maxRefsPerVertex = maxRefsPerVertex <= counts[vertexIndex] ? counts[vertexIndex] : maxRefsPerVertex;
	}
	maxRefsPerVertex++;
	m_FreeTracked(counts);
	repeat = m_alloc(mesh->nverts * maxRefsPerVertex * 4, str_d3io_GenerateVertexExpandedMesh_PointRef);
	cornerReference = 0;
	for (faceIndex = 0; faceIndex < mesh->nfaces; faceIndex++) {
		for (cornerIndex = 0; cornerIndex < 3; cornerIndex++) {
			repeat
				[mesh->faces[faceIndex].idx[cornerIndex] * maxRefsPerVertex + 1 +
				 repeat[mesh->faces[faceIndex].idx[cornerIndex] * maxRefsPerVertex]] = cornerReference | 0x40000000;
			repeat[mesh->faces[faceIndex].idx[cornerIndex] * maxRefsPerVertex]++;
			cornerReference++;
		}
	}
	total = 0;
	list = repeat;
	for (vertexIndex = 0; vertexIndex < mesh->nverts; vertexIndex++) {
		referenceCount = list[0];
		total += referenceCount;
		if (referenceCount > 0) {
			p = list + 1;
			i = 1;
			do {
				packedReference = *p;
				faceIndexFromReference = (packedReference & 0x3ffffff) / 3;
				cornerReference = (packedReference & 0x3ffffff) % 3;
				if (packedReference & 0x40000000) {
					counts = p + 1;
					for (j = i + 1; j < list[0]; j++, counts++) {
						otherReference = *counts;
						if (otherReference & 0x40000000) {
							otherFaceIndex = (otherReference & 0x3ffffff) / 3;
							otherCornerIndex = (otherReference & 0x3ffffff) % 3;
							if ((float) fabs(
									mesh->faces[faceIndexFromReference].uv[cornerReference].u -
									mesh->faces[otherFaceIndex].uv[otherCornerIndex].u
								) <= 9.99999975e-05f &&
								(float) fabs(
									mesh->faces[faceIndexFromReference].uv[cornerReference].v -
									mesh->faces[otherFaceIndex].uv[otherCornerIndex].v
								) <= 9.99999975e-05f) {
								*counts = otherReference & 0x3fffffff;
								total--;
							}
						}
					}
				}
				p++;
				i++;
			} while (i < list[0]);
		}
		list += maxRefsPerVertex;
	}
	if (total <= mesh->nverts) {
		total = mesh->nverts;
	}
	mesh->uvs = m_alloc(total * 8, str_d3io_StockObjectUV);
	mesh->vrepeat = m_alloc(mesh->nverts * 4, str_d3io_StockObjectVertexRepeat);
	list = repeat;
	uvIndex = 0;
	stride = maxRefsPerVertex * 4;
	for (vertexIndex = 0; vertexIndex < mesh->nverts; vertexIndex++) {
		i = 0;
		if (list[0] > 0) {
			p = list + 1;
			do {
				packedReference = *p;
				faceIndexFromReference = (packedReference & 0x3ffffff) / 3;
				cornerReference = (packedReference & 0x3ffffff) % 3;
				if (packedReference & 0x40000000) {
					mesh->uvs[uvIndex].u = mesh->faces[faceIndexFromReference].uv[cornerReference].u;
					mesh->uvs[uvIndex].v = mesh->faces[faceIndexFromReference].uv[cornerReference].v;
					if (mesh->vrepeat[vertexIndex] > 0) {
						for (cornerIndex = 0; cornerIndex < mesh->nfaces * 3; cornerIndex++) {
							ip = &mesh->indices[cornerIndex];
							otherReference = *ip & 0xffff;
							if (otherReference >= uvIndex) {
								(*ip)++;
							}
							else if (otherReference == uvIndex - mesh->vrepeat[vertexIndex]) {
								if ((float) fabs(
										mesh->faces[cornerIndex / 3].uv[cornerIndex % 3].u - mesh->uvs[uvIndex].u
									) <= 9.99999975e-05f &&
									(float) fabs(
										mesh->faces[cornerIndex / 3].uv[cornerIndex % 3].v - mesh->uvs[uvIndex].v
									) <= 9.99999975e-05f) {
									*ip = uvIndex;
								}
							}
						}
					}
					mesh->vrepeat[vertexIndex]++;
					uvIndex++;
				}
				i++;
				p++;
			} while (i < list[0]);
		}
		list = (int*) ((char*) list + stride);
	}
	mesh->total = total;
	m_FreeTracked(repeat);
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")
