extern int io_RepeatKeyScancode;
extern volatile int tb_TimerTicks;
extern char io_LastKeyScancode;

typedef struct DevData DevData;

#if defined(REBREW_GOLD)
/* DirectInput 7 DIDEVICEOBJECTDATA, 0x10 bytes. */
/* SIZE 0x10 */
struct DevData {
	unsigned int ofs;
	unsigned int data;
	unsigned int time;
	unsigned int seq;
};
#else
/* DIDEVICEOBJECTDATA, 0x14 bytes. */
/* SIZE 0x14 */
struct DevData {
	unsigned int ofs;
	unsigned int data;
	unsigned int time;
	unsigned int seq;
	unsigned int app;
};
#endif

#include "Develop/DieGildeAddOn/game/client_input.h"

extern int io_InputSuspended;
extern int io_RepeatKeyTick;
#if defined(REBREW_GOLD)
#define IO_KEY_DOWN_ADDRESS 0x14681c0
#define IO_KEY_UP_ADDRESS 0x1468420
#define IO_REPEAT_KEY_ADDRESS 0x6310e0
#elif defined(REBREW_GOLDDETL)
#define IO_KEY_DOWN_ADDRESS 0x1474600
#define IO_KEY_UP_ADDRESS 0x1474860
#define IO_REPEAT_KEY_ADDRESS 0x65efd0
#else
#define IO_KEY_DOWN_ADDRESS 0x14cf700
#define IO_KEY_UP_ADDRESS 0x14cf960
#define IO_REPEAT_KEY_ADDRESS 0x6b5cb0
#endif

/* Drain the keyboard device. The loop is a do/while on the HRESULT so
 * the failure path is a jl to the tail and GetDeviceData is emitted
 * once. */
/* ADDRESS: GOLD 0x004112e0 */
/* ADDRESS: GOLDTL 0x004124b0 */
/* ADDRESS: GOLDDETL 0x00411000 */
/* ADDRESS: GOLDDE 0x004112e0 */
void io_PollKeyboardInput(void)
{
	DevData ev;
	unsigned int n;
	int one;
	INPUT_DEVICE* dev;
	int hr;
	unsigned int ofs;
	unsigned char key;
	int stamp;

	io_LastKeyScancode = 0;
	one = 1;
	do {
		dev = io_KeyboardDevice;
		n = one;
		hr = dev->vtbl->GetDeviceData(dev, sizeof(DevData), (LPDIDEVICEOBJECTDATA) &ev, (LPDWORD) &n, 0);
		if (hr < 0) {
			break;
		}
		if (n == 0) {
			break;
		}
		if (ev.data & 0x80) {
			if (io_InputSuspended == 0) {
				ofs = ev.ofs;
				io_LastKeyScancode = ofs;
				((unsigned char*) IO_KEY_DOWN_ADDRESS)[(unsigned char) ofs] = one;
			}
		}
		else if (io_InputSuspended == 0) {
			ofs = ev.ofs;
			((unsigned char*) IO_KEY_DOWN_ADDRESS)[ofs] = 0;
			((unsigned char*) IO_KEY_UP_ADDRESS)[ofs] = one;
		}
	} while (hr >= 0);
	if (io_LastKeyScancode != 0) {
		stamp = tb_TimerTicks;
		key = io_LastKeyScancode;
		stamp = stamp + 9;
		*(unsigned char*) &io_RepeatKeyScancode = key;
		io_RepeatKeyTick = stamp;
	}
	else {
		stamp = io_RepeatKeyTick;
		key = *(unsigned char*) &io_RepeatKeyScancode;
	}
	if (key != 0) {
		if (io_LastKeyScancode == 0 && ((unsigned char*) IO_KEY_DOWN_ADDRESS)[io_RepeatKeyScancode & 0xff] != 0 &&
			(unsigned int) tb_TimerTicks > (unsigned int) stamp + 5) {
			io_LastKeyScancode = key;
			io_RepeatKeyTick = tb_TimerTicks;
		}
		if (((unsigned char*) IO_KEY_DOWN_ADDRESS)[io_RepeatKeyScancode & 0xff] == 0) {
			*(unsigned char*) &io_RepeatKeyScancode = 0;
			io_RepeatKeyTick = 0x4e729fff;
		}
	}
}
