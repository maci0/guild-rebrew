#include "sound.h"
#include "win.h"

#include <string.h>

#define BLOCKS 4
#define FRAMES 441 /* 20 ms */

static struct {
	HWAVEOUT out;
	HANDLE ready;
	HANDLE thread;
	WAVEHDR head[BLOCKS];
	short data[BLOCKS][FRAMES * 2];
	volatile int stop;
} sp;

static DWORD WINAPI feed(void* unused)
{
	int next = 0;

	(void) unused;
	while (!sp.stop) {
		WAVEHDR* head = sp.head + next;

		if (!(head->dwFlags & WHDR_DONE)) {
			WaitForSingleObject(sp.ready, 100);
			continue;
		}
		sound_mix((short*) head->lpData, FRAMES);
		head->dwFlags &= ~(DWORD) WHDR_DONE;
		if (waveOutWrite(sp.out, head, sizeof(*head))) {
			break;
		}
		next = (next + 1) % BLOCKS;
	}
	return 0;
}

int sound_open(void)
{
	WAVEFORMATEX format;
	DWORD id;
	int i;

	memset(&format, 0, sizeof(format));
	format.wFormatTag = WAVE_FORMAT_PCM;
	format.nChannels = 2;
	format.nSamplesPerSec = SOUND_RATE;
	format.wBitsPerSample = 16;
	format.nBlockAlign = 4;
	format.nAvgBytesPerSec = SOUND_RATE * 4;
	sp.ready = CreateEventA(0, FALSE, FALSE, 0);
	if (!sp.ready || waveOutOpen(&sp.out, WAVE_MAPPER, &format, (DWORD) sp.ready, 0, CALLBACK_EVENT)) {
		sp.out = 0;
		return 0;
	}
	for (i = 0; i < BLOCKS; i++) {
		sp.head[i].lpData = (char*) sp.data[i];
		sp.head[i].dwBufferLength = sizeof(sp.data[i]);
		waveOutPrepareHeader(sp.out, sp.head + i, sizeof(WAVEHDR));
		sp.head[i].dwFlags |= WHDR_DONE;
	}
	sp.thread = CreateThread(0, 0, feed, 0, 0, &id);
	if (!sp.thread) {
		waveOutClose(sp.out);
		sp.out = 0;
		return 0;
	}
	SetThreadPriority(sp.thread, THREAD_PRIORITY_TIME_CRITICAL);
	return 1;
}

void sound_close(void)
{
	int i;

	if (!sp.out) {
		return;
	}
	sp.stop = 1;
	SetEvent(sp.ready);
	WaitForSingleObject(sp.thread, 1000);
	waveOutReset(sp.out);
	for (i = 0; i < BLOCKS; i++) {
		waveOutUnprepareHeader(sp.out, sp.head + i, sizeof(WAVEHDR));
	}
	waveOutClose(sp.out);
	sp.out = 0;
}
