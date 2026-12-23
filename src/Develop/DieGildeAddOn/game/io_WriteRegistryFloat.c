
int sprintf(char*, const char*, ...);
void io_WriteRegistryString(int, int, void*);

void io_WriteRegistryFloat(int key, int name, float value)
{
	char buf[0x80];

	sprintf(buf, "%f", value);
	io_WriteRegistryString(key, name, buf);
}
