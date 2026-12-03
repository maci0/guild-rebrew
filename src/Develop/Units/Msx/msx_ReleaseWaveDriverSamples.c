int __cdecl msx_FindWaveDriverIndex(int);
int __cdecl msx_ReleaseSampleHandle(int);

extern int msx_Initialized;
extern int * msx_SampleHandles[16];
/* ADDRESS: GOLDTL 0x0042a700 */
int __cdecl msx_ReleaseWaveDriverSamples(int obj)
{
	int i;
	int k;
	int v;
	int r = 0;

	if (msx_Initialized != 0) {
		i = msx_FindWaveDriverIndex(obj);
		if (i >= 0) {
			for (k = 0; k < *(int*) (obj + 0x18); k++) {
				v = (*(int**) ((char*) msx_SampleHandles + i * 4))[k];
				if (v != 0) {
					v = msx_ReleaseSampleHandle(v);
					if (v == -1) {
						r |= v;
					}
				}
			}
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
