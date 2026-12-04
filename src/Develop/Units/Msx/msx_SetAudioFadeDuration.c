

extern int msx_TrackFadeDuration; /* 0x005f74c0 */

void msx_SetAudioFadeDuration(int value)
{
    msx_TrackFadeDuration = value;
}
