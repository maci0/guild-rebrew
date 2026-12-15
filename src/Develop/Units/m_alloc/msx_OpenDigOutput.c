#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_sfx_OpenDigOutput[18];

#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
__declspec(dllimport) unsigned int __stdcall AIL_waveOutOpen(void* driver, int direct_sound, int device, void* format);
__declspec(dllimport) int __stdcall AIL_get_preference(int);

#pragma optimize("y", off)

/* SIZE 0x1c */
typedef struct MSX_DIG_DRIVER {
	int driver_handle;
	short format_tag;
	short channels;
	int samples_per_sec;
	int avg_bytes_per_sec;
	short block_align;
	short bits_per_sample;
	int active_sample_count;
	int sample_handle_limit;
} MSX_DIG_DRIVER;

/* ADDRESS: GOLDTL 0x0042a120 */
/* ADDRESS: GOLDDE 0x00424ab0 */
int msx_OpenDigOutput(int* out, int channels, int bits, int rate)
{
	MSX_DIG_DRIVER* rec;
	int index;
	int block;
	int loaded;

	*out = 0;
	if (msx_Initialized == 0) {
		goto fail;
	}
	index = msx_FindFreeWaveDriver();
	if (((unsigned int) index) >> 31) {
		goto fail;
	}
	rec = (MSX_DIG_DRIVER*) m_alloc(0x1c, str_sfx_OpenDigOutput);
	msx_WaveDrivers[index] = (int*) rec;
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->format_tag = 1;
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->channels = (short) channels;
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->samples_per_sec = rate;
	block = (unsigned int) bits >> 3;
	loaded = block * channels;
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->avg_bytes_per_sec = block * channels * rate;
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->block_align = (short) loaded;
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->bits_per_sample = (short) bits;
	if (AIL_waveOutOpen(msx_WaveDrivers[index], 0, 0, (char*) msx_WaveDrivers[index] + 4) != 0) {
		m_FreeTracked(msx_WaveDrivers[index]);
		msx_WaveDrivers[index] = 0;
	fail:
		return -1;
	}
	if (msx_CountActiveWaveDrivers() == 1 && msx_SampleHandleLimit == 0) {
		msx_SetSampleHandleLimit(AIL_get_preference(1));
	}
	msx_SampleHandles[index] = m_alloc(msx_SampleHandleLimit * 4, str_sfx_OpenDigOutput);
	msx_StreamHandles[index] = m_alloc(msx_SampleHandleLimit * 4, str_sfx_OpenDigOutput);
	/* Reviewed native fill cores at 0x0042a24a-0x0042a26a and 0x0042a284-0x0042a2a4. */
	{

		bits = msx_SampleHandleLimit * 4;
		channels = (int) msx_SampleHandles[index];
		__asm {
			mov edi, channels
			mov ebx, bits
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L1:
			add ecx, ebx
			rep stosb
		}
		bits = msx_SampleHandleLimit * 4;
		channels = (int) msx_StreamHandles[index];
		__asm {
			mov edi, channels
			mov ebx, bits
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L2:
			add ecx, ebx
			rep stosb
		}
	}
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->sample_handle_limit = msx_SampleHandleLimit;
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->active_sample_count = 0;
	*out = (int) msx_WaveDrivers[index];
	return 0;
}
