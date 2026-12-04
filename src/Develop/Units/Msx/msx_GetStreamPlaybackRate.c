

int __cdecl msx_FindStreamIndex(int);
typedef int (__stdcall* f)(int);

extern int msx_Initialized;
int __cdecl msx_GetStreamPlaybackRate(int streamHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*out = (*(f*) 0x0066242c)(streamHandle);
		} else {
			result = -1;
		}
	} else {
		result = -1;
	}
	return result;
}
