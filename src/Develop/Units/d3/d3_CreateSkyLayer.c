#include "Develop/Units/m_alloc/m_alloc.h"
void* d3_LoadOrReuseTexture(int name, unsigned int style, int flags, int control);
void d3_LoadTextureSurfaceTl(void* texture);

/* Offsets of the layer list head in its owner and of the link, style and alpha in a layer */
#ifdef REBREW_GOLD
#define SKY_LAYERS 0xac0
#define SKY_NEXT 0x28
#define SKY_STYLE 0x20
#define SKY_ALPHA 0x24
#else
#define SKY_LAYERS 0x24
#define SKY_NEXT 0x20
#define SKY_STYLE 0x24
#define SKY_ALPHA 0x28
#endif
#ifdef REBREW_GOLD
void d3_LoadTextureSurface(void* texture, int selector);
#define d3_LoadTextureSurfaceTl(texture) d3_LoadTextureSurface(texture, 0)
#endif

/* ADDRESS: GOLDTL 0x00459870 */
/* ADDRESS: GOLDDETL 0x0044f030 */
/* ADDRESS: GOLD 0x0045d870 */
/* ADDRESS: GOLDDE 0x0045d880 */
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

	node = 0;
	if (sceneObject != 0 && textureName != 0) {
		node = m_alloc(0x2c, "d3_sky:CreateLayer");
		if (node != 0) {
			*node = a4;
			node[1] = a5;
			node[2] = 0;
			node[6] = a6;
			node[5] = a7;
			*((char*) node + SKY_ALPHA) = textureFlags;
			*((char*) node + SKY_ALPHA + 1) = textureFlags;
			node[3] = 0x3f800000;
			node[4] = 0;
			node[SKY_STYLE / 4] = textureFlags;
			v3 = (int) d3_LoadOrReuseTexture(textureName, textureFlags, 0, 0);
			node[7] = v3;
			if (v3 != 0) {
				d3_LoadTextureSurfaceTl((void*) v3);
			}
			if (insertAtHead == 0) {
				node[SKY_NEXT / 4] = 0;
				if (*(int*) (sceneObject + SKY_LAYERS) != 0) {
					tail = (int*) *(int*) (sceneObject + SKY_LAYERS);
					while (*(int**) ((char*) tail + SKY_NEXT) != 0) {
						tail = (int*) *(int*) ((char*) tail + SKY_NEXT);
					}
					*(int**) ((char*) tail + SKY_NEXT) = (int*) node;
				}
				else {
					*(int**) (sceneObject + SKY_LAYERS) = (int*) node;
				}
			}
			else {
				node[SKY_NEXT / 4] = *(unsigned int*) (sceneObject + SKY_LAYERS);
				*(int**) (sceneObject + SKY_LAYERS) = (int*) node;
			}
		}
	}
	return node;
}
