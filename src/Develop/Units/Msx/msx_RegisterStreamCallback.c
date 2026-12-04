

int __cdecl msx_FindStreamIndex(int);
typedef int (__stdcall* f)(int, int);

extern int msx_Initialized;
int __cdecl msx_RegisterStreamCallback(int streamHandle, int callback)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			(*(f*) 0x00662440)(streamHandle, callback);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
