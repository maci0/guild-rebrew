#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>
extern int d3_SceneBackgroundColor;
extern unsigned char g_633450;
extern volatile int gm_GameTicks;

/* Private views of Gold fields evidenced by 45d56a..45d5ea and 45d51a..45d55e. */
typedef struct D3_GOLD_SKY_LAYER {
	char pad0[4];
	float u_offset;
	float u_scroll_rate;
	float alpha_progress;
	float alpha_transition_rate;
	char pad14[0x0e];
	unsigned char flags22;
	char pad23;
	unsigned char start_alpha;
	unsigned char target_alpha;
	unsigned char alpha;
	char pad27;
	struct D3_GOLD_SKY_LAYER* next;
} D3_GOLD_SKY_LAYER;

typedef struct D3_GOLD_SKY_DOME {
	char pad0[0xaa8];
	int vertex_count;
	char padac[0xac0 - 0xaac];
	D3_GOLD_SKY_LAYER* first_layer;
	unsigned long last_update_tick;
	float elapsed_ticks;
} D3_GOLD_SKY_DOME;

void d3_RebuildSkyDomeMesh(int);
char d3_RenderSkyLayer(char*, char*);

/* ADDRESS: GOLD 0x0045d4f0 */
/* ADDRESS: GOLDDE 0x0045d500 */
unsigned char d3_RenderSky(D3_GOLD_SKY_DOME* dome)
{
	D3_GOLD_SKY_LAYER* layer;
	D3_GOLD_SKY_LAYER* first_visible_layer;
	float progress;
	int start_alpha;
	int target_alpha;
	int alpha;

	if ((*(int*) &d3d_Device) != 0 && g_633450 != 0 && dome != 0) {
		if (dome->vertex_count == -1) {
			d3_RebuildSkyDomeMesh((int) dome);
		}
		dome->elapsed_ticks = (float) ((*(unsigned int*) &gm_GameTicks) - dome->last_update_tick);
		dome->last_update_tick = (*(unsigned int*) &gm_GameTicks);
		layer = dome->first_layer;
		if (layer != 0) {
			do {
				progress = layer->alpha_progress + dome->elapsed_ticks * layer->alpha_transition_rate;
				layer->alpha_progress = progress;
				if (progress > 1.0) {
					layer->alpha_transition_rate = 0.0f;
					layer->alpha_progress = 1.0f;
				}
				start_alpha = layer->start_alpha;
				target_alpha = layer->target_alpha;
				alpha = (int) (((double) target_alpha - (double) start_alpha) * layer->alpha_progress +
							   (double) start_alpha);
				if (alpha > 0xff) {
					alpha = 0xff;
				}
				layer->alpha = (unsigned char) alpha;
				layer->u_offset = (float) fmod(layer->u_offset + layer->u_scroll_rate * dome->elapsed_ticks, 1.0);
				layer = layer->next;
			} while (layer != 0);
			first_visible_layer = dome->first_layer;
			for (layer = first_visible_layer->next; layer != 0; layer = layer->next) {
				if (layer->alpha == 0xff && !(layer->flags22 & 1) && !(layer->flags22 & 2)) {
					first_visible_layer = layer;
				}
			}
			if (first_visible_layer != 0 && dome->vertex_count > 0 && d3_SceneRenderLock <= 1) {
				d3_SceneRenderLock++;
				d3d_BeginScene(d3_FogEnabled, d3_SceneBackgroundColor, 0);
				do {
					d3_RenderSkyLayer((char*) dome, (char*) first_visible_layer);
					first_visible_layer = first_visible_layer->next;
				} while (first_visible_layer != 0);
				d3d_EndScene();
				d3_SceneRenderLock--;
			}
		}
		return 1;
	}
	return 0;
}
