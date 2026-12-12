#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

char* gm_LookupEntityRecordById(int id);
float gm_GetEntitySkill(char* entity, int skill_index);
int srv_GetEntityOfficeSlot(unsigned char* entity, void* role_out, void* slot_out);
int amt_SendOfficeCommand(unsigned char id, unsigned char* ea, unsigned char* eb, int x1, int x2);
void io_FormatTextBuffer(char* output, int format_selector, ...);
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);

extern char str_empty[];
/* ADDRESS: GOLD 0x004debe0 */
void cut_HandleDuellOfficeLoss(char* duel)
{
	int slot[6];
	int role[6];
	char buf[0x400];
	char* first;
	char* second;
	char* w;
	char* p;
	int textId;

	first = gm_LookupEntityRecordById(*(int*) (duel + 0x34));
	second = gm_LookupEntityRecordById(*(int*) (duel + 0x38));
	if (first != 0 && second != 0) {
		w = second;
		if (!(gm_GetEntitySkill(first, 3) > gm_GetEntitySkill(second, 3))) {
			w = first;
		}
		if (*(unsigned char*) (w + 0x166) != 0) {
			if (srv_GetEntityOfficeSlot((unsigned char*) w, role, slot) != 0) {
				if (*(int*) (duel + 0xc) == *(int*) (0x770b84 + gm_LocalPlayerSlot * 0x21c)) {
					amt_SendOfficeCommand((unsigned char) slot[0], 0, 0, 4, 0xff);
					p = (char*) 0x770b82;
					do {
						if (*p == 6 || *p == 7) {
							if (*(unsigned char*) (w + 9) != 0) {
								textId = 0x10c9;
							} else {
								textId = 0x10c8;
							}
							io_FormatTextBuffer(buf, 0x10c7, *(unsigned short*) w, textId);
							he_PostEntityMessage(*(int*) (p + 2), -1, buf, 0, 0x5fe, str_empty);
						}
						p += 0x21c;
					} while ((int) p < 0x7d5f82);
				}
			}
		}
	}
}
#else
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
char* gm_LookupEntityRecordById(int id);
int srv_GetEntityOfficeSlot(unsigned char* entity, void* role_out, void* slot_out);
int amt_SendOfficeCommand(unsigned char id, unsigned char* ea, unsigned char* eb, int x1, int x2);
void io_FormatTextBuffer(void* out, int id, ...);
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);

extern char g_7f4ca2[];
extern char str_empty[];

/* ADDRESS: GOLDDE 0x004ccf10 */
void cut_HandleDuellOfficeLoss(char* duel)
{
	char* first;
	char* second;
	char* w;
	char* p;
	int slot[6];
	int role[6];
	char buf[0x400];
	int* base;
	int* rec;
	int id;
	unsigned char flag;
	unsigned short wid;
	int val;

	first = gm_LookupEntityRecordById(*(int*) (duel + 0x34));
	second = gm_LookupEntityRecordById(*(int*) (duel + 0x38));
	if (first != 0 && second != 0) {
		w = gm_GetEntitySkill(first, 3) > gm_GetEntitySkill(second, 3) ? second : first;
		if (*(unsigned char*) (w + 0x166) != 0) {
			if (srv_GetEntityOfficeSlot((unsigned char*) w, role, slot) != 0) {
				base = (int*) g_7f4ca2;
				id = *(int*) (duel + 0xc);
				if (id == *(int*) (base + 1)) {
					amt_SendOfficeCommand(*(unsigned char*) slot, 0, 0, 4, 0xff);
					p = g_7f4ca2;
					do {
						flag = *p;
						if (flag == 6 || flag == 7) {
							rec = (int*) (p + 2);
							wid = *(unsigned short*) w;
							val = (*(unsigned char*) (w + 9) != 0) + 0x10c8;
							io_FormatTextBuffer(buf, 0x10c7, wid, val);
							he_PostEntityMessage(*(int*) rec, -1, buf, 0, 0x5fe, str_empty);
						}
						p += 0x21c;
					} while ((int) p < (int) (g_7f4ca2 + 0x65400));
				}
			}
		}
	}
}
#endif
