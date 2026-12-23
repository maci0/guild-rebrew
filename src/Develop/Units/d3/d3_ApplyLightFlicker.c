#include "Develop/Units/d3/d3_float_to_int.h"

#include <stdlib.h>

typedef struct D3_FLICKER_VERTEX {
	char pad00[0x40];
	union {
		unsigned int value;
		struct {
			unsigned char blue;
			unsigned char green;
			unsigned char red;
		} channel;
	} color;
} D3_FLICKER_VERTEX;

typedef union D3_LIT_COLOR {
	unsigned int value;
	struct {
		unsigned char blue;
		unsigned char green;
		unsigned char red;
	} channel;
} D3_LIT_COLOR;

/* SIZE 0x08 */
typedef struct D3_LIT_VERTEX_ENTRY {
	D3_FLICKER_VERTEX* vertex;
	D3_LIT_COLOR color;
} D3_LIT_VERTEX_ENTRY;

typedef struct D3_LIGHT_NODE {
	unsigned int count;
	char* object;
	struct D3_LIGHT_NODE* next;
	D3_LIT_VERTEX_ENTRY entries[1];
} D3_LIGHT_NODE;

/* SIZE 0x38 */
typedef struct D3_LIGHT_KEY {
	char pad00[0x18];
	float range;
	char pad1c[0x1c];
} D3_LIGHT_KEY;

typedef struct D3_LIGHT_DATA {
	char pad000[0xc];
	D3_LIGHT_KEY keys[7];
	int flicker_tick;
	D3_LIGHT_NODE* nodes;
	float flicker_amount;
	unsigned int flicker_period;
} D3_LIGHT_DATA;

typedef struct D3_FLICKER_LIGHT {
	char pad000[0x58];
	float flicker_target;
	char pad05c[4];
	float range;
	char pad064[4];
	float flicker_start;
	char pad06c[0x17c];
	D3_LIGHT_DATA* data;
} D3_FLICKER_LIGHT;

extern int gm_GameTicks;
extern unsigned char g_633450;

#define RANDOM_UNIT ((float) rand() * 0.000030518509447574615f)
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Moves the light between random intensities and recolors the vertices lit by it.
 * In software mode each listed object receives a quarter of the previous one's strength. */
/* ADDRESS: GOLD 0x00451f00 */
/* ADDRESS: GOLDDE 0x00451f10 */
void d3_ApplyLightFlicker(D3_FLICKER_LIGHT* light)
{
	D3_LIGHT_NODE* node;
	D3_FLICKER_VERTEX* vertex;
	D3_LIT_VERTEX_ENTRY* entry;
	D3_LIT_COLOR color;
	unsigned int elapsed;
	unsigned int period;
	int shade;
	unsigned int k;
	float strength;
	float amount;
	float phase;
	float range;
	float red;
	float green;
	float blue;
	float peak;
	char* object;
	int tick;
	int i;
	int* out;

	tick = gm_GameTicks;
	period = light->data->flicker_period;
	elapsed = tick - light->data->flicker_tick;
	if (elapsed >= period) {
		range = light->range;
		for (i = 0; i < 7; i++) {
			range = MAX(range, light->data->keys[i].range);
		}
		amount = light->data->flicker_amount * light->range;
		amount /= range;
		if (light->data->flicker_tick == 0) {
			light->flicker_start = 2.0f * (amount * RANDOM_UNIT) - amount + 1.0f;
		}
		else {
			light->flicker_start = light->flicker_target;
		}
		light->flicker_target = 2.0f * (amount * RANDOM_UNIT) - amount + 1.0f;
		light->data->flicker_tick = tick;
		elapsed = 0;
	}
	phase = (float) elapsed / period;
	strength = (1.0f - phase) * light->flicker_start + phase * light->flicker_target;
	for (node = light->data->nodes; node != 0; node = node->next) {
		object = node->object;
		if (object == 0 || *(char**) (object + 0x1ec) == 0 || (*(char**) (object + 0x1ec))[0x96d] & 0x40 ||
			*(char**) (object + 0x1cc) == 0 || *(int*) (*(char**) (object + 0x1cc) + 8) < (int) node->count) {
			continue;
		}
		if (g_633450) {
			entry = node->entries;
			for (k = node->count; k > 0; k--, entry++) {
				vertex = entry->vertex;
				if ((vertex->color.value & 0xffffff) != 0xffffff) {
					color = entry->color;
					red = color.channel.red * strength + vertex->color.channel.red;
					green = color.channel.green * strength + vertex->color.channel.green;
					blue = color.channel.blue * strength + vertex->color.channel.blue;
					peak = MAX(MAX(red, green), blue);
					if (peak <= 255.0f) {
						d3_FloatToInt(&shade, red);
						vertex->color.channel.red = (unsigned char) shade;
						d3_FloatToInt(&shade, green);
						vertex->color.channel.green = (unsigned char) shade;
						d3_FloatToInt(&shade, blue);
						vertex->color.channel.blue = (unsigned char) shade;
					}
					else {
						peak = 255.0f / peak;
						red *= peak;
						d3_FloatToInt(&shade, red);
						vertex->color.channel.red = (unsigned char) shade;
						d3_FloatToInt(&shade, green * peak);
						vertex->color.channel.green = (unsigned char) shade;
						d3_FloatToInt(&shade, blue * peak);
						vertex->color.channel.blue = (unsigned char) shade;
					}
				}
			}
		}
		else {
			strength *= 0.25;
			entry = node->entries;
			for (k = node->count; k > 0; k--, entry++) {
				vertex = entry->vertex;
				if (vertex->color.channel.red != 0x3f) {
					color = entry->color;
					out = &shade;
					d3_FloatToInt(out, color.channel.red * strength);
					vertex->color.channel.red = (unsigned char) ((unsigned int) shade < 0x3f ? shade : 0x3f);
				}
			}
		}
	}
}
