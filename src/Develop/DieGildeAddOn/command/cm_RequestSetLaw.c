


void cm_EnqueueClientPacket(void*);

#pragma pack(push, 1)

typedef struct
{
	int a;
	int b;
	char c;
} SET_LAW_BODY;
/* SIZE 0x9 */

#pragma pack(pop)

/* ADDRESS: GOLDDE 0x004b3cb0 */
void cm_RequestSetLaw(SET_LAW_BODY* body)
{
	char buf[0x9c];

	buf[0] = 0x46;
	*(SET_LAW_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket(buf);
}
