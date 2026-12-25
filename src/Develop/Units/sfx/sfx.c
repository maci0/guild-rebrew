/* clang-format off */

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define AIL_active_sample_count AIL_active_sample_count_in_header
#endif
#define AIL_allocate_sample_handle AIL_allocate_sample_handle_in_header
#define AIL_close_stream AIL_close_stream_in_header
#define AIL_digital_handle_reacquire AIL_digital_handle_reacquire_in_header
#define AIL_digital_handle_release AIL_digital_handle_release_in_header
#define AIL_end_sample AIL_end_sample_in_header
#define AIL_get_preference AIL_get_preference_in_header

#if !defined(REBREW_GOLD)
#define AIL_get_timer_highest_delay AIL_get_timer_highest_delay_in_header
#endif
#define AIL_init_sample AIL_init_sample_in_header
#define AIL_last_error AIL_last_error_in_header
#define AIL_open_stream AIL_open_stream_in_header
#define AIL_pause_stream AIL_pause_stream_in_header
#define AIL_register_EOS_callback AIL_register_EOS_callback_in_header

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define AIL_register_stream_callback AIL_register_stream_callback_in_header
#endif
#define AIL_release_sample_handle AIL_release_sample_handle_in_header
#define AIL_resume_sample AIL_resume_sample_in_header
#define AIL_sample_loop_count AIL_sample_loop_count_in_header
#define AIL_sample_ms_position AIL_sample_ms_position_in_header
#define AIL_sample_pan AIL_sample_pan_in_header
#define AIL_sample_playback_rate AIL_sample_playback_rate_in_header
#define AIL_sample_position AIL_sample_position_in_header
#define AIL_sample_status AIL_sample_status_in_header
#define AIL_sample_volume AIL_sample_volume_in_header
#define AIL_set_digital_master_volume AIL_set_digital_master_volume_in_header
#define AIL_set_named_sample_file AIL_set_named_sample_file_in_header
#define AIL_set_preference AIL_set_preference_in_header

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define AIL_set_sample_file AIL_set_sample_file_in_header
#endif
#define AIL_set_sample_loop_count AIL_set_sample_loop_count_in_header
#define AIL_set_sample_ms_position AIL_set_sample_ms_position_in_header
#define AIL_set_sample_pan AIL_set_sample_pan_in_header
#define AIL_set_sample_playback_rate AIL_set_sample_playback_rate_in_header

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define AIL_set_sample_type AIL_set_sample_type_in_header
#endif
#define AIL_set_sample_volume AIL_set_sample_volume_in_header
#define AIL_set_stream_loop_count AIL_set_stream_loop_count_in_header
#define AIL_set_stream_ms_position AIL_set_stream_ms_position_in_header

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define AIL_set_stream_pan AIL_set_stream_pan_in_header
#define AIL_set_stream_playback_rate AIL_set_stream_playback_rate_in_header
#endif
#define AIL_set_stream_volume AIL_set_stream_volume_in_header
#define AIL_shutdown AIL_shutdown_in_header
#define AIL_start_sample AIL_start_sample_in_header
#define AIL_start_stream AIL_start_stream_in_header
#define AIL_startup AIL_startup_in_header

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define AIL_stop_sample AIL_stop_sample_in_header
#define AIL_stream_loop_count AIL_stream_loop_count_in_header
#endif
#define AIL_stream_ms_position AIL_stream_ms_position_in_header

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define AIL_stream_pan AIL_stream_pan_in_header
#define AIL_stream_playback_rate AIL_stream_playback_rate_in_header
#endif
#define AIL_stream_status AIL_stream_status_in_header

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define AIL_stream_volume AIL_stream_volume_in_header
#endif
#define AIL_waveOutClose AIL_waveOutClose_in_header
#define AIL_waveOutOpen AIL_waveOutOpen_in_header
#define PostMessageA PostMessageA_in_header
#define msx_CloseStream msx_CloseStream_in_header
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef AIL_active_sample_count
#endif
#undef AIL_allocate_sample_handle
#undef AIL_close_stream
#undef AIL_digital_handle_reacquire
#undef AIL_digital_handle_release
#undef AIL_end_sample
#undef AIL_get_preference

#if !defined(REBREW_GOLD)
#undef AIL_get_timer_highest_delay
#endif
#undef AIL_init_sample
#undef AIL_last_error
#undef AIL_open_stream
#undef AIL_pause_stream
#undef AIL_register_EOS_callback

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef AIL_register_stream_callback
#endif
#undef AIL_release_sample_handle
#undef AIL_resume_sample
#undef AIL_sample_loop_count
#undef AIL_sample_ms_position
#undef AIL_sample_pan
#undef AIL_sample_playback_rate
#undef AIL_sample_position
#undef AIL_sample_status
#undef AIL_sample_volume
#undef AIL_set_digital_master_volume
#undef AIL_set_named_sample_file
#undef AIL_set_preference

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef AIL_set_sample_file
#endif
#undef AIL_set_sample_loop_count
#undef AIL_set_sample_ms_position
#undef AIL_set_sample_pan
#undef AIL_set_sample_playback_rate

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef AIL_set_sample_type
#endif
#undef AIL_set_sample_volume
#undef AIL_set_stream_loop_count
#undef AIL_set_stream_ms_position

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef AIL_set_stream_pan
#undef AIL_set_stream_playback_rate
#endif
#undef AIL_set_stream_volume
#undef AIL_shutdown
#undef AIL_start_sample
#undef AIL_start_stream
#undef AIL_startup

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef AIL_stop_sample
#undef AIL_stream_loop_count
#endif
#undef AIL_stream_ms_position

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef AIL_stream_pan
#undef AIL_stream_playback_rate
#endif
#undef AIL_stream_status

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef AIL_stream_volume
#endif
#undef AIL_waveOutClose
#undef AIL_waveOutOpen
#undef PostMessageA
#undef msx_CloseStream
/* clang-format on */

