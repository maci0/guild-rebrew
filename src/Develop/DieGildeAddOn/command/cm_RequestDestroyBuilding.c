


void cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b3890 */
void cm_RequestDestroyBuilding(int value)
{
	char buf[0x9c];

	buf[0] = 0x3b;
	*(int*) (buf + 0x10) = value;
	cm_EnqueueClientPacket(buf);
}
