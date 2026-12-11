#include "Develop/client_types.h"
#if defined(REBREW_SERVERDE)
extern int gm_CurrentYear;
#define CM_GAME_CLOCK ((char*)&gm_CurrentYear)
#else
extern pos14_7f4c00 gm_GameTime;
#define CM_GAME_CLOCK ((char*)&gm_GameTime)
#endif



#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

typedef struct
{
	int a;
	int b;
	int c;
	short d;
} Quad4;
/* SIZE 0x10 */

int gm_CompareGameTime(char*, char*);

/* ADDRESS: GOLDDE 0x004b30c0 */
int cm_RequestUpdateGameTime(Quad4* stamp)
{
	char buf[0x9c];

	if (gm_CompareGameTime((char*)stamp, CM_GAME_CLOCK) == 0) {
		return -1;
	}
	buf[0] = 0x1e;
	*(int*) (buf + 0x10) = stamp->a;
	*(int*) (buf + 0x14) = stamp->b;
	*(int*) (buf + 0x18) = stamp->c;
	*(short*) (buf + 0x1c) = stamp->d;
	return cm_EnqueueClientPacket((struct pkt99*)buf);
}
