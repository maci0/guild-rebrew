#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_tl.h"
extern int d3_DefaultMipLevels;

/* ADDRESS: GOLDTL 0x0045bda0 */
/* ADDRESS: GOLDDETL 0x00450e60 */
void d3_CreateTextureSurface(char* texture, int format, int usage)
{
	unsigned char additional_mip_levels;

	additional_mip_levels = (((D3_TEXTURE_TL*) texture)->texture_flags & 4) ? 0 : d3_DefaultMipLevels;
	((D3_TEXTURE_TL*) texture)->format = format;
	d3_CreateDeviceTexture(
		((D3_TEXTURE_TL*) texture)->width,
		format,
		usage,
		&((D3_TEXTURE_TL*) texture)->texture_handle.vp,
		additional_mip_levels
	);
}
