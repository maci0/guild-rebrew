

extern int msx_TrackFadeDuration; /* 0x005f74c0 */

void __cdecl msx_SetAudioFadeDuration(int value)
{
    msx_TrackFadeDuration = value;
}
