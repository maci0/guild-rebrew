extern char d3_ObjectLodDebugFmt[];


void sprintf(void*, void*, void*, int, int, int);

char d3_FormatObjectLodDebugInfo(void* context)
{
	char buf[0x100];

	sprintf(buf, d3_ObjectLodDebugFmt, context, *(int*) ((char*) context + 0x1cc),
	    *(int*) ((char*) context + 0x218), *(int*) ((char*) context + 0x21c));
	return 1;
}
