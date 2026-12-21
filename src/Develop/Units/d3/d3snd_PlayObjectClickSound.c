extern int d3snd_ObjectClickSampleBank;
extern int d3snd_WorkerClickNoiseBank;
extern char str_ARBEITER_KOMMENTARE_KLICK[];

unsigned short gm_RandomMod(int);
int d3snd_PlaySoundEffect(int, int, char*, int);

/* ADDRESS: GOLDDETL 0x004b0ff0 */
/* ADDRESS: GOLDDE 0x004c2c70 */
void d3snd_PlayObjectClickSound(unsigned short* e)
{
	int r;

	r = gm_RandomMod(2);
	if (*((char*) e + 2) == 0x14) {
		r = 0;
	}
	if (d3snd_ObjectClickSampleBank != 0 && r == 0) {
		d3snd_PlaySoundEffect(*e, d3snd_ObjectClickSampleBank, str_ARBEITER_KOMMENTARE_KLICK, -1);
		return;
	}
	if (d3snd_WorkerClickNoiseBank != 0 && r == 1) {
		d3snd_PlaySoundEffect(*e, d3snd_WorkerClickNoiseBank, str_ARBEITER_KOMMENTARE_KLICK, -1);
	}
}
