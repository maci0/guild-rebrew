#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef int(__stdcall* D3_TEXTURE_RELEASE_FN)(void* self);

extern unsigned long d3_LastReleaseRefCount;

long __stdcall D3DXCreateTexture(
	void* device,
	int width,
	int height,
	int mip_levels,
	int usage,
	int format,
	int pool,
	void** texture_out
);

/* ADDRESS: GOLDTL 0x00437110 */
/* ADDRESS: GOLDDETL 0x00430610 */
int d3_CreateDeviceTexture(
	int edge_length,
	int format,
	int usage,
	void** texture_out,
	unsigned char additional_mip_levels
)
{
	if (*texture_out != 0) {
		(*(int*) &d3_LastReleaseRefCount) = ((D3_TEXTURE_RELEASE_FN) (*(void***) *texture_out)[2])(*texture_out);
		*texture_out = 0;
	}
	return D3DXCreateTexture(
		d3_Direct3DDevice8,
		edge_length,
		edge_length,
		additional_mip_levels + 1,
		usage,
		format,
		~usage & 1,
		texture_out
	);
}
