int cm_StageRawPacketPayload(unsigned short n, void* src);
int cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDTL 0x004c59b0 */
void cm_RequestCreateCutscene(void* source)
{
	char buf[0x9c];

	buf[0] = 0x28;
	cm_StageRawPacketPayload(0x114, source);
	cm_EnqueueClientPacket(buf);
}
