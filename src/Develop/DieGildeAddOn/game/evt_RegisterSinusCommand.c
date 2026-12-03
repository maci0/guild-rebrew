void __cdecl sinus(void);


int __cdecl evt_ImportCommand(const char*, void*, int, int, ...);

void __cdecl evt_RegisterSinusCommand(void)
{
	evt_ImportCommand((const char*) 0x675bb4, (void*) sinus, 7, 1, 7);
}
