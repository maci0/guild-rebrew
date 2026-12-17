/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

void d3_ParseTextObjectStream(void* stream, int ctx)
{
	d3_ParseTextBlock(stream, 0x67b400, 5, ctx);
}
