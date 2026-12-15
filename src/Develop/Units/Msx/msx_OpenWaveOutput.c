#include "Develop/Units/Msx/msx_dig_driver.h"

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
#define msx_FindFreeWaveDriver ((int (*)(void)) 0x42c1c0)
#define msx_CountActiveWaveDrivers ((int (*)(void)) 0x42c380)
#define msx_SetSampleHandleLimit ((int (*)(int)) 0x42bb40)

/* Inferred name: opens a wave driver and allocates its handle tables. */
/* ADDRESS: GOLD 0x0042b7c0 */
int msx_OpenWaveOutput(int* out, int channels, int bits_per_sample, int sample_rate)
{
	MSX_DIG_DRIVER* driver_record;
	volatile int driver_index;
	char* sample_handles;
	char* stream_handles;
	int** driver_slot;
	int** sample_table_slot;
	int** stream_table_slot;
	int** allocated_driver_address;
	int bytes_per_frame;

	*out = 0;
	if (msx_Initialized == 0) {
		goto fail;
	}
	driver_index = msx_FindFreeWaveDriver();
	if (driver_index < 0) {
		goto fail;
	}
	driver_record = m_alloc(sizeof(*driver_record), str_sfx_OpenDigOutput);
	driver_slot = &msx_WaveDrivers[driver_index];
	allocated_driver_address = (int**) driver_record;
	*driver_slot = (int*) driver_record;
	driver_record->format_tag = 1;
	((MSX_DIG_DRIVER*) *driver_slot)->channels = channels;
	((MSX_DIG_DRIVER*) *driver_slot)->samples_per_sec = sample_rate;
	bytes_per_frame = ((unsigned int) bits_per_sample >> 3) * channels;
	((MSX_DIG_DRIVER*) *driver_slot)->avg_bytes_per_sec = bytes_per_frame * sample_rate;
	((MSX_DIG_DRIVER*) *driver_slot)->block_align = bytes_per_frame;
	((MSX_DIG_DRIVER*) *driver_slot)->bits_per_sample = bits_per_sample;
	if (AIL_waveOutOpen(*driver_slot, 0, 0, &((MSX_DIG_DRIVER*) *driver_slot)->format_tag) != 0) {
		m_FreeTracked(*driver_slot);
		*driver_slot = 0;
	fail:
		return -1;
	}
	if (msx_CountActiveWaveDrivers() == 1 && msx_SampleHandleLimit == 0) {
		msx_SetSampleHandleLimit(AIL_get_preference(1));
	}
	sample_table_slot = &msx_SampleHandles[driver_index];
	*sample_table_slot = m_alloc(msx_SampleHandleLimit * 4, str_sfx_OpenDigOutput);
	sample_handles = (char*) *sample_table_slot;
	stream_table_slot = &msx_StreamHandles[driver_index];
	*stream_table_slot = m_alloc(msx_SampleHandleLimit * 4, str_sfx_OpenDigOutput);
	stream_handles = (char*) *stream_table_slot;
	memset(sample_handles, 0, msx_SampleHandleLimit * 4);
	memset(stream_handles, 0, msx_SampleHandleLimit * 4);
	((MSX_DIG_DRIVER*) *driver_slot)->sample_handle_limit = msx_SampleHandleLimit;
	((MSX_DIG_DRIVER*) *driver_slot)->active_handle_count = 0;
	*out = (int) *driver_slot;
	return (int) allocated_driver_address & 0;
}
