#include <math.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned char d3_FogEnabled;

/* Private views of Gold fields evidenced by 45d56a..45d5ea and 45d51a..45d55e. */
typedef struct D3_GOLD_SKY_LAYER {
	char pad0[4];
	float f4;
	float f8;
	float fc;
	float f10;
	char pad14[0x0e];
	unsigned char flags22;
	char pad23;
	unsigned char from24;
	unsigned char to25;
	unsigned char cur26;
	char pad27;
	struct D3_GOLD_SKY_LAYER* next;
} D3_GOLD_SKY_LAYER;

typedef struct D3_GOLD_SKY_DOME {
	char pad0[0xaa8];
	int faa8;
	char padac[0xac0 - 0xaac];
	D3_GOLD_SKY_LAYER* node;
	unsigned long last;
	float dt;
} D3_GOLD_SKY_DOME;

void __cdecl d3_RebuildSkyDomeMesh(int);
char __cdecl d3_RenderSkyLayer(char*, char*);

/* ADDRESS: GOLD 0x0045d4f0 */
unsigned char __cdecl d3_RenderSky(D3_GOLD_SKY_DOME* e)
{
	D3_GOLD_SKY_LAYER* n;
	D3_GOLD_SKY_LAYER* found;
	float v;
	int from;
	int to;
	int c;

	if ((*(int*) 0x633418) != 0 && *(unsigned char*) 0x633450 != 0 && e != 0) {
		if (e->faa8 == -1) {
			d3_RebuildSkyDomeMesh((int) e);
		}
		e->dt = (float) ((*(unsigned int*) 0x6333cc) - e->last);
		e->last = (*(unsigned int*) 0x6333cc);
		n = e->node;
		if (n != 0) {
			do {
				v = n->fc + e->dt * n->f10;
				n->fc = v;
				if (v > 1.0) {
					n->f10 = 0.0f;
					n->fc = 1.0f;
				}
				from = n->from24;
				to = n->to25;
				c = (int) (((double) to - (double) from) * n->fc + (double) from);
				if (c > 0xff) {
					c = 0xff;
				}
				n->cur26 = (unsigned char) c;
				n->f4 = (float) fmod(n->f4 + n->f8 * e->dt, 1.0);
				n = n->next;
			} while (n != 0);
			found = e->node;
			for (n = found->next; n != 0; n = n->next) {
				if (n->cur26 == 0xff && !(n->flags22 & 1) && !(n->flags22 & 2)) {
					found = n;
				}
			}
			if (found != 0 && e->faa8 > 0 && d3_SceneRenderLock <= 1) {
				d3_SceneRenderLock++;
				d3d_BeginScene(d3_FogEnabled, *(int*) 0x6334a0, 0);
				do {
					d3_RenderSkyLayer((char*) e, (char*) found);
					found = found->next;
				} while (found != 0);
				d3d_EndScene();
				d3_SceneRenderLock--;
			}
		}
		return 1;
	}
	return 0;
}
