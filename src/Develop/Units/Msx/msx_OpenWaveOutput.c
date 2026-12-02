#include <string.h>
extern int msx_Initialized, msx_SampleHandleLimit;
extern int* msx_WaveDrivers[16];
extern int* msx_SampleHandles[16];
extern int* msx_StreamHandles[16];

void* __cdecl m_alloc(unsigned int size, const char* tag);
void __cdecl m_FreeTracked(void* ptr);
int __cdecl msx_FindFreeWaveDriver(void);
int __cdecl msx_CountActiveWaveDrivers(void);
int __cdecl msx_SetSampleHandleLimit(int);
__declspec(dllimport) unsigned int __stdcall AIL_waveOutOpen(void* driver, int direct_sound, int device, void* format);
__declspec(dllimport) int __stdcall AIL_get_preference(int);



/* Native Gold driver tables and helper entries. */
#define ADDR_679874 0x5f8ab8
#define msx_Initialized (*(int *)0x6333b0)
#define msx_SampleHandleLimit (*(int *)0x6333b4)
#define msx_WaveDrivers ((int **)0x6332f0)
#define msx_SampleHandles ((int **)0x633330)
#define msx_StreamHandles ((int **)0x633370)
#define msx_FindFreeWaveDriver ((int (__cdecl *)(void))0x42c1c0)
#define msx_CountActiveWaveDrivers ((int (__cdecl *)(void))0x42c380)
#define msx_SetSampleHandleLimit ((int (__cdecl *)(int))0x42bb40)

/* Inferred name: opens a wave driver and allocates its handle tables. */
int __cdecl msx_OpenWaveOutput(int* out, int channels, int bits, int rate)
{
	char* rec;
	int index;
	int block;
	int loaded;

	*out = 0;
	if (msx_Initialized == 0) {
		goto fail;
	}
	index = msx_FindFreeWaveDriver();
	if (index < 0) {
		goto fail;
	}
	rec = m_alloc(0x1c, (char*) ADDR_679874);
	msx_WaveDrivers[index] = (int*) rec;
	*(short*) ((char*) msx_WaveDrivers[index] + 4) = 1;
	*(short*) ((char*) msx_WaveDrivers[index] + 6) = (short) channels;
	*(int*) ((char*) msx_WaveDrivers[index] + 8) = rate;
	block = (unsigned int) bits >> 3;
	loaded = block * channels;
	*(int*) ((char*) msx_WaveDrivers[index] + 0xc) = block * channels * rate;
	*(short*) ((char*) msx_WaveDrivers[index] + 0x10) = (short) loaded;
	*(short*) ((char*) msx_WaveDrivers[index] + 0x12) = (short) bits;
	if (AIL_waveOutOpen(msx_WaveDrivers[index], 0, 0, (char*) msx_WaveDrivers[index] + 4) != 0) {
		m_FreeTracked(msx_WaveDrivers[index]);
		msx_WaveDrivers[index] = 0;
fail:
		return -1;
	}
	if (msx_CountActiveWaveDrivers() == 1 && msx_SampleHandleLimit == 0) {
		msx_SetSampleHandleLimit(AIL_get_preference(1));
	}
	msx_SampleHandles[index] = m_alloc(msx_SampleHandleLimit * 4, (char*) ADDR_679874);
	msx_StreamHandles[index] = m_alloc(msx_SampleHandleLimit * 4, (char*) ADDR_679874);
	memset(msx_SampleHandles[index], 0, msx_SampleHandleLimit * 4);
	memset(msx_StreamHandles[index], 0, msx_SampleHandleLimit * 4);
	*(int*) ((char*) msx_WaveDrivers[index] + 0x18) = msx_SampleHandleLimit;
	*(int*) ((char*) msx_WaveDrivers[index] + 0x14) = 0;
	*out = (int) msx_WaveDrivers[index];
	return 0;
}
