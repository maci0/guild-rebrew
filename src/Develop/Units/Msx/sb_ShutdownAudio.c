#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/Msx/msx.h"
void sbs_DestroySB(void);
void msx_ReleaseSampleHandle(void* p);

void sb_ShutdownAudio(void)
{
	sbs_DestroySB();
	if (sbs_ActivePreviewSample != 0) {
		msx_ReleaseSampleHandle(sbs_ActivePreviewSample);
		sbs_ActivePreviewSample = 0;
	}
	if (sbs_PreviewSampleData != 0) {
		m_FreeTracked(sbs_PreviewSampleData);
		sbs_PreviewSampleData = 0;
	}
	d3snd_Shutdown();
}
