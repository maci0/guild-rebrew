/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern int d3_RenderPixelFormat;
extern int d3_ShadowSupermapDepth, d3_ShadowTextureFormat;
/* Chooses a display mode through the device vtable, stores the accepted mode
   and the flag bytes, then lets d3_AllocShadowTextures build the surfaces. */

extern unsigned int d3_MaxTextureWidth, d3_ShadowMaxTextureSize;
extern unsigned char d3_ShadowRenderEnabled;
extern void* d3_Direct3D8;
extern unsigned char d3_ShadowFormatHasAlpha;
extern char d3_ShadowFormatSupported;

#define SET_MODE(f)                                                                                                    \
	(*(int(__stdcall**)(int, int, int, int, int, int, int))(*(int*) d3_Direct3D8 + 0x28))(                             \
		(int) d3_Direct3D8,                                                                                            \
		SHADOW_MODE_WIDTH,                                                                                             \
		SHADOW_MODE_HEIGHT,                                                                                            \
		d3_RenderPixelFormat,                                                                                          \
		1,                                                                                                             \
		3,                                                                                                             \
		(f)                                                                                                            \
	)

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x44bf10: addresses read from its body (D18) */
extern int g_1473644;
#define SHADOW_MODE_WIDTH g_1473644
extern int g_147362c;
#define SHADOW_MODE_HEIGHT g_147362c
#else
extern int g_14ce744;
#define SHADOW_MODE_WIDTH g_14ce744
extern int g_14ce72c;
#define SHADOW_MODE_HEIGHT g_14ce72c
#endif
/* ADDRESS: GOLDDETL 0x0044bf10 */
/* ADDRESS: GOLDTL 0x00456750 */
void d3_SelectShadowTextureFormat(
	unsigned int minSize,
	unsigned int maxSize,
	int unused2,
	int unused3,
	char formatFlag,
	char tryAdditionalModes,
	int shadowDepth
)
{
	int r;
	unsigned int h;

	h = maxSize;
	if (h >= d3_MaxTextureWidth) {
		maxSize = d3_MaxTextureWidth;
	}
	d3_ShadowMaxTextureSize = maxSize;
	d3_ShadowTextureSize = minSize;
	if (minSize >= maxSize) {
		d3_ShadowTextureSize = maxSize;
	}
	d3_ShadowSupermapDepth = shadowDepth;
	d3_ShadowRenderEnabled = 1;
	d3_ShadowFormatFlag[0] = formatFlag;
	d3_ShadowMapEnabled[0] = 1;
	d3s_AllocCache(unused2, unused3);
	r = 0;
	d3_ShadowTextureFormat = r;
	if (tryAdditionalModes) {
		r = SET_MODE(0x1c);
		if (r >= 0) {
			r = 0x1c;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x19);
		if (r >= 0) {
			r = 0x19;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x1a);
		if (r >= 0) {
			r = 0x1a;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x1d);
		if (r >= 0) {
			r = 0x1d;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x15);
		if (r >= 0) {
			r = 0x15;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x1f);
		if (r >= 0) {
			r = 0x1f;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
	}
chosen:
	d3_ShadowFormatHasAlpha = r != 0;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x1b);
	if (r >= 0) {
		r = 0x1b;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x17);
	if (r >= 0) {
		r = 0x17;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x18);
	if (r >= 0) {
		r = 0x18;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x1e);
	if (r >= 0) {
		r = 0x1e;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x14);
	if (r >= 0) {
		r = 0x14;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x16);
	if (r >= 0) {
		r = 0x16;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = d3_RenderPixelFormat;
store:
	d3_ShadowTextureFormat = r;
second:
	r = SET_MODE(r);
	d3_ShadowFormatSupported = r >= 0;
	d3_AllocShadowTextures();
}
