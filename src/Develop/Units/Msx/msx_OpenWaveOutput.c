#include <string.h>
extern char str_sfx_OpenDigOutput[18];
extern int msx_Initialized, msx_SampleHandleLimit;
extern int* msx_WaveDrivers[16];
extern int* msx_SampleHandles[16];
extern int* msx_StreamHandles[16];

void* m_alloc(unsigned int size, const char* tag);
void m_FreeTracked(void* ptr);
int msx_FindFreeWaveDriver(void);
int msx_CountActiveWaveDrivers(void);
int msx_SetSampleHandleLimit(int);
__declspec(dllimport) unsigned int __stdcall AIL_waveOutOpen(void* driver, int direct_sound, int device, void* format);
__declspec(dllimport) int __stdcall AIL_get_preference(int);

/* Native Gold driver tables and helper entries. */
#define msx_Initialized (*(int*) 0x6333b0)
#define msx_SampleHandleLimit (*(int*) 0x6333b4)
#define msx_WaveDrivers ((int**) 0x6332f0)
#define msx_SampleHandles ((int**) 0x633330)
#define msx_StreamHandles ((int**) 0x633370)
#define msx_FindFreeWaveDriver ((int (*)(void)) 0x42c1c0)
#define msx_CountActiveWaveDrivers ((int (*)(void)) 0x42c380)
#define msx_SetSampleHandleLimit ((int (*)(int)) 0x42bb40)

/* Inferred name: opens a wave driver and allocates its handle tables. */
/* ADDRESS: GOLD 0x0042b7c0 */
int msx_OpenWaveOutput(int* out, int channels, int bits, int rate)
{
	char* rec;
	volatile int index;
	char* sh;
	char* st;
	int** wd;
	int** shp;
	int** stp;
	int** wp;
	int q;

	*out = 0;
	if (msx_Initialized == 0) {
		goto fail;
	}
	index = msx_FindFreeWaveDriver();
	if (index < 0) {
		goto fail;
	}
	rec = m_alloc(0x1c, str_sfx_OpenDigOutput);
	wd = &msx_WaveDrivers[index];
	wp = (int**) rec;
	*wd = (int*) rec;
	*(short*) ((char*) rec + 4) = 1;
	*(short*) ((char*) *wd + 6) = channels;
	*(int*) ((char*) *wd + 8) = rate;
	q = ((unsigned int) bits >> 3) * channels;
	*(int*) ((char*) *wd + 0xc) = q * rate;
	*(short*) ((char*) *wd + 0x10) = q;
	*(short*) ((char*) *wd + 0x12) = bits;
	if (AIL_waveOutOpen(*wd, 0, 0, (char*) *wd + 4) != 0) {
		m_FreeTracked(*wd);
		*wd = 0;
	fail:
		return -1;
	}
	if (msx_CountActiveWaveDrivers() == 1 && msx_SampleHandleLimit == 0) {
		msx_SetSampleHandleLimit(AIL_get_preference(1));
	}
	shp = &msx_SampleHandles[index];
	*shp = m_alloc(msx_SampleHandleLimit * 4, str_sfx_OpenDigOutput);
	sh = (char*) *shp;
	stp = &msx_StreamHandles[index];
	*stp = m_alloc(msx_SampleHandleLimit * 4, str_sfx_OpenDigOutput);
	st = (char*) *stp;
	memset(sh, 0, msx_SampleHandleLimit * 4);
	memset(st, 0, msx_SampleHandleLimit * 4);
	*(int*) ((char*) *wd + 0x18) = msx_SampleHandleLimit;
	*(int*) ((char*) *wd + 0x14) = 0;
	*out = (int) *wd;
	return (int) wp & 0;
}
