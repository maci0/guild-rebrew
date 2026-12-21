#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct D3_LIGHT_CTX {
	void* light;
	unsigned char flag;
} D3_LIGHT_CTX;

void d3_FreeObjectLightNodes(void* light, void* obj);
void d3_TransformPointToView(void* light, void* cam, void* in_pos, void* out_pos);
void d3_CollectObjectPointLighting(void* obj, D3_LIGHT_CTX* ctx);

/* ADDRESS: GOLD 0x00452d80 */
/* ADDRESS: GOLDDE 0x00452d90 */
char d3_UpdateChildObjectLightCallback(char* light, char* obj)
{
	D3_LIGHT_CTX ctx;

	ctx.light = light;
	ctx.flag = (*(unsigned char*) (obj + 0x210) >> 5) & 1;
	d3_FreeObjectLightNodes(light, obj);
	if (*(float*) (light + 0x94) != 0.0) {
		d3_TransformPointToView(light, *(void**) &d3_ActiveCamera, light + 0x4c, light + 0x1d8);
		*(float*) (light + 0x1e4) = *(float*) (light + 0x90) * *(float*) (light + 0x90);
		d3_CollectObjectPointLighting(obj, &ctx);
	}
	return 1;
}
