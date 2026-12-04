extern char g_6a1f7c[];
/* d3snd_StopSceneObjectSfxVoice — tail-call the notifier when the record is present. */

int strncmp(int, int, int);
void d3snd_StopSourceVoiceSafe(int);

/* ADDRESS: GOLDTL 0x00515f30 */
/* ADDRESS: GOLDDE 0x005009a0 */
void d3snd_StopSceneObjectSfxVoice(int record)
{
	if (strncmp(record, (int) &g_6a1f7c, 4) != 0) {
		return;
	}
	if (*(int*) (record + 0x210) == 0) {
		return;
	}
	d3snd_StopSourceVoiceSafe(*(int*) (record + 0x210));
}
