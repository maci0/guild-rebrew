#include <string.h>

/* ADDRESS: GOLDTL 0x00423b80 */
int sbs_GetAudioFormat(const char* name)
{
	int audio_format;

	audio_format = 0;
	if (name != 0) {
		if (strstr(name, ".wav") || strstr(name, ".WAV")) {
			audio_format = 1;
		}
		else if (strstr(name, ".mp3") || strstr(name, ".MP3")) {
			audio_format = 2;
		}
	}
	return audio_format;
}
