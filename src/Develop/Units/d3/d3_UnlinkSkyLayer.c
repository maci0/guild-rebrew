/* GOLD twin of GOLDTL d3_RemoveSkyLayer: the list head is owner+0xac0 (GOLDTL 0x24)
 * and the next link n+0x28 (GOLDTL 0x20). */

/* clang-format off */
#include "Develop/Units/d3/client_scene_resources.h"
/* clang-format on */
void m_FreeTracked(void*);

/* ADDRESS: GOLDDE 0x0045d800 */
void d3_RemoveSkyLayer(char* owner, char* n)
{
	char* p;

	if (owner == 0 || n == 0) {
		return;
	}
	p = *(char**) (owner + 0xac0);
	if (p == n) {
		*(char**) (owner + 0xac0) = *(char**) (n + 0x28);
	}
	else {
		while (p != 0 && *(char**) (p + 0x28) != n) {
			p = *(char**) (p + 0x28);
		}
		if (p != 0 && *(char**) (p + 0x28) == n) {
			*(char**) (p + 0x28) = *(char**) (n + 0x28);
		}
	}
	d3_ReleaseTexture(*(SCENE_RESOURCE**) (n + 0x1c));
	m_FreeTracked(n);
}

void* m_alloc(int, int);

/* ADDRESS: GOLDDE 0x0045d880 */
void* d3_CreateSkyLayer(
	char* owner,
	int prepend,
	const char* texName,
	unsigned int style,
	unsigned int u0,
	unsigned int u4,
	unsigned int u18,
	unsigned int u14
)
{
	unsigned int* node;
	SCENE_RESOURCE* tex;
	char* cur;
	char* next;

	node = 0;
	if (owner != 0 && texName != 0) {
		node = m_alloc(0x2c, 0x5fcf7c);
		if (node != 0) {
			node[0] = u0;
			node[1] = u4;
			node[2] = 0;
			node[6] = u18;
			node[5] = u14;
			((unsigned char*) node)[0x24] = style;
			((unsigned char*) node)[0x25] = style;
			node[3] = 0x3f800000;
			node[4] = 0;
			node[8] = style;
			tex = d3_LoadOrReuseTexture(texName, style, 0, 0);
			node[7] = (unsigned int) tex;
			if (tex != 0) {
				d3_LoadTextureSurface(tex, 0);
			}
			if (prepend == 0) {
				node[10] = 0;
				cur = *(char**) (owner + 0xac0);
				if (cur != 0) {
					next = *(char**) (cur + 0x28);
					if (next != 0) {
						do {
							cur = next;
							next = *(char**) (cur + 0x28);
						} while (next != 0);
					}
					*(unsigned int**) (cur + 0x28) = node;
				}
				else {
					*(unsigned int**) (owner + 0xac0) = node;
				}
			}
			else {
				node[10] = *(unsigned int*) (owner + 0xac0);
				*(unsigned int**) (owner + 0xac0) = node;
			}
		}
	}
	return node;
}
