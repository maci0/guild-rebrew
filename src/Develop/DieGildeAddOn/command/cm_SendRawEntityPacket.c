#if !defined(REBREW_SERVERDE)
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#endif
#include "Develop/Units/m_alloc/m_alloc.h"
#if defined(REBREW_SERVERDE)
#define RAW_PACKET_ALLOC_TAG "tmp"
#else
extern char str_tmp[4];
#define RAW_PACKET_ALLOC_TAG str_tmp
#endif
#include <string.h>

#if defined(REBREW_SERVERDE)
int gm_LookupEntityRecordById(int value);
#else
ENTITY_SLOT* gm_LookupEntityRecordById(int value);
#endif
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command.h"
#if !defined(REBREW_SERVERDE)
#endif
#if defined(REBREW_SERVERDE)
#define RAW_PACKET_ALLOC_TAG "tmp"
#else
#define RAW_PACKET_ALLOC_TAG str_tmp
#endif

#if defined(REBREW_SERVERDE)
int gm_LookupEntityRecordById(int value);
#else
ENTITY_SLOT* gm_LookupEntityRecordById(int value);
#endif

/* ADDRESS: GOLD 0x004c4bc0 */
/* ADDRESS: GOLDTL 0x004c5580 */
/* ADDRESS: GOLDDETL 0x004b2f40 */
/* ADDRESS: GOLDDE 0x004c4bc0 */
int cm_SendRawEntityPacket(char* rec, int size, char* src)
{
	char tmp[0x9c];
	char* p;

	tmp[0] = 0x1c;
	if (gm_LookupEntityRecordById(*(int*) (rec + 8)) == 0) {
		return -1;
	}
	p = m_alloc(size + 0xf8, RAW_PACKET_ALLOC_TAG);
	memcpy(p, rec, 0xf8);
	memcpy(p + 0xf8, src, size);
	cm_StageRawPacketPayload(size + 0xf8, p);
	m_FreeTracked(p);
	return cm_EnqueueClientPacket((struct pkt99*) tmp);
}
