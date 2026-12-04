extern char str_tmp[4];
#if defined(REBREW_GOLDDE)
#define RAW_PACKET_ALLOC_TAG str_tmp
#else
#define RAW_PACKET_ALLOC_TAG ((const char*) 0x67d940)
#endif
#include <string.h>

int __cdecl gm_LookupEntityRecordById(int value);
void* __cdecl m_alloc(unsigned int size, const char* tag);
void __cdecl m_FreeTracked(void* p);
void __cdecl cm_StageRawPacketPayload(unsigned short size, void* p);
int __cdecl cm_EnqueueClientPacket(void* rec);

/* ADDRESS: GOLDTL 0x004c5580 */
/* ADDRESS: GOLDDE 0x004b2f40 */
int __cdecl cm_SendRawEntityPacket(char* rec, int size, char* src)
{
	char tmp[0x9c];
	char* p;

	tmp[0] = 0x1c;
	if (gm_LookupEntityRecordById(*(int*) (rec + 8)) == 0)
		return -1;
	p = m_alloc(size + 0xf8, RAW_PACKET_ALLOC_TAG);
	memcpy(p, rec, 0xf8);
	memcpy(p + 0xf8, src, size);
	cm_StageRawPacketPayload(size + 0xf8, p);
	m_FreeTracked(p);
	return cm_EnqueueClientPacket(tmp);
}
