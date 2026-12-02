extern char str_fmt_float[];


void __cdecl sprintf(void*, void*, double);
void __cdecl io_WriteRegistryString(int, int, void*);

void __cdecl io_WriteRegistryFloat(int key, int name, float value)
{
	char buf[0x80];

	sprintf(buf, str_fmt_float, (double) value);
	io_WriteRegistryString(key, name, buf);
}
