/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char str_empty[];
float gm_RandomFloat01(void);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);
void gm_ModifyHealth(int, int);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int d2_ShowModalMessageBox(char*, int);

/* Inferred name; native Gold office-action and notification handler. */
/* ADDRESS: GOLD 0x004e9ce0 */
/* ADDRESS: GOLDDE 0x004e9ce0 */
unsigned int amt_ExecuteOfficeAction(ENTITY_SLOT* e, unsigned int* target)
{
	float f;
	int sign;
	int value;
	int n;
	int i;
	int k;
	char* p;
	ENTITY_SLOT* h;
	int id1;
	int id2;
	int slot[6];
	OFFICE_SLOT arr[6];
	int role[6];
	char buf[0x400];
	char buf2[0x400];

	f = gm_RandomFloat01();
	sign = (f > 0.3f) ? 1 : -1;

	if (e->grade.c == 0x1e) {
		if (target[0] != 1) {
			return 0;
		}
		h = gm_LookupEntityRecordById(target[1]);
		if (h == 0) {
			return 0;
		}
		if (h->f_166.c == 0) {
			return 0;
		}
		if (((char*) h) == ((char*) e)) {
			return 0;
		}
		if (srv_GetEntityOfficeSlot((unsigned char*) h, role, slot) == 0) {
			return 0;
		}
		if (f > 0.3f) {
			amt_SendOfficeCommand(slot[0], 0, 0, 4, 0xff);
		}
		gm_ModifyHealth(e->entity_id.s32, -8);
		cm_RequestChangeBits(e->entity_id.s32, 0x1c8, 4, 0x10000000, 0);
		if (f > 0.3f) {
			if (7 == h->entity_state.c || 6 == h->entity_state.c) {
				io_FormatTextBuffer(buf, 0x1684);
				he_PostEntityMessage(h->entity_id.s32, -1, buf, 0, 0x5fb, str_empty);
			}
			io_FormatTextBuffer(buf, 0x1682, h->entity_index.u16, h->entity_index.u16);
			p = gm_EntityIdField;
			do {
				if ((7 == p[-2] || 6 == p[-2]) && *(int*) p != h->entity_id.s32 && *(int*) p != e->entity_id.s32) {
					he_PostEntityMessage(*(int*) p, -1, buf, 0, 0x5fe, str_empty);
				}
				p += 0x21c;
			} while ((int) p < (int) (gm_EntityIdField + 0x65400));
			if (e->entity_state.c == 6) {
				io_FormatTextBuffer(buf, 0x1680, h->entity_index.u16, h->entity_index.u16);
				d2_ShowModalMessageBox(buf, 0);
			}
		}
		else {
			if (7 == h->entity_state.c || 6 == h->entity_state.c) {
				io_FormatTextBuffer(buf, 0x1685);
				he_PostEntityMessage(h->entity_id.s32, -1, buf, 0, 0x5fb, str_empty);
			}
			io_FormatTextBuffer(buf, 0x1683, h->entity_index.u16, h->entity_index.u16);
			p = gm_EntityIdField;
			do {
				if ((7 == p[-2] || 6 == p[-2]) && *(int*) p != h->entity_id.s32 && *(int*) p != e->entity_id.s32) {
					he_PostEntityMessage(*(int*) p, -1, buf, 0, 0x5fe, str_empty);
				}
				p += 0x21c;
			} while ((int) p < (int) (gm_EntityIdField + 0x65400));
			if (e->entity_state.c == 6) {
				io_FormatTextBuffer(buf, 0x1681, h->entity_index.u16, h->entity_index.u16);
				d2_ShowModalMessageBox(buf, 0);
			}
		}
		return sign;
	}

	if (e->grade.c != 0x1f && e->grade.c != 0x21) {
		if (e->grade.c != 0x20) {
			return 0;
		}
		if (target[0] != 4) {
			return 0;
		}
		if (target[1] < 1 || target[1] > 6) {
			return 0;
		}
		if (f > 0.3f) {
			float g;
			n = amt_FindOfficeSlotsByKind(target[1], 6, arr);
			g = gm_GetEntitySkill((char*) e, 4);
			value = (((gm_RandomFloat01() + 1.0f) * g * 15.0f + 5.0) * 2.55f);
			for (k = 0; k < n; k++) {
				id1 = arr[k].mplayerid;
				if (id1 != e->entity_id.s32 && id1 != -1) {
					cm_RequestCopyEntityData(e->entity_id.s32, id1, value, 1);
				}
			}
		}
		gm_ModifyHealth(e->entity_id.s32, -8);
		cm_RequestChangeBits(e->entity_id.s32, 0x1c8, 4, 0x10000000, 0);
		if (f > 0.3f) {
			io_FormatTextBuffer(buf, 0x167a, target[1] + 0x1663);
			p = gm_EntityIdField;
			do {
				if ((7 == p[-2] || 6 == p[-2]) && *(int*) p != e->entity_id.s32) {
					he_PostEntityMessage(*(int*) p, -1, buf, 0, 0x5fd, str_empty);
				}
				p += 0x21c;
			} while ((int) p < (int) (gm_EntityIdField + 0x65400));
			if (e->entity_state.c == 6) {
				io_FormatTextBuffer(buf, 0x1678, target[1] + 0x1663);
				d2_ShowModalMessageBox(buf, 0);
			}
		}
		else {
			io_FormatTextBuffer(buf, 0x167b, target[1] + 0x1663);
			p = gm_EntityIdField;
			do {
				if ((7 == p[-2] || 6 == p[-2]) && *(int*) p != e->entity_id.s32) {
					he_PostEntityMessage(*(int*) p, -1, buf, 0, 0x5fe, str_empty);
				}
				p += 0x21c;
			} while ((int) p < (int) (gm_EntityIdField + 0x65400));
			if (e->entity_state.c == 6) {
				io_FormatTextBuffer(buf, 0x1679, target[1] + 0x1663);
				d2_ShowModalMessageBox(buf, 0);
			}
		}
	}
	else {
		if (target[0] != 4) {
			return 0;
		}
		if (target[1] < 1 || target[1] > 6) {
			return 0;
		}
		if (f > 0.3f) {
			float g;
			n = amt_FindOfficeSlotsByKind(target[1], 6, arr);
			g = gm_GetEntitySkill((char*) e, 4);
			value = (((gm_RandomFloat01() + 1.0f) * g * 15.0f + 5.0) * 2.55f);
			for (i = 0; i < n - 1; i++) {
				k = i + 1;
				id1 = arr[i].mplayerid;
				if (id1 == e->entity_id.s32 || id1 == -1) {
					continue;
				}
				for (; k < n; k++) {
					id2 = arr[k].mplayerid;
					if (id2 == e->entity_id.s32 || id2 == -1) {
						continue;
					}
					cm_RequestCopyEntityData(id2, id1, -value, 1);
					cm_RequestCopyEntityData(id1, id2, -value, 1);
				}
			}
		}
		else {
			n = amt_FindOfficeSlotsByKind(target[1], 6, arr);
		}
		gm_ModifyHealth(e->entity_id.s32, -8);
		cm_RequestChangeBits(e->entity_id.s32, 0x1c8, 4, 0x10000000, 0);
		if (f > 0.3f) {
			io_FormatTextBuffer(buf, 0x1672, target[1] + 0x1663);
			io_FormatTextBuffer(buf2, 0x1670, target[1] + 0x1663);
			p = gm_EntityIdField;
			do {
				if ((7 == p[-2] || 6 == p[-2]) && *(int*) p != e->entity_id.s32) {
					for (k = 0; k < n; k++) {
						if (arr[k].mplayerid == *(int*) p) {
							he_PostEntityMessage(*(int*) p, -1, buf, 0, 0x5fb, str_empty);
							goto next_p1;
						}
					}
					he_PostEntityMessage(*(int*) p, -1, buf2, 0, 0x5fe, str_empty);
				}
			next_p1:
				p += 0x21c;
			} while ((int) p < (int) (gm_EntityIdField + 0x65400));
			if (e->entity_state.c == 6) {
				io_FormatTextBuffer(buf, 0x166e, target[1] + 0x1663);
				d2_ShowModalMessageBox(buf, 0);
				return sign;
			}
		}
		else {
			io_FormatTextBuffer(buf, 0x1673, target[1] + 0x1663);
			io_FormatTextBuffer(buf2, 0x1671, target[1] + 0x1663);
			p = gm_EntityIdField;
			do {
				if ((7 == p[-2] || 6 == p[-2]) && *(int*) p != e->entity_id.s32) {
					for (k = 0; k < n; k++) {
						if (arr[k].mplayerid == *(int*) p) {
							he_PostEntityMessage(*(int*) p, -1, buf, 0, 0x5fb, str_empty);
							goto next_p2;
						}
					}
					he_PostEntityMessage(*(int*) p, -1, buf2, 0, 0x5fe, str_empty);
				}
			next_p2:
				p += 0x21c;
			} while ((int) p < (int) (gm_EntityIdField + 0x65400));
			if (e->entity_state.c == 6) {
				io_FormatTextBuffer(buf, 0x166f, target[1] + 0x1663);
				d2_ShowModalMessageBox(buf, 0);
			}
		}
	}
	return sign;
}
