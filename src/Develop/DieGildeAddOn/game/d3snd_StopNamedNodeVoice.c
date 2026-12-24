int strncmp(const char* a, const char* b, unsigned int n);
void d3snd_StopSourceVoiceSafe(int a);

/* ADDRESS: GOLD 0x005127f0 */
/* ADDRESS: GOLDDE 0x005127c0 */
void d3snd_StopSceneObjectSfxVoice(char* s)
{
	int p;

	if (strncmp(s, "sfx_", 4) == 0) {
		p = *(int*) (s + 0x20c);
		if (p != 0) {
			d3snd_StopSourceVoiceSafe(p);
		}
	}
}
