/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_NACHRICHTEN_HS_66[];
extern char str_NACHRICHTEN_HS_67[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */
void cm_AppendPacketFieldValue(int a, int b, int off, char* v);
void cm_RequestChangeAttribute(void);
void io_FormatTextBuffer(char* buf, int id, ...);
void he_PostEntityMessage(int h, int a, char* text, int b, int c, char* snd);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
/* ADDRESS: GOLDDETL 0x004fac40 */
/* ADDRESS: GOLDDE 0x0050cad0 */
void gm_AdjustGebaeudeCondition(char* o, int delta)
{
	char d;
	char other[0x400];
	char same[0x400];
	unsigned char* rec;
	char* p;

	d = delta;
	if (delta + o[0x5c] < 0) {
		d = -o[0x5c];
	}
	if (delta + o[0x5c] > 100) {
		d = 100 - o[0x5c];
	}
	cm_BeginPacketFieldDelta(o, *(int*) (o + 1));
	cm_AppendPacketFieldValue(1, 1, 0x5c, &d);
	cm_RequestChangeAttribute();
	if (*o != 0 && d + o[0x5c] <= 0) {
		rec = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *o];
		if (*rec != 0xf && *rec != 0x1c && *rec != 0x1b && *rec != 0xa && *rec != 6 && *rec < 0x17 && *rec != 0x10) {
			for (p = gm_EntityIdField; (int) p < (int) (gm_EntityIdField + 0x65400); p += sizeof(ENTITY_RECORD)) {
				if (*(unsigned char*) (p - 2) == 6 || *(unsigned char*) (p - 2) == 7) {
					if (*(unsigned short*) (p - 4) != *(unsigned short*) (o + 0x27)) {
						io_FormatTextBuffer(other, 0x1c52, *(unsigned short*) (o + 0x27), o);
						he_PostEntityMessage(*(int*) p, -1, other, 0, 0x5fe, str_NACHRICHTEN_HS_67);
					}
					else {
						io_FormatTextBuffer(same, 0x1c53, o);
						he_PostEntityMessage(*(int*) p, -1, same, 0, 0x5fe, str_NACHRICHTEN_HS_66);
					}
				}
			}
			cm_RequestDestroyBuilding(*(int*) (o + 1));
		}
	}
}
