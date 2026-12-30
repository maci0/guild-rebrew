#include "../sound.h"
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
} speaker;

static DWORD WINAPI feed(void* unused)
{
	int next = 0;

	(void) unused;
	while (!speaker.stop) {
		WAVEHDR* head = speaker.head + next;

		if (!(head->dwFlags & WHDR_DONE)) {
			WaitForSingleObject(speaker.ready, 100);
			continue;
		}
		sound_mix((short*) head->lpData, FRAMES);
		head->dwFlags &= ~(DWORD) WHDR_DONE;
		if (waveOutWrite(speaker.out, head, sizeof(*head))) {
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
	speaker.ready = CreateEventA(0, FALSE, FALSE, 0);
	if (!speaker.ready || waveOutOpen(&speaker.out, WAVE_MAPPER, &format, (DWORD) speaker.ready, 0, CALLBACK_EVENT)) {
		speaker.out = 0;
		return 0;
	}
	for (i = 0; i < BLOCKS; i++) {
		speaker.head[i].lpData = (char*) speaker.data[i];
		speaker.head[i].dwBufferLength = sizeof(speaker.data[i]);
		waveOutPrepareHeader(speaker.out, speaker.head + i, sizeof(WAVEHDR));
		speaker.head[i].dwFlags |= WHDR_DONE;
	}
	speaker.thread = CreateThread(0, 0, feed, 0, 0, &id);
	if (!speaker.thread) {
		waveOutClose(speaker.out);
		speaker.out = 0;
		return 0;
	}
	SetThreadPriority(speaker.thread, THREAD_PRIORITY_TIME_CRITICAL);
	return 1;
}

void sound_close(void)
{
	int i;

	if (!speaker.out) {
		return;
	}
	speaker.stop = 1;
	SetEvent(speaker.ready);
	WaitForSingleObject(speaker.thread, 1000);
	waveOutReset(speaker.out);
	for (i = 0; i < BLOCKS; i++) {
		waveOutUnprepareHeader(speaker.out, speaker.head + i, sizeof(WAVEHDR));
	}
	waveOutClose(speaker.out);
	speaker.out = 0;
}
