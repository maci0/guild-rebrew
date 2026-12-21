typedef int(__stdcall* INPUT_ACQUIRE_FN)(int*);

extern int io_MouseDevice;
/* ADDRESS: GOLDDETL 0x00410420 */
/* ADDRESS: GOLDDE 0x00410710 */
int io_AcquireKeyboard(int acquire)
{
	int* obj;

#ifdef REBREW_GOLD
	obj = *(int**) &io_MouseDevice;
#elif defined(REBREW_GOLDDETL)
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
	}
	else {
		((INPUT_ACQUIRE_FN) ((int*) *obj)[8])(obj);
	}
	return 1;
}
