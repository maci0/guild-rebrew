


void __cdecl cm_EnqueueClientPacket(void*);

void __cdecl strncpy(void*, int, int);

/* ADDRESS: GOLDDE 0x004b3790 */
void __cdecl cm_RequestPlayAnimation(int entity_id, int anim_name, char count)
{
	char buf[0x9c];

	*(int*) (buf + 0x10) = entity_id;
	buf[0] = 0x37;
	*(char*) (buf + 0x44) = count;
	strncpy(buf + 0x14, anim_name, 0x2f);
	cm_EnqueueClientPacket(buf);
}
