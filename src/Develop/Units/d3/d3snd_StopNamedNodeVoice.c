int strncmp(const char* a, const char* b, unsigned int n);
void d3snd_StopSourceVoiceSafe(int a);

/* ADDRESS: GOLD 0x005127f0 */
void d3snd_StopNamedNodeVoice(char* s)
{
	int p;

	if (strncmp(s, (const char*) 0x623240, 4) == 0) {
		p = *(int*) (s + 0x20c);
		if (p != 0) {
			d3snd_StopSourceVoiceSafe(p);
		}
	}
}
