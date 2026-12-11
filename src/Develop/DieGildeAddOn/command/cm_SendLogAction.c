


void cm_EnqueueClientPacket(void*);

void strncpy(void*, const char*, int);

/* ADDRESS: GOLDDE 0x004b28c0 */
void cm_SendLogAction(char* source)
{
	char buf[0x9c];

	buf[0] = 5;
	strncpy(buf + 0x10, source, 0x80);
	cm_EnqueueClientPacket(buf);
}
