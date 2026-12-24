/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern int d2_CityMapPreviewSurface;
#ifdef REBREW_GOLD
int d2_ReleaseSurface(char* surface);
#endif

/* ADDRESS: GOLD 0x005bc240 */
/* ADDRESS: GOLDDE 0x005bc0f0 */
/* ADDRESS: GOLDDETL 0x005a9f30 */
void d2_ClearPreviewTexture(void)
{
#ifdef REBREW_GOLD
	if (*&d2_CityMapPreviewSurface != 0) {
		d2_ReleaseSurface((char*) *&d2_CityMapPreviewSurface);
	}
	*&d2_CityMapPreviewSurface = 0;
#else
	if (*&d2_CityMapPreviewSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) *&d2_CityMapPreviewSurface, 0);
		*&d2_CityMapPreviewSurface = 0;
	}
#endif
}
