extern char sb_WaveDriver[];

// sb_SetMasterVolume — if(*0x6b7d7c) msx_SetMasterVolume(*0x6b7d7c, arg).

int __cdecl msx_SetMasterVolume(int, int);

/* ADDRESS: GOLDDE 0x00420660 */
void __cdecl sb_SetMasterVolume(int volume)
{
	int driver_handle;
	driver_handle = *(int*) &sb_WaveDriver;
	if (driver_handle != 0) {
		msx_SetMasterVolume(driver_handle, volume);
	}
}
