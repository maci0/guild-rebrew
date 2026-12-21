/* ADDRESS: GOLDDE 0x0047ced0 */
void d2_SetBlitParams(void* dst, void* src, void* buffer, short width, short height, short mode)
{
	*(unsigned int*) 0xf8a63c = (unsigned short) height;
	*(unsigned int*) 0xf8a634 = (unsigned short) width;
	*(unsigned char*) 0xf8a648 = (unsigned char) mode;
}
