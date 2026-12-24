
int sprintf(char* buf, const char* fmt, ...);

char d3_FormatObjectLodDebugInfo(void* context)
{
	char buf[0x100];

	sprintf(
		buf,
		"Name: %s    active_lod: %x    fl.type: %i   fl.oldtype: %i ",
		context,
		*(int*) ((char*) context + 0x1cc),
		*(int*) ((char*) context + 0x218),
		*(int*) ((char*) context + 0x21c)
	);
	return 1;
}
