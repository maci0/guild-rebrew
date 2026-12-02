


void __cdecl cm_EnqueueClientPacket(void*);

void __cdecl strncpy(void*, int, int);

/* ADDRESS: GOLDDE 0x004b28c0 */
void __cdecl cm_SendLogAction(int source)
{
	char buf[0x9c];

	buf[0] = 5;
	strncpy(buf + 0x10, source, 0x80);
	cm_EnqueueClientPacket(buf);
}
