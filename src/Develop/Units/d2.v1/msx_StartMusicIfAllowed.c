extern int cut_SkipMode;



void d3snd_StopTrackedVoices(void);
void msx_OverrideMusicTrack(void);

/* ADDRESS: GOLDDE 0x004d1810 */
void msx_StartMusicIfAllowed(void)
{
	if (cut_SkipMode == 0) {
		d3snd_StopTrackedVoices();
		msx_OverrideMusicTrack();
	}
}
