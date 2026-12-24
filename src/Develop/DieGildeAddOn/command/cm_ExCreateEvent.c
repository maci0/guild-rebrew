#include "Develop/client_types.h"

#include <string.h>
typedef Msg_aed340 CM_EVENT_REQUEST;
/* SIZE 0xf8 */

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/net/nt_connection.h"
/* The text follows the request. */
#define cm_MessageBoxText ((char*) &cm_IncomingPacketData[sizeof(CM_EVENT_REQUEST)])

int d2_IsPrivilegeMessageEnabled(int);
char* he_CreateEventFromRequest(CM_EVENT_REQUEST*);

/* ADDRESS: GOLDTL 0x004c9160 */
/* ADDRESS: GOLD 0x004c85c0 */
/* ADDRESS: GOLDDETL 0x004b6940 */
/* ADDRESS: GOLDDE 0x004c85c0 */
int cm_ExCreateEvent(char* packet, char* reply)
{
	CM_EVENT_REQUEST m;
	char* o;
	char* w;
	char* s2;

	m = *(CM_EVENT_REQUEST*) cm_IncomingPacketData;
	o = (char*) gm_LookupEntityRecordById(m.who);
	if (nt_ClientSocket != -1) {
		if (m.flags & 1) {
			if (o == 0) {
				return 1;
			}
			if (o[2] == 7 || (o[2] != 6 && reply == 0)) {
				return 1;
			}
		}
		if (reply == 0 && (m.flags & 2)) {
			m.flags &= ~2;
			m.flags |= 4;
		}
		he_NextEventSerial = *(int*) (packet + 0x10);
	}
	if (m.type == 0x11 && d2_IsPrivilegeMessageEnabled(m.f58) != 0) {
		return 0;
	}
	w = he_CreateEventFromRequest(&m);
	if (w == 0) {
		return 1;
	}
	if (*w == 0x11) {
		if (w[0xf0] & 0x10) {
			s2 = cm_MessageBoxText + strlen(cm_MessageBoxText) + 1;
			*(char**) (w + 0x7c) = (char*) m_alloc(strlen(s2) + strlen(cm_MessageBoxText) + 2, "messagebox");
			strcpy(*(char**) (w + 0x7c), cm_MessageBoxText);
			strcpy(*(char**) (w + 0x7c) + strlen(cm_MessageBoxText) + 1, s2);
			*(int*) (w + 0x80) = strlen(s2) + strlen(cm_MessageBoxText) + 2;
		}
		else {
			*(char**) (w + 0x7c) = (char*) m_alloc(strlen(cm_MessageBoxText) + 1, "messagebox");
			strcpy(*(char**) (w + 0x7c), cm_MessageBoxText);
			*(int*) (w + 0x80) = strlen(*(char**) (w + 0x7c)) + 1;
		}
	}
	if (reply != 0) {
		reply[0] = 1;
		reply[1] = 4;
		*(char**) (reply + 6) = w;
	}
	return 0;
}
