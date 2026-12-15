#include "Develop/Units/Msx/msx.h"

#include <stdio.h>

int sb_StartVoice(char* o, int a, int b);

/* ADDRESS: GOLDDE 0x00416ff0 */
void d3snd_PlaySource(char* source, int fade_in, int loop_count, int repeat_interval)
{
	char diagnostic_text[0x100];

	if (source == 0 || *(char**) (source + 0x34) == 0) {
		return;
	}
	if (*(int*) (*(char**) (source + 0x34) + 4) == 0) {
		sprintf(diagnostic_text, "Entry-Handle missing for %s", source);
		sprintf(diagnostic_text, "3dSound-Handle is attached to %s", *(char**) (source + 0x38));
		return;
	}
	*(int*) (*(char**) (source + 0x34) + 0xc) = loop_count;
	*(int*) (source + 0x44) = loop_count;
	sb_SetVoiceLoopCount((int*) *(char**) (source + 0x34), loop_count);
	*(int*) (source + 0x4c) = repeat_interval;
	if (*(int*) (source + 0x50) == 0) {
		sb_StartVoice(*(char**) (source + 0x34), fade_in, repeat_interval);
		*(int*) (source + 0x3c) = 0;
		return;
	}
	sb_ResumeOrStartVoice((int*) *(char**) (source + 0x34));
	*(int*) (source + 0x3c) = 0;
}
