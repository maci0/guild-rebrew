void __cdecl d2_SetBlitParams(int a0, int a1, int a2, unsigned short width, unsigned short height, unsigned char mode)
{
	*(unsigned int*) 0xf8a63c = (unsigned int) height;
	*(unsigned int*) 0xf8a634 = (unsigned int) width;
	*(unsigned char*) 0xf8a648 = mode;
}