typedef void(__stdcall* AIL_INIT_SAMPLE_FN)(int);

#if defined(REBREW_GOLD)
typedef void(__stdcall* MSX_START_SAMPLE_PROC)(int);

#endif

#if !defined(REBREW_GOLD)
typedef void(__stdcall* MSX_START_SAMPLE_FN)(int);

#endif
typedef void(__stdcall* AIL_END_SAMPLE_FN)(int);

typedef void(__stdcall* MSX_START_STREAM_FN)(int);

typedef int(__stdcall* f)(int, int);

typedef int(__stdcall* f_msx_GetStreamLengthMs)(int, int, int);

__declspec(dllimport) int __stdcall AIL_startup(void);
__declspec(dllimport) char* __stdcall AIL_last_error(void);
int MSS_auto_cleanup(void);
__declspec(dllimport) void __stdcall AIL_shutdown(void);
__declspec(dllimport) void __stdcall AIL_set_digital_master_volume(int, int);
__declspec(dllimport) unsigned int __stdcall AIL_waveOutOpen(void* driver, int direct_sound, int device, void* format);
__declspec(dllimport) int __stdcall AIL_get_preference(int);
__declspec(dllimport) unsigned int __stdcall AIL_waveOutClose(int);
__declspec(dllimport) int __stdcall AIL_digital_handle_release(int);
__declspec(dllimport) int __stdcall AIL_digital_handle_reacquire(int);
__declspec(dllimport) int __stdcall PostMessageA(int, unsigned int, int*, int);
__declspec(dllimport) void __stdcall AIL_set_preference(int, int);
__declspec(dllimport) int __stdcall AIL_allocate_sample_handle(int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
__declspec(dllimport) int __stdcall AIL_set_sample_file(int, int, int);
#endif
__declspec(dllimport) int __stdcall AIL_set_named_sample_file(int, int, int, int, int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
__declspec(dllimport) void __stdcall AIL_set_sample_type(int, int, int);
__declspec(dllimport) int __stdcall AIL_active_sample_count(int);
#endif
__declspec(dllimport) void __stdcall AIL_release_sample_handle(int);
__declspec(dllimport) void __stdcall AIL_init_sample(int);
__declspec(dllimport) void __stdcall AIL_start_sample(int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
__declspec(dllimport) void __stdcall AIL_stop_sample(int);
#endif
__declspec(dllimport) void __stdcall AIL_resume_sample(int);
__declspec(dllimport) void __stdcall AIL_end_sample(int);
__declspec(dllimport) void __stdcall AIL_set_sample_volume(int, int);
__declspec(dllimport) int __stdcall AIL_set_sample_pan(int, int);
__declspec(dllimport) int __stdcall AIL_set_sample_loop_count(int, int);
__declspec(dllimport) int __stdcall AIL_sample_status(int);
__declspec(dllimport) void __stdcall AIL_set_sample_playback_rate(int, int);
__declspec(dllimport) int __stdcall AIL_sample_playback_rate(int);
__declspec(dllimport) int __stdcall AIL_sample_volume(int);
__declspec(dllimport) int __stdcall AIL_sample_pan(int);
__declspec(dllimport) int __stdcall AIL_sample_loop_count(int);
__declspec(dllimport) void __stdcall AIL_sample_ms_position(int, int, int);
__declspec(dllimport) int __stdcall AIL_sample_position(int);
__declspec(dllimport) int __stdcall AIL_set_sample_ms_position(int, int);
__declspec(dllimport) int __stdcall AIL_register_EOS_callback(int, int);
__declspec(dllimport) int __stdcall AIL_open_stream(int, int, int);
__declspec(dllimport) void __stdcall AIL_close_stream(int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int msx_CloseStream(int);
#endif
__declspec(dllimport) void __stdcall AIL_start_stream(int);
__declspec(dllimport) int __stdcall AIL_pause_stream(int, int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
__declspec(dllimport) int __stdcall AIL_set_stream_playback_rate(int, int);
#endif
__declspec(dllimport) int __stdcall AIL_set_stream_volume(int, int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
__declspec(dllimport) int __stdcall AIL_set_stream_pan(int, int);
#endif
__declspec(dllimport) int __stdcall AIL_set_stream_loop_count(int, int);
__declspec(dllimport) int __stdcall AIL_set_stream_ms_position(int, int);
__declspec(dllimport) int __stdcall AIL_stream_status(int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
__declspec(dllimport) int __stdcall AIL_stream_playback_rate(int);
__declspec(dllimport) int __stdcall AIL_stream_volume(int);
__declspec(dllimport) int __stdcall AIL_stream_pan(int);
__declspec(dllimport) int __stdcall AIL_stream_loop_count(int);
#endif
__declspec(dllimport) void __stdcall AIL_stream_ms_position(int, int*, int*);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
__declspec(dllimport) int __stdcall AIL_register_stream_callback(int, int);
#endif

#if !defined(REBREW_GOLD)
/* Import forwarder: a void wrapper around a void call is the C form that emits the bare indirect jump. */
__declspec(dllimport) void __stdcall AIL_get_timer_highest_delay(void);
#endif
int msx_ReleaseAllWaveSamples(void);
int msx_CloseAllStreams(void);
int msx_FindFreeSampleSlot(char* wave_driver);
int msx_FindFreeStreamSlot(char* wave_driver);

int* msx_WaveDrivers[16] = {0};
int* msx_SampleHandles[16] = {0};
int* msx_StreamHandles[16] = {0};
int msx_Initialized = 0;
int msx_SampleHandleLimit = 0;

/* ADDRESS: GOLDDETL 0x00424a10 */
/* ADDRESS: GOLD 0x0042b720 */
/* ADDRESS: GOLDTL 0x0042a080 */
/* ADDRESS: GOLDDE 0x0042b720 */
int msx_InitAIL(void)
{
	int r = 0;

	if (msx_Initialized == 0) {
		MSS_auto_cleanup();
		AIL_startup();
		AIL_last_error();
		msx_Initialized = -1;
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00424a40 */
/* ADDRESS: GOLD 0x0042b750 */
/* ADDRESS: GOLDTL 0x0042a0b0 */
/* ADDRESS: GOLDDE 0x0042b750 */
int msx_ShutdownAIL(void)
{
	int r = 0;

	if (msx_Initialized != 0) {
		msx_CloseAllStreams();
		msx_ReleaseAllWaveSamples();
		msx_CloseAllWaveDrivers();
		AIL_shutdown();
		msx_Initialized = r;
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00424a70 */
/* ADDRESS: GOLD 0x0042b780 */
/* ADDRESS: GOLDTL 0x0042a0e0 */
/* ADDRESS: GOLDDE 0x0042b780 */
int msx_SetMasterVolume(int* audio, int value)
{
	int result = 0;

	if (msx_FindWaveDriverIndex((int) audio) >= 0 && value >= 0 && value <= 0x7f) {
		AIL_set_digital_master_volume(*audio, value);
	}
	else {
		result = -1;
	}
	return result;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0042a120 */
/* ADDRESS: GOLDDETL 0x00424ab0 */
/* ADDRESS: GOLDDE 0x0042b7c0 */
int msx_OpenDigOutput(int* out, int channels, int bits, int rate)
{
	MSX_DIG_DRIVER* rec;
	int index;
	int block;
	int loaded;
	int count;
	int limit;

	*out = 0;
	if (msx_Initialized == 0) {
		goto fail;
	}
	index = msx_FindFreeWaveDriver();
	if (index < 0) {
		goto fail;
	}
	rec = (MSX_DIG_DRIVER*) m_alloc(0x1c, "sfx_OpenDigOutput");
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
	count = msx_CountActiveWaveDrivers();
	if (count == 1 && msx_SampleHandleLimit == 0) {
		limit = AIL_get_preference(count);
		msx_SetSampleHandleLimit(limit);
	}
	msx_SampleHandles[index] = m_alloc(msx_SampleHandleLimit * 4, "sfx_OpenDigOutput");
	msx_StreamHandles[index] = m_alloc(msx_SampleHandleLimit * 4, "sfx_OpenDigOutput");
	/* Reviewed native fill cores at 0x0042a24a-0x0042a26a and 0x0042a284-0x0042a2a4. */
	{

		bits = msx_SampleHandleLimit * 4;
		channels = (int) msx_SampleHandles[index];
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (channels);
			int fill_len_ = (int) (bits);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, channels    ; edi = destination
			mov ebx, bits        ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		bits = msx_SampleHandleLimit * 4;
		channels = (int) msx_StreamHandles[index];
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (channels);
			int fill_len_ = (int) (bits);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, channels    ; edi = destination
			mov ebx, bits        ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->sample_handle_limit = msx_SampleHandleLimit;
	((MSX_DIG_DRIVER*) msx_WaveDrivers[index])->active_handle_count = 0;
	*out = (int) msx_WaveDrivers[index];
	return 0;
}
#pragma optimize("", on)

/* ADDRESS: GOLD 0x0042b970 */
/* ADDRESS: GOLDTL 0x0042a2d0 */
/* ADDRESS: GOLDDETL 0x00424c60 */
/* ADDRESS: GOLDDE 0x0042b970 */
int msx_ReleaseWaveDriver(int* wave_driver)
{
	int release_result;
	int driver_index;

	release_result = 0;
	if (msx_Initialized != release_result &&
		(driver_index = msx_FindWaveDriverIndex((int) wave_driver)) >= release_result) {
		AIL_waveOutClose(((MSX_DIG_DRIVER*) wave_driver)->driver_handle);
		if (msx_SampleHandles[driver_index] != release_result) {
			m_FreeTracked(msx_SampleHandles[driver_index]);
			msx_SampleHandles[driver_index] = (int*) release_result;
		}
		if (msx_StreamHandles[driver_index] != release_result) {
			m_FreeTracked(msx_StreamHandles[driver_index]);
			msx_StreamHandles[driver_index] = (int*) release_result;
		}
		m_FreeTracked(wave_driver);
		msx_WaveDrivers[driver_index] = (int*) release_result;
	}
	else {
		release_result = -1;
	}
	return release_result;
}

/* ADDRESS: GOLDDETL 0x00424ce0 */
/* ADDRESS: GOLD 0x0042b9f0 */
/* ADDRESS: GOLDTL 0x0042a350 */
/* ADDRESS: GOLDDE 0x0042b9f0 */
int msx_CloseAllWaveDrivers(void)
{
	int r = 0;
	int a;

	if (msx_Initialized != 0) {
		for (a = (int) msx_WaveDrivers; a < (int) (msx_WaveDrivers + 16); a += 4) {
			if (*(int*) a != 0 && msx_ReleaseWaveDriver((int*) *(int*) a) == -1) {
				r = -1;
			}
		}
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00424d20 */
/* ADDRESS: GOLD 0x0042ba30 */
/* ADDRESS: GOLDTL 0x0042a390 */
/* ADDRESS: GOLDDE 0x0042ba30 */
int msx_ReleaseDigitalHandle(int* audio)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindWaveDriverIndex((int) audio) >= 0) {
			if (AIL_digital_handle_release(*audio) == 0) {
				r = -1;
			}
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00424d60 */
/* ADDRESS: GOLD 0x0042ba70 */
/* ADDRESS: GOLDTL 0x0042a3d0 */
/* ADDRESS: GOLDDE 0x0042ba70 */
int msx_ReleaseAllDrivers(void)
{
	int r = 0;
	int a;

	if (msx_Initialized != 0) {
		for (a = (int) msx_WaveDrivers; a < (int) (msx_WaveDrivers + 16); a += 4) {
			if (*(int*) a != 0 && msx_ReleaseDigitalHandle(*(int*) a) != 0) {
				r = -1;
			}
		}
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00424da0 */
/* ADDRESS: GOLD 0x0042bab0 */
/* ADDRESS: GOLDTL 0x0042a410 */
/* ADDRESS: GOLDDE 0x0042bab0 */
void msx_ReacquireWaveDriver(int* audio, int window, unsigned int message)
{
	if (msx_Initialized != 0 && message >= 0x400 && msx_FindWaveDriverIndex((int) audio) >= 0 &&
		AIL_digital_handle_reacquire(*audio) == 0) {
		PostMessageA(window, message, audio, 0);
	}
}

/* ADDRESS: GOLDDETL 0x00424df0 */
/* ADDRESS: GOLD 0x0042bb00 */
/* ADDRESS: GOLDTL 0x0042a460 */
/* ADDRESS: GOLDDE 0x0042bb00 */
void msx_ReacquireAllWaveDrivers(int window, int message)
{
	int driverCursor;

	if (msx_Initialized != 0) {
		for (driverCursor = (int) msx_WaveDrivers; driverCursor < (int) (msx_WaveDrivers + 16); driverCursor += 4) {
			if (*(int*) driverCursor != 0) {
				msx_ReacquireWaveDriver(*(int*) driverCursor, window, message);
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x0042a4a0 */
int msx_GetSampleHandleLimit(int* out_limit)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_CountActiveWaveDrivers() != 0 || msx_SampleHandleLimit != 0) {
			*out_limit = msx_SampleHandleLimit;
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLD 0x0042bb40 */
/* ADDRESS: GOLDTL 0x0042a4d0 */
/* ADDRESS: GOLDDETL 0x00424e30 */
/* ADDRESS: GOLDDE 0x0042bb40 */
int msx_SetSampleHandleLimit(int handle_limit)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_CountActiveWaveDrivers() <= 1) {
			msx_SampleHandleLimit = handle_limit;
			AIL_set_preference(1, handle_limit);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLD 0x0042bb80 */
/* ADDRESS: GOLDTL 0x0042a510 */
/* ADDRESS: GOLDDETL 0x00424e70 */
/* ADDRESS: GOLDDE 0x0042bb80 */
int msx_AllocateSampleHandle(int* wave_driver, int* out_handle)
{
	int result = 0;
	int driver_index;
	int sample_slot_index;

	if (msx_Initialized != 0 && (driver_index = msx_FindWaveDriverIndex((int) wave_driver)) >= 0 &&
		(sample_slot_index = msx_FindFreeSampleSlot(wave_driver)) >= 0 &&
		(*out_handle = AIL_allocate_sample_handle(((MSX_DIG_DRIVER*) wave_driver)->driver_handle)) != 0) {
		((MSX_DIG_DRIVER*) wave_driver)->active_handle_count++;
		msx_SampleHandles[driver_index][sample_slot_index] = *out_handle;
	}
	else {
		result = -1;
	}
	return result;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a580 */
int msx_SetSampleFile(int sampleHandle, int fileData)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			if (AIL_set_sample_file(sampleHandle, fileData, 0) == 0) {
				result = -1;
			}
			AIL_last_error();
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#endif
/* ADDRESS: GOLDDETL 0x00424ee0 */
/* ADDRESS: GOLD 0x0042bbf0 */
/* ADDRESS: GOLDTL 0x0042a5d0 */
/* ADDRESS: GOLDDE 0x0042bbf0 */
int msx_SetSampleData(int sampleHandle, int fileExt, int data, int size)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			if (AIL_set_named_sample_file(sampleHandle, fileExt, data, size, 0) == 0) {
				r = -1;
			}
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a620 */
int msx_SetSampleType(int sampleHandle, int format, int flags)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_type(sampleHandle, format, flags);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDTL 0x0042a660 */
int msx_GetActiveSampleCount(int* input, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindWaveDriverIndex((int) input) >= 0) {
			*out = AIL_active_sample_count(*input);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#endif
/* ADDRESS: GOLDDETL 0x00424f30 */
/* ADDRESS: GOLD 0x0042bc40 */
/* ADDRESS: GOLDTL 0x0042a6a0 */
/* ADDRESS: GOLDDE 0x0042bc40 */
int msx_ReleaseSampleHandle(int sample_handle)
{
	int release_result = 0;
	int driver_index;
	int sample_index;

	if (msx_Initialized != 0 && (driver_index = msx_FindSampleDriverIndex(sample_handle)) >= 0 &&
		(sample_index = msx_FindSampleHandleIndex(sample_handle)) >= 0) {
		AIL_release_sample_handle(sample_handle);
		msx_SampleHandles[driver_index][sample_index] = release_result;
		((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->active_handle_count--;
	}
	else {
		release_result = -1;
	}
	return release_result;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a700 */
int msx_ReleaseWaveDriverSamples(int wave_driver_address)
{
	int driver_index;
	int sample_index;
	int sample_handle_or_result;
	int release_result = 0;

	if (msx_Initialized != 0) {
		driver_index = msx_FindWaveDriverIndex(wave_driver_address);
		if (driver_index >= 0) {
			for (sample_index = 0; sample_index < ((MSX_DIG_DRIVER*) wave_driver_address)->sample_handle_limit;
				 sample_index++) {
				sample_handle_or_result = msx_SampleHandles[driver_index][sample_index];
				if (sample_handle_or_result != 0) {
					sample_handle_or_result = msx_ReleaseSampleHandle(sample_handle_or_result);
					if (sample_handle_or_result == -1) {
						release_result |= sample_handle_or_result;
					}
				}
			}
		}
		else {
			release_result = -1;
		}
	}
	else {
		release_result = -1;
	}
	return release_result;
}

#endif
/* ADDRESS: GOLDDETL 0x00424f90 */
/* ADDRESS: GOLD 0x0042bca0 */
/* ADDRESS: GOLDTL 0x0042a760 */
/* ADDRESS: GOLDDE 0x0042bca0 */
int msx_ReleaseAllWaveSamples(void)
{
	int release_result = 0;
	int driver_index;
	int sample_index;

	if (msx_Initialized != 0) {
		for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
			 driver_index++) {
			if (msx_WaveDrivers[driver_index] != 0) {
				for (sample_index = 0;
					 sample_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
					 sample_index++) {
					if (msx_SampleHandles[driver_index][sample_index] != 0 &&
						msx_ReleaseSampleHandle(msx_SampleHandles[driver_index][sample_index]) == -1) {
						release_result = -1;
					}
				}
			}
		}
	}
	else {
		release_result = -1;
	}
	return release_result;
}

/* ADDRESS: GOLDDETL 0x00424ff0 */
/* ADDRESS: GOLDTL 0x0042a7c0 */
/* ADDRESS: GOLD 0x0042bd00 */
/* ADDRESS: GOLDDE 0x0042bd00 */
int msx_InitSample(int sampleHandle)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_init_sample(sampleHandle);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#if defined(REBREW_GOLD)
/* Inferred name: validates and starts an allocated sample handle. */
/* ADDRESS: GOLD 0x0042bd30 */
/* ADDRESS: GOLDDE 0x0042bd30 */
int msx_StartSamplePlayback(int sampleHandle)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_start_sample(sampleHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00425020 */
/* ADDRESS: GOLDTL 0x0042a7f0 */
int msx_StartSample(int sampleHandle)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_start_sample(sampleHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a820 */
int msx_StopSample(int key)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(key) >= 0) {
			AIL_stop_sample(key);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#endif
/* ADDRESS: GOLDTL 0x0042a850 */
/* ADDRESS: GOLDDETL 0x00425050 */
/* ADDRESS: GOLD 0x0042bd60 */
/* ADDRESS: GOLDDE 0x0042bd60 */
int msx_ResumeSample(int sample_handle)
{
	int resume_result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sample_handle) >= 0) {
			AIL_resume_sample(sample_handle);
		}
		else {
			resume_result = -1;
		}
	}
	else {
		resume_result = -1;
	}
	return resume_result;
}

/* ADDRESS: GOLDDETL 0x00425080 */
/* ADDRESS: GOLDTL 0x0042a880 */
/* ADDRESS: GOLD 0x0042bd90 */
/* ADDRESS: GOLDDE 0x0042bd90 */
int msx_EndSample(int sampleHandle)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_end_sample(sampleHandle);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a8b0 */
int msx_SetSamplePlaybackRate(int sampleHandle, int playbackRate)
{
	if (msx_Initialized == 0) {
		return -1;
	}
	if (msx_FindSampleHandleIndex(sampleHandle) < 0) {
		return -1;
	}
	AIL_set_sample_playback_rate(sampleHandle, playbackRate);
	return -1;
}

/* ADDRESS: GOLDTL 0x0042a8e0 */
int msx_GetSamplePlaybackRate(int sampleHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = AIL_sample_playback_rate(sampleHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#endif
/* ADDRESS: GOLDTL 0x0042a920 */
/* ADDRESS: GOLDDETL 0x004250b0 */
/* ADDRESS: GOLD 0x0042bdc0 */
/* ADDRESS: GOLDDE 0x0042bdc0 */
int msx_SetSampleVolume(int sampleHandle, int volume)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_volume(sampleHandle, volume);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a960 */
int msx_GetSampleVolume(int key, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(key) >= 0) {
			*out = AIL_sample_volume(key);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#endif
/* ADDRESS: GOLDTL 0x0042a9a0 */
/* ADDRESS: GOLDDETL 0x004250f0 */
/* ADDRESS: GOLD 0x0042be00 */
/* ADDRESS: GOLDDE 0x0042be00 */
int msx_SetSamplePan(int sampleHandle, int pan)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_pan(sampleHandle, pan);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a9e0 */
int msx_GetSamplePan(int sampleHandle, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = AIL_sample_pan(sampleHandle);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#endif
/* ADDRESS: GOLDTL 0x0042aa20 */
/* ADDRESS: GOLDDETL 0x00425130 */
/* ADDRESS: GOLD 0x0042be40 */
/* ADDRESS: GOLDDE 0x0042be40 */
int msx_SetSampleLoopCount(int sampleHandle, int loopCount)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_loop_count(sampleHandle, loopCount);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042aa60 */
int msx_GetSampleLoopCount(int sampleHandle, int* output)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*output = AIL_sample_loop_count(sampleHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#endif
/* ADDRESS: GOLDTL 0x0042aaa0 */
/* ADDRESS: GOLD 0x0042be80 */
/* ADDRESS: GOLDDETL 0x00425170 */
/* ADDRESS: GOLDDE 0x0042be80 */
int msx_GetSampleStatus(int sampleHandle)
{
	int r = -1;

	if (msx_Initialized != 0 && msx_FindSampleHandleIndex(sampleHandle) >= 0) {
		r = AIL_sample_status(sampleHandle);
	}
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042aad0 */
int msx_GetSamplePositionMs(int sampleHandle, int outPositionMs)
{
	int callResult = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_sample_ms_position(sampleHandle, outPositionMs, 0);
		}
		else {
			callResult = -1;
		}
	}
	else {
		callResult = -1;
	}
	return callResult;
}

/* ADDRESS: GOLDTL 0x0042ab10 */
int msx_GetSamplePosition(int sampleHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = AIL_sample_position(sampleHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x0042ab50 */
int msx_SetSampleMsPosition(int sampleHandle, int msPos)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_ms_position(sampleHandle, msPos);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDTL 0x0042ab90 */
int msx_RegisterSampleEosCallback(int sampleHandle, int callback)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_register_EOS_callback(sampleHandle, callback);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#endif
/* ADDRESS: GOLDDETL 0x004251a0 */
/* ADDRESS: GOLD 0x0042beb0 */
/* ADDRESS: GOLDTL 0x0042abd0 */
/* ADDRESS: GOLDDE 0x0042beb0 */
int msx_OpenStream(int* wave_driver, int filename, int* out_handle)
{
	int result = 0;
	int wave_driver_index;
	int stream_slot_index;

	if (msx_Initialized != 0 && (wave_driver_index = msx_FindWaveDriverIndex(wave_driver)) >= 0 &&
		(stream_slot_index = msx_FindFreeStreamSlot(wave_driver)) >= 0) {
		*out_handle = AIL_open_stream(((MSX_DIG_DRIVER*) wave_driver)->driver_handle, filename, result);
		if (*out_handle != 0) {
			msx_StreamHandles[wave_driver_index][stream_slot_index] = *out_handle;
			((MSX_DIG_DRIVER*) wave_driver)->active_handle_count++;
		}
		else {
			AIL_last_error();
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDDETL 0x00425210 */
/* ADDRESS: GOLD 0x0042bf20 */
/* ADDRESS: GOLDTL 0x0042ac40 */
/* ADDRESS: GOLDDE 0x0042bf20 */
int msx_CloseStream(int stream_handle)
{
	int close_result = 0;
	int driver_index;
	int stream_index;

	if (msx_Initialized != 0 && (driver_index = msx_FindStreamDriverIndex(stream_handle)) >= 0 &&
		(stream_index = msx_FindStreamIndex(stream_handle)) >= 0) {
		AIL_close_stream(stream_handle);
		((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->active_handle_count--;
		msx_StreamHandles[driver_index][stream_index] = close_result;
	}
	else {
		close_result = -1;
	}
	return close_result;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042aca0 */
int msx_CloseWaveStreams(int* wave_driver)
{
	int close_result = 0;
	int driver_index;
	int stream_index;
	int stream_handle;

	if (msx_Initialized != 0 && (driver_index = msx_FindWaveDriverIndex(wave_driver)) >= 0) {
		for (stream_index = 0; stream_index < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit; stream_index++) {
			stream_handle = (msx_StreamHandles[driver_index])[stream_index];
			if (stream_handle != 0 && msx_CloseStream(stream_handle) != 0) {
				close_result = -1;
			}
		}
	}
	else {
		close_result = -1;
	}
	return close_result;
}

#endif
/* ADDRESS: GOLDDETL 0x00425270 */
/* ADDRESS: GOLD 0x0042bf80 */
/* ADDRESS: GOLDTL 0x0042ad00 */
/* ADDRESS: GOLDDE 0x0042bf80 */
int msx_CloseAllStreams(void)
{
	int close_result = 0;
	int driver_index;
	int stream_index;

	if (msx_Initialized != 0) {
		for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
			 driver_index++) {
			if (msx_WaveDrivers[driver_index] != 0) {
				for (stream_index = 0;
					 stream_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
					 stream_index++) {
					if (msx_StreamHandles[driver_index][stream_index] != 0 &&
						msx_CloseStream(msx_StreamHandles[driver_index][stream_index]) != 0) {
						close_result = -1;
					}
				}
			}
		}
	}
	else {
		close_result = -1;
	}
	return close_result;
}

/* ADDRESS: GOLDDETL 0x004252d0 */
/* ADDRESS: GOLDTL 0x0042ad60 */
/* ADDRESS: GOLD 0x0042bfe0 */
/* ADDRESS: GOLDDE 0x0042bfe0 */
int msx_StartStream(int streamHandle)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_start_stream(streamHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDDETL 0x00425300 */
/* ADDRESS: GOLDTL 0x0042ad90 */
/* ADDRESS: GOLD 0x0042c010 */
/* ADDRESS: GOLDDE 0x0042c010 */
int msx_PauseStream(int streamHandle, int paused)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_pause_stream(streamHandle, paused);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042add0 */
int msx_SetStreamPlaybackRate(int streamHandle, int rate)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_playback_rate(streamHandle, rate);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#endif
/* ADDRESS: GOLDDETL 0x00425340 */
/* ADDRESS: GOLDTL 0x0042ae10 */
/* ADDRESS: GOLD 0x0042c050 */
/* ADDRESS: GOLDDE 0x0042c050 */
int msx_SetStreamVolume(int streamHandle, int volume)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_volume(streamHandle, volume);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042ae50 */
int msx_SetStreamPan(int streamHandle, int pan)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_pan(streamHandle, pan);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#endif
/* ADDRESS: GOLDDETL 0x00425380 */
/* ADDRESS: GOLDTL 0x0042ae90 */
/* ADDRESS: GOLD 0x0042c090 */
/* ADDRESS: GOLDDE 0x0042c090 */
int msx_SetStreamLoopCount(int streamHandle, int loopCount)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_loop_count(streamHandle, loopCount);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDDETL 0x004253c0 */
/* ADDRESS: GOLDTL 0x0042aed0 */
/* ADDRESS: GOLD 0x0042c0d0 */
/* ADDRESS: GOLDDE 0x0042c0d0 */
int msx_SetStreamMsPosition(int streamHandle, int msPos)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_ms_position(streamHandle, msPos);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00425400 */
/* ADDRESS: GOLD 0x0042c110 */
/* ADDRESS: GOLDTL 0x0042af10 */
/* ADDRESS: GOLDDE 0x0042c110 */
int msx_GetStreamStatus(int streamIdArg)
{
	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamIdArg) >= 0) {
			return AIL_stream_status(streamIdArg);
		}
	}
	return -1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042af40 */
int msx_GetStreamPlaybackRate(int streamHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*out = AIL_stream_playback_rate(streamHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x0042af80 */
int msx_GetStreamVolume(int streamHandle, int* outVolume)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*outVolume = AIL_stream_volume(streamHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x0042afc0 */
int msx_GetStreamPan(int streamHandle, int* outPan)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*outPan = AIL_stream_pan(streamHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x0042b000 */
int msx_GetStreamLoopCount(int streamHandle, int* output)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*output = AIL_stream_loop_count(streamHandle);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#endif
/* ADDRESS: GOLDDETL 0x00425430 */
/* ADDRESS: GOLD 0x0042c140 */
/* ADDRESS: GOLDTL 0x0042b040 */
/* ADDRESS: GOLDDE 0x0042c140 */
int msx_GetStreamMsPosition(int streamHandle, int* outMsPos)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_stream_ms_position(streamHandle, 0, outMsPos);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDDETL 0x00425470 */
/* ADDRESS: GOLDTL 0x0042b080 */
/* ADDRESS: GOLD 0x0042c180 */
/* ADDRESS: GOLDDE 0x0042c180 */
int msx_GetStreamLengthMs(int streamHandle, int outLengthMs)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_stream_ms_position(streamHandle, outLengthMs, 0);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042b0c0 */
int msx_RegisterStreamCallback(int streamHandle, int callback)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_register_stream_callback(streamHandle, callback);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#endif
/* ADDRESS: GOLDDETL 0x004254b0 */
/* ADDRESS: GOLD 0x0042c1c0 */
/* ADDRESS: GOLDTL 0x0042b100 */
/* ADDRESS: GOLDDE 0x0042c1c0 */
int msx_FindFreeWaveDriver(void)
{
	int i;

	for (i = 0; i < 0x10; i++) {
		if (msx_WaveDrivers[i] == 0) {
			return i;
		}
	}
	return -1;
}

/* ADDRESS: GOLDDETL 0x004254d0 */
/* ADDRESS: GOLD 0x0042c1e0 */
/* ADDRESS: GOLDTL 0x0042b120 */
/* ADDRESS: GOLDDE 0x0042c1e0 */
int msx_FindWaveDriverIndex(int wave_driver_address)
{
	int driver_index;

	for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
		 driver_index++) {
		if ((int) msx_WaveDrivers[driver_index] == wave_driver_address) {
			return driver_index;
		}
	}
	return -1;
}

/* ADDRESS: GOLD 0x0042c200 */
/* ADDRESS: GOLDDETL 0x004254f0 */
/* ADDRESS: GOLDTL 0x0042b140 */
/* ADDRESS: GOLDDE 0x0042c200 */
int msx_FindFreeSampleSlot(char* wave_driver)
{
	int wave_driver_index;
	int sample_slot_index;

	wave_driver_index = msx_FindWaveDriverIndex(wave_driver);
	if (wave_driver_index >= 0 &&
		((MSX_DIG_DRIVER*) wave_driver)->active_handle_count < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit) {
		for (sample_slot_index = 0; sample_slot_index < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit;
			 sample_slot_index++) {
			if (msx_SampleHandles[wave_driver_index][sample_slot_index] == 0) {
				return sample_slot_index;
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLD 0x0042c240 */
/* ADDRESS: GOLDDETL 0x00425530 */
/* ADDRESS: GOLDTL 0x0042b180 */
/* ADDRESS: GOLDDE 0x0042c240 */
int msx_FindFreeStreamSlot(char* wave_driver)
{
	int wave_driver_index;
	int stream_slot_index;

	wave_driver_index = msx_FindWaveDriverIndex(wave_driver);
	if (wave_driver_index >= 0 &&
		((MSX_DIG_DRIVER*) wave_driver)->active_handle_count < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit) {
		for (stream_slot_index = 0; stream_slot_index < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit;
			 stream_slot_index++) {
			if (msx_StreamHandles[wave_driver_index][stream_slot_index] == 0) {
				return stream_slot_index;
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLDDETL 0x00425570 */
/* ADDRESS: GOLDTL 0x0042b1c0 */
/* ADDRESS: GOLD 0x0042c280 */
/* ADDRESS: GOLDDE 0x0042c280 */
int msx_FindSampleHandleIndex(int sample_handle)
{
	int driver_index;
	int slot_index;

	for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
		 driver_index++) {
		if (msx_WaveDrivers[driver_index] != 0) {
			for (slot_index = 0; slot_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
				 slot_index++) {
				if (msx_SampleHandles[driver_index][slot_index] == sample_handle) {
					return slot_index;
				}
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLDDETL 0x004255b0 */
/* ADDRESS: GOLDTL 0x0042b200 */
/* ADDRESS: GOLD 0x0042c2c0 */
/* ADDRESS: GOLDDE 0x0042c2c0 */
int msx_FindStreamIndex(int stream_handle)
{
	int driver_index;
	int slot_index;

	for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
		 driver_index++) {
		if (msx_WaveDrivers[driver_index] != 0) {
			for (slot_index = 0; slot_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
				 slot_index++) {
				if (msx_StreamHandles[driver_index][slot_index] == stream_handle) {
					return slot_index;
				}
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLD 0x0042c300 */
/* ADDRESS: GOLDTL 0x0042b240 */
/* ADDRESS: GOLDDETL 0x004255f0 */
/* ADDRESS: GOLDDE 0x0042c300 */
int msx_FindSampleDriverIndex(int sample_handle)
{
	int driver_index;
	int slot_index;

	for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
		 driver_index++) {
		if (msx_WaveDrivers[driver_index] != 0) {
			for (slot_index = 0; slot_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
				 slot_index++) {
				if (msx_SampleHandles[driver_index][slot_index] == sample_handle) {
					return driver_index;
				}
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLD 0x0042c340 */
/* ADDRESS: GOLDTL 0x0042b280 */
/* ADDRESS: GOLDDETL 0x00425630 */
/* ADDRESS: GOLDDE 0x0042c340 */
int msx_FindStreamDriverIndex(int stream_handle)
{
	int driver_index;
	int slot_index;

	for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
		 driver_index++) {
		if (msx_WaveDrivers[driver_index] != 0) {
			for (slot_index = 0; slot_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
				 slot_index++) {
				if (msx_StreamHandles[driver_index][slot_index] == stream_handle) {
					return driver_index;
				}
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLD 0x0042c380 */
/* ADDRESS: GOLDTL 0x0042b2c0 */
/* ADDRESS: GOLDDETL 0x00425670 */
/* ADDRESS: GOLDDE 0x0042c380 */
int msx_CountActiveWaveDrivers(void)
{
	int a;
	int n;

	n = 0;
	for (a = (int) msx_WaveDrivers; a < (int) msx_SampleHandles; a += 4) {
		if (*(int*) a != 0) {
			n++;
		}
	}
	return n;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0042b2e0 */
/* ADDRESS: GOLDDETL 0x00425690 */
void msx_GetTimerHighestDelay(void)
{
	AIL_get_timer_highest_delay();
}

#endif
