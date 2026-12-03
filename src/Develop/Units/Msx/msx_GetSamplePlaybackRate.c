

int __cdecl msx_FindSampleHandleIndex(int);
typedef int (__stdcall* f)(int);

extern int msx_Initialized;
int __cdecl msx_GetSamplePlaybackRate(int sampleHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = (*(f*) 0x6623d8)(sampleHandle);
		} else {
			result = -1;
		}
	} else {
		result = -1;
	}
	return result;
}
