extern char str_sfx[];
/* d3snd_StopSceneObjectSfxVoice -- tail-call the notifier when the record is present. */

int strncmp(int, int, int);
void d3snd_StopSourceVoiceSafe(int);

/* ADDRESS: GOLDTL 0x00515f30 */
/* ADDRESS: GOLDDETL 0x005009a0 */
void d3snd_StopSceneObjectSfxVoice(int record)
{
	if (strncmp(record, (int) &str_sfx, 4) != 0) {
		return;
	}
	if (*(int*) (record + 0x210) == 0) {
		return;
	}
	d3snd_StopSourceVoiceSafe(*(int*) (record + 0x210));
}
