#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void sbs_DestroySB(void);

/* ADDRESS: GOLDTL 0x00425880 */
void sb_ShutdownAudio(void)
{
	sbs_DestroySB();
	if (sbs_ActivePreviewSample != 0) {
		msx_ReleaseSampleHandle((int) sbs_ActivePreviewSample);
		sbs_ActivePreviewSample = 0;
	}
	if (sbs_PreviewSampleData != 0) {
		m_FreeTracked(sbs_PreviewSampleData);
		sbs_PreviewSampleData = 0;
	}
	d3snd_Shutdown();
}
