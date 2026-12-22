#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_sfx_OpenDigOutput[18];

#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
#include "Develop/Units/m_alloc/m_alloc.h"
__declspec(dllimport) unsigned int __stdcall AIL_waveOutOpen(void* driver, int direct_sound, int device, void* format);
__declspec(dllimport) int __stdcall AIL_get_preference(int);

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
	count = msx_CountActiveWaveDrivers();
	if (count == 1 && msx_SampleHandleLimit == 0) {
		limit = AIL_get_preference(count);
		msx_SetSampleHandleLimit(limit);
	}
	msx_SampleHandles[index] = m_alloc(msx_SampleHandleLimit * 4, str_sfx_OpenDigOutput);
	msx_StreamHandles[index] = m_alloc(msx_SampleHandleLimit * 4, str_sfx_OpenDigOutput);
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
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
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
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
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
