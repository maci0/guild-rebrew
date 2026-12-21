#include "Develop/Units/d3/d3_object.h"

void d3_RenderFrame(int, int, int);

#if defined(REBREW_GOLD)
void d3_ClearViewport(void*);
void d3_ClearSoftwareViewport(void*, unsigned char, unsigned char, unsigned char);
extern char d3_GoldInitialized;
extern unsigned char g_633450;
extern unsigned char g_631222;
extern unsigned int g_6334a0;
extern int g_fc2930[4];
#define d3_Initialized d3_GoldInitialized
#endif

/* ADDRESS: GOLDDETL 0x0043c460 */
/* ADDRESS: GOLD 0x00448a50 */
/* ADDRESS: GOLDDE 0x00448a50 */
void d3_RenderDefaultFrame(void)
{
	if (d3_Initialized == 0) {
		return;
	}
	if (*&d3_SceneRenderLock > 0) {
		return;
	}
#if defined(REBREW_GOLD)
	if (g_633450) {
		d3_ClearViewport(g_fc2930);
	}
	else if (!g_631222) {
		d3_ClearSoftwareViewport(
			g_fc2930,
			(unsigned char) (g_6334a0 >> 16),
			(unsigned char) (((unsigned short) g_6334a0) >> 8),
			(unsigned char) g_6334a0
		);
	}
#endif
	d3_RenderFrame(0x40, 1, 1);
}
