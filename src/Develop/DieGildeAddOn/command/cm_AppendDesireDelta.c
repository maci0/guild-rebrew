#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

/* ADDRESS: GOLD 0x004c3eb0 */
/* ADDRESS: GOLDTL 0x004c4820 */
/* ADDRESS: GOLDDETL 0x004b2230 */
/* ADDRESS: GOLDDE 0x004c3eb0 */
int cm_AppendDesireDelta(unsigned char kind, int value)
{
	unsigned char* p;

	if (cm_SecondaryPacketBytes + 5 >= 0x77) {
		return 1;
	}
	p = &cm_SecondaryPacketDelta.data[cm_SecondaryPacketBytes];
	cm_SecondaryPacketBytes += 5;
	cm_SecondaryPacketDelta.count++;
	p[0] = kind;
	*(int*) (p + 1) = value;
	return 0;
}
