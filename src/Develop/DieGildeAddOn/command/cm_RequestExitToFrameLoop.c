

void cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDTL 0x004c5770 */
void cm_RequestExitToFrameLoop(void)
{
	char buf[0x9c];

	buf[0] = 0x1f;
	cm_EnqueueClientPacket(buf);
}
