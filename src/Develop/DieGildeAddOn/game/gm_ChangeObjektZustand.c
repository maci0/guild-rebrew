extern char str_gm_ChangeObjektZustand_Could_not_find_Object[];

unsigned char* gm_QueryEntities(int list, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
int sprintf(char* buf, const char* fmt, ...);
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
void cm_AppendPacketFieldValue(int a, int b, int c, char* v);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDDETL 0x004fabc0 */
/* ADDRESS: GOLDDE 0x0050ca50 */
void gm_ChangeObjektZustand(int id, int delta)
{
	char buf[0x80];
	char v;
	unsigned char* r;

	v = delta;
	r = gm_QueryEntities(0, 2, 7, 1, id);
	if (r == 0) {
		sprintf(buf, str_gm_ChangeObjektZustand_Could_not_find_Object, id);
		return;
	}
	if (r[0x12] + delta < 0) {
		v = 0;
	}
	cm_BeginPacketFieldDelta((char*) r, id);
	cm_AppendPacketFieldValue(1, 1, 0x12, &v);
	cm_RequestChangeAttribute();
}
