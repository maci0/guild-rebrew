#include "Develop/Units/m_alloc/m_alloc.h"
extern void* sbs_ActivePreviewSample;
extern void* sbs_PreviewSampleData;
void __cdecl sbs_DestroySB(void);
void __cdecl msx_ReleaseSampleHandle(void* p);

void __cdecl sb_ShutdownAudio(void)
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
