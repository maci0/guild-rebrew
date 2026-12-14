#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#if defined(REBREW_SERVERDE)
#define CM_LOAD_TAG "cm_LoadBuf"
char* cm_LoadBuf;
unsigned int cm_LoadBufSize;
unsigned int cm_LoadBufOffset;
#else
char str_cm_LoadBuf[] = "cm_LoadBuf";
#define CM_LOAD_TAG str_cm_LoadBuf
extern unsigned int cm_LoadBufSize;
#endif

/* ADDRESS: GOLD 0x004c6a90 */
/* ADDRESS: GOLDTL 0x004c7630 */
/* ADDRESS: GOLDDE 0x004b4e10 */
int cm_AllocateLoadBuffer(void* packet, char* reply)
{
	int n;

	n = *(int*) ((char*) packet + 0x10);
	cm_LoadBufSize = n;
	cm_LoadBuf = (char*) m_alloc(n, CM_LOAD_TAG);
	cm_LoadBufOffset = 0;
	if (reply != 0) {
		*reply = 1;
	}
	return 0;
}
