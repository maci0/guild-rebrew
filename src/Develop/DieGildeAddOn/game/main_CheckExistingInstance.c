__declspec(dllimport) void* __stdcall CreateMutexA(void*, int, const char*);
__declspec(dllimport) unsigned long __stdcall GetLastError(void);

/* ADDRESS: GOLDDETL 0x0051fea0 */
/* ADDRESS: GOLDDE 0x00531b50 */
int main_CheckExistingInstance(void** mutexOut)
{
	void* mutex;

	mutex = CreateMutexA(0, 1, "Die Gilde");
	if (mutex != 0) {
		*mutexOut = mutex;
		return GetLastError() == 0xb7;
	}
	return -1;
}
