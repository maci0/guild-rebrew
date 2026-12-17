#include "Develop/Units/m_alloc/m_alloc.h"
void* d3_LoadOrReuseTexture(int name, unsigned int style, int flags, int control);
void d3_LoadTextureSurfaceTl(void* texture);

extern char str_d3_sky_CreateLayer[19];

/* ADDRESS: GOLDTL 0x00459870 */
/* ADDRESS: GOLDDETL 0x0044f030 */
unsigned int* d3_CreateSkyLayer(
	char* sceneObject,
	unsigned int insertAtHead,
	int textureName,
	unsigned int textureFlags,
	unsigned int a4,
	unsigned int a5,
	unsigned int a6,
	unsigned int a7
)
{
	unsigned int* node;
	int v3;
	int* tail;
	int* nx;

	node = 0;
	if (sceneObject != 0 && textureName != 0) {
		node = m_alloc(0x2c, (const char*) str_d3_sky_CreateLayer);
		if (node != 0) {
			*node = a4;
			node[1] = a5;
			node[2] = 0;
			node[6] = a6;
			node[5] = a7;
			*((char*) node + 0x28) = textureFlags;
			*((char*) node + 0x29) = textureFlags;
			node[3] = 0x3f800000;
			node[4] = 0;
			node[9] = textureFlags;
			v3 = (int) d3_LoadOrReuseTexture(textureName, textureFlags, 0, 0);
			node[7] = v3;
			if (v3 != 0) {
				d3_LoadTextureSurfaceTl((void*) v3);
			}
			if (insertAtHead == 0) {
				node[8] = 0;
				if (*(int*) (sceneObject + 0x24) != 0) {
					tail = (int*) *(int*) (sceneObject + 0x24);
					while (*(int**) ((char*) tail + 0x20) != 0) {
						tail = (int*) *(int*) ((char*) tail + 0x20);
					}
					*(int**) ((char*) tail + 0x20) = (int*) node;
				}
				else {
					*(int**) (sceneObject + 0x24) = (int*) node;
				}
			}
			else {
				node[8] = *(unsigned int*) (sceneObject + 0x24);
				*(int**) (sceneObject + 0x24) = (int*) node;
			}
		}
	}
	return node;
}
