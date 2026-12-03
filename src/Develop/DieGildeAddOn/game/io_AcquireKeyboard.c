

typedef int (__stdcall* INPUT_ACQUIRE_FN)(int*);

extern int io_MouseDevice;
/* ADDRESS: GOLDDE 0x00410420 */
int __cdecl io_AcquireKeyboard(int acquire)
{
	int* obj;

#ifdef REBREW_GOLD
	obj = *(int**) &io_MouseDevice;
#elif defined(REBREW_GOLDDE)
	obj = *(int**) &io_MouseDevice;
#else
	obj = *(int**) &io_MouseDevice;
#endif
	if (obj == 0) {
		return 0;
	}
	if (acquire != 0) {
		if (((INPUT_ACQUIRE_FN) ((int*) *obj)[7])(obj) < 0) {
			return 0;
		}
	} else {
		((INPUT_ACQUIRE_FN) ((int*) *obj)[8])(obj);
	}
	return 1;
}
