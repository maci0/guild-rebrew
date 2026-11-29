

int __cdecl evt_ImportCommand(const char*, void*, int, int, ...);

void __cdecl evt_RegisterSinusCommand(void)
{
	evt_ImportCommand((const char*) 0x675bb4, (void*) 0x40c3b0, 7, 1, 7);
}
