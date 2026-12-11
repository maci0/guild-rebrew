


void cm_EnqueueClientPacket(void*);

typedef struct CM_LOAD_CHUNK_BODY {
	int v[0x20];
} CM_LOAD_CHUNK_BODY;
/* SIZE 0x80 */

/* ADDRESS: GOLDDE 0x004b2880 */
void cm_SendLoadChunk(CM_LOAD_CHUNK_BODY* data)
{
	char buf[0x9c];

	buf[0] = 9;
	*(CM_LOAD_CHUNK_BODY*) (buf + 0x10) = *data;
	cm_EnqueueClientPacket(buf);
}
