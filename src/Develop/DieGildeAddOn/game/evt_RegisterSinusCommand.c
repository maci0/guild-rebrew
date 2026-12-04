extern char str_sinus[6];
void __cdecl sinus(void);


int __cdecl evt_ImportCommand(const char*, void*, int, int, ...);

void __cdecl evt_RegisterSinusCommand(void)
{
	evt_ImportCommand(str_sinus, (void*) sinus, 7, 1, 7);
}
