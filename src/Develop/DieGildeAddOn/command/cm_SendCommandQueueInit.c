

void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b1980 */
/* ADDRESS: GOLD 0x004c3600 */
void __cdecl cm_SendCommandQueueInit(void)
{
	char buf[0x9c];

	buf[0] = 3;
	*(int*) (buf + 0x10) = 0xa03ef57c;
	*(int*) (buf + 0x14) = 0;
	cm_EnqueueClientPacket(buf);
}
