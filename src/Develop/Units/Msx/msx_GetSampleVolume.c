

int __cdecl msx_FindSampleHandleIndex(int);
typedef int (__stdcall* f)(int);

extern int msx_Initialized;
int __cdecl msx_GetSampleVolume(int key, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(key) >= 0) {
			*out = (*(f*) 0x6623e0)(key);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
