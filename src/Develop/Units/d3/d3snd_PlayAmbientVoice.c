extern float g_699b0c;
extern int g_773de4;
extern int g_7f3e20[];



int sb_PlayVoice(int, int, int, int, int, int, int);

/* ADDRESS: GOLDDE 0x005009d0 */
void d3snd_PlayAmbientVoice(int soundName, int volume, int pitch)
{
	int h;

	h = sb_PlayVoice(0, soundName, 0, 0x3f, (volume * g_699b0c), 1, pitch);
	if (g_773de4 < 0x10) {
		g_7f3e20[g_773de4] = h;
		g_773de4++;
	}
}
