

int __cdecl msx_FindWaveDriverIndex(int);
typedef int (__stdcall* f)(int);

extern int msx_Initialized;
int __cdecl msx_GetActiveSampleCount(int* input, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindWaveDriverIndex((int) input) >= 0) {
			*out = (*(f*) 0x6623ec)(*input);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
