

void d3_ApplyGraphicsOptions(void);
void msx_ApplyAudioSettings(void);
void gm_ApplyGameSettings(void);

void main_ApplyAllSettings(void)
{
	d3_ApplyGraphicsOptions();
	msx_ApplyAudioSettings();
	gm_ApplyGameSettings();
}
