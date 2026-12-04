extern char str_sinus[6];
void sinus(void);


int evt_ImportCommand(const char*, void*, int, int, ...);

void evt_RegisterSinusCommand(void)
{
	evt_ImportCommand(str_sinus, (void*) sinus, 7, 1, 7);
}
