extern char str_fmt_float[];


int sprintf(char*, const char*, ...);
void io_WriteRegistryString(int, int, void*);

void io_WriteRegistryFloat(int key, int name, float value)
{
	char buf[0x80];

	sprintf(buf, str_fmt_float, value);
	io_WriteRegistryString(key, name, buf);
}
