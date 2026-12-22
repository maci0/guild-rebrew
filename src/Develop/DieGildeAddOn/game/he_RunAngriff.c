#include "Develop/DieGildeAddOn/game/cutscene_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#if defined(REBREW_GOLD)
#define gm_StartFilteredEntitySearch gm_StartFilteredEntitySearch
#define gm_NextEntityQueryMatch gm_NextEntityQueryMatch
#define gm_RandomMod gm_RandomMod
#define he_MessageBoxQuickjump he_MessageBoxQuickjump
#define gm_SetupEntityQuery gm_SetupEntityQuery
#endif
#include "Develop/DieGildeAddOn/command/command.h"
extern int gm_AllEntitiesControllable;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
char* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
char* gm_LookupEntityRecordById(int id);
void ch_StartMovement(int a, int b, int c, int d, int e, char* label);
#include "Develop/DieGildeAddOn/game/he_action.h"
int gm_AddTime(char* sel, int a, int b, int c);
int gm_GetBuildingTechEffect(char* e, int a, int b);
char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
char* gm_NextEntityQueryMatch(void);
int gm_RandomMod(int code);
int io_FormatTextBuffer(char* buf, int fmt, ...);
int he_MessageBoxQuickjump(int a, int b, char* s, int c, int d, int e, int f, int g, int h);
int cm_EnqueueStagedPacket(void* p);
int* cm_GetCommandResult(int h);
CUTSCENE_RECORD* cut_FindCutsceneById(int h);
char* gm_SetupEntityQuery(char* p);
void he_FreeAction(char* e);
int cut_GetBuildingCombatType(char* e);
void* memset(void*, int, unsigned int);
extern pos14_7f4c00 gm_GameTime;
extern int gm_CurrentYear;
/* ADDRESS: GOLDTL 0x0056bfd0 */
/* ADDRESS: GOLDDETL 0x00551fd0 */
/* ADDRESS: GOLD 0x00563c60 */
/* ADDRESS: GOLDDE 0x005639c0 */
void he_RunAngriff(char* ent)
{
#if defined(REBREW_GOLD)
#define ANGRIFF_VA_6A6AAC 0x627a5c
#define ANGRIFF_VA_7F4CA0 0x770b80
#define ANGRIFF_VA_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define ANGRIFF_VA_7F4E0C 0x770cec
#define gm_GameTime ((*(pos14_7f4c00*) &gm_CurrentYear))
#elif defined(REBREW_GOLDDETL)
#define ANGRIFF_VA_6A6AAC 0x650d1c
#define ANGRIFF_VA_7F4CA0 0x79cd40
#define ANGRIFF_VA_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define ANGRIFF_VA_7F4E0C 0x79ceac
#else
#define ANGRIFF_VA_6A6AAC 0x6a6aac
#define ANGRIFF_VA_7F4CA0 0x7f4ca0
#define ANGRIFF_VA_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define ANGRIFF_VA_7F4E0C 0x7f4e0c
#endif
	float value;
	int count;
	int* ids;
	float prob;
	int slot;
	int rnd;
	int n;
	char* e2;
	char* target;
	int i;
	int j;
	unsigned char msg[0x114];
	char text[0x800];
	count = 0;
	value = 1.0f;
	i = count;
	switch (((HE_ACTION_RECORD*) ent)->action_state) {
	case 0:
		e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_ac.s32);
		target = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
		if (e2 != (char*) i && target != (char*) i) {
			ids = (int*) (ent + 0x8c);
			count = 8;
			do {
				j = *ids;
				if (j != -1) {
					slot = (int) gm_LookupEntityRecordById(j);
					cm_SendCancelCharacterActions(*ids);
					ch_StartMovement(*ids, *(int*) (e2 + 1), -1, 0, 0, (char*) ANGRIFF_VA_6A6AAC);
					((int (*)(int a, int b, int c, int d))
						 he_AssignActionSlot)((int) e2, 0, *(unsigned short*) slot, (int) ent);
				}
				ids++;
				count--;
			} while (count != 0);
			*(pos14_7f4c00*) (ent + 0x52) = gm_GameTime;

			gm_AddTime(ent + 0x52, 0, 10, 0);
			((HE_ACTION_RECORD*) ent)->action_state = 1;
			return;
		}
		he_FreeAction(ent);
		return;
	case 1:
		for (i = count; i < 8; i++) {
			j = *(int*) (ent + 0x8c + i * 4);
			if (j != -1) {
				target = gm_LookupEntityRecordById(j);
				if (*(int*) (target + 0x184) != 0 && *(int*) (*(int*) (target + 0x184) + 0x128) != 0) {
					*(pos14_7f4c00*) (ent + 0x52) = gm_GameTime;

					gm_AddTime(ent + 0x52, 0, 10, 0);
					return;
				}
			}
		}
		*(pos14_7f4c00*) (ent + 0x52) = gm_GameTime;

		gm_AddTime(ent + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) ent)->action_state = 2;
		return;
	case 2:
		e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_ac.s32);
		if (e2 == 0) {
			((HE_ACTION_RECORD*) ent)->action_state = -1;
			return;
		}
		j = (ANGRIFF_VA_7F4CA0 + *(unsigned short*) (e2 + 0x27) * 0x21c);
		i = (ANGRIFF_VA_7F4CA0 + (unsigned short) ((HE_ACTION_RECORD*) ent)->house * 0x21c);
		slot = gm_GetBuildingTechEffect(e2, 5, 1);
		prob = ((double) slot * 0.01 + 1.0);
		target = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
		target = gm_QueryEntities(*(int*) (target + 0x5d), 1, 0, 0xca);
		count = (int) target;
		if (target != 0) {
			for (;;) {
				if (*(int*) (target + 0x2a) == *(int*) (e2 + 1)) {
					value = (float) ((double) (unsigned char) ((char*) count)[0x37] + 100.0) * 0.01;
					break;
				}
				target = gm_NextEntityQueryMatch();
				count = (int) target;
				if (count == 0) {
					break;
				}
			}
		}
		if (gm_AllEntitiesControllable != 0) {
			value = 10.0f;
		}
		rnd = gm_RandomMod(0x4b) & 0xffff;
		if ((float) rnd + value * 100.0f > prob * 125.0f) {
			memset(msg, 0, 0x114);
			msg[8] = 3;
			msg[0x26] = 0xa2;
			*(int*) (msg + 0x14) = *(int*) (e2 + 1);
			msg[0x30] = 2;
			msg[0x7c] = 2;
			*(int*) (msg + 0x34) = *(int*) ((char*) i + 4);
			*(int*) (msg + 0xc) = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			*(int*) (msg + 0x38) = *(int*) ((char*) j + 4);
			for (i = 0; i < 0x10; i++) {
				*(int*) (msg + 0xc0 + i * 4) = -1;
				*(int*) (msg + 0x80 + i * 4) = -1;
			}
			n = 0;
			for (i = ANGRIFF_VA_7F4E0C; i < ANGRIFF_VA_7F4E0C + 0x60000; i += 0x21c) {
				if (n >= 6) {
					break;
				}
				if (*(char*) (i - 0x164) != 0 && *(int*) i == (int) e2) {
					*(int*) (msg + 0x80 + n * 4) = *(int*) (i - 0x168);
					n++;
				}
			}
			*(int*) (msg + 0x100) = -1;
			*(int*) (msg + 0x104) = -1;
			*(int*) (msg + 0x108) = -1;
			e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
			*(int*) (msg + 0x10c) = *(int*) (e2 + 1);
			slot = 0;
			for (i = 0; i < 8; i++) {
				if (slot >= 6) {
					break;
				}
				if (*(int*) (ent + 0x8c + i * 4) != -1) {
					*(int*) (msg + 0xc0 + slot * 4) = *(int*) (ent + 0x8c + i * 4);
					slot++;
				}
			}
			if (slot != 0 && n != 0) {
				*(pos14_7f4c00*) (msg + 0x18) = gm_GameTime;

				gm_AddTime((char*) msg + 0x18, 0, 0x1e, 0);
				((HE_ACTION_RECORD*) ent)->f_b4.s32 = cm_EnqueueStagedPacket(msg);
				*(pos14_7f4c00*) (ent + 0x52) = gm_GameTime;

				gm_AddTime(ent + 0x52, 0, 0, 1);
				((HE_ACTION_RECORD*) ent)->action_state = 3;
				goto tail;
			}
			e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
			target = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_ac.s32);
			j = gm_TransferAndSellAssets(
				target,
				e2,
				(char*) (ANGRIFF_VA_7F4CA0 + (unsigned short) ((HE_ACTION_RECORD*) ent)->house * 0x21c),
				(char*) (ANGRIFF_VA_7F4CA0 + *(unsigned short*) (target + 0x27) * 0x21c)
			);
			if (e2 != 0) {
				*(int*) (e2 + 0x4d) += j;
			}
			io_FormatTextBuffer(text, 0x1c54, target, j);
			he_MessageBoxQuickjump(
				*(int*) (gm_EntityIdField + *(unsigned short*) (target + 0x27) * 0x21c),
				-1,
				text,
				0,
				0x5f0,
				*(int*) (target + 1),
				-1,
				0,
				0
			);
			io_FormatTextBuffer(text, 0x1c55, (int) *(unsigned short*) (target + 0x27), target, j);
			he_MessageBoxQuickjump(
				*(int*) (gm_EntityIdField + (unsigned short) ((HE_ACTION_RECORD*) ent)->house * 0x21c),
				-1,
				text,
				0,
				0x5f0,
				*(int*) (target + 1),
				-1,
				0,
				0
			);
			*(pos14_7f4c00*) (ent + 0x52) = gm_GameTime;

			gm_AddTime(ent + 0x52, 0, 0, 1);
			((HE_ACTION_RECORD*) ent)->action_state = 5;
		tail:
			if (count != 0) {
				e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
				if (e2 != 0) {
					cm_SendRemoveLinkedObject(*(int*) (e2 + 1), -1, *(int*) ((char*) count + 2));
				}
			}
			return;
		}
		e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
		target = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_ac.s32);
		j = cut_GetBuildingCombatType(e2) + 0x1125;
		io_FormatTextBuffer(text, 0x114b, j, (int) *(unsigned short*) (target + 0x27), target, j);
		he_MessageBoxQuickjump(
			*(int*) (gm_EntityIdField + ((HE_ACTION_RECORD*) ent)->house * 0x21c),
			-1,
			text,
			0,
			0x5f0,
			*(int*) (target + 1),
			-1,
			0,
			0
		);
		if (*(unsigned char*) (ANGRIFF_VA_7F4CA2 + *(unsigned short*) (target + 0x27) * 0x21c) == 6 ||
			*(unsigned char*) (ANGRIFF_VA_7F4CA2 + *(unsigned short*) (target + 0x27) * 0x21c) == 7) {
			io_FormatTextBuffer(text, 0x1c56, target);
			he_MessageBoxQuickjump(
				*(int*) (gm_EntityIdField + *(unsigned short*) (target + 0x27) * 0x21c),
				-1,
				text,
				0,
				0x5f0,
				*(int*) (target + 1),
				-1,
				0,
				0
			);
		}
		((HE_ACTION_RECORD*) ent)->action_state = 5;
		return;
	case 3:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) ent)->f_b4.s32) == 0) {
			return;
		}
		target = (char*) cm_GetCommandResult(((HE_ACTION_RECORD*) ent)->f_b4.s32);
		((HE_ACTION_RECORD*) ent)->f_b8 = *(int*) target;
		*(pos14_7f4c00*) (ent + 0x52) = gm_GameTime;

		gm_AddTime(ent + 0x52, count, 1, count);
		((HE_ACTION_RECORD*) ent)->action_state = 4;
		return;
	case 4:
		if (cut_FindCutsceneById(((HE_ACTION_RECORD*) ent)->f_b8) != 0) {
			*(pos14_7f4c00*) (ent + 0x52) = gm_GameTime;

			gm_AddTime(ent + 0x52, count, 5, count);
			return;
		}
		*(pos14_7f4c00*) (ent + 0x52) = gm_GameTime;

		gm_AddTime(ent + 0x52, count, count, 1);
		((HE_ACTION_RECORD*) ent)->action_state = 5;
		return;
	case -2:
	case -1:
	case 5:
		e2 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) ent)->f_b0);
		if (e2 != 0) {
			count = (int) gm_SetupEntityQuery(e2);
		}
		ids = (int*) (ent + 0x8c);
		i = 8;
		do {
			j = *ids;
			if (j != -1) {
				target = gm_LookupEntityRecordById(j);
				if (target != 0) {
					cm_SendCancelCharacterActions(*(int*) (target + 4));
					if (e2 != 0) {
						ch_StartMovement(
							*(int*) (target + 4),
							*(int*) (e2 + 1),
							*(int*) ((char*) count + 2),
							0,
							0,
							(char*) ANGRIFF_VA_6A6AAC
						);
					}
					((int (*)(int a, int b, int c, int d)) he_AssignActionSlot)(0, 0, *(unsigned short*) target, 0);
				}
			}
			ids++;
			i--;
		} while (i != 0);
		he_FreeAction(ent);
		return;
	}
	(void) prob;
	(void) rnd;
	(void) i;
#undef ANGRIFF_VA_6A6AAC
#undef ANGRIFF_VA_7F4CA0
#undef ANGRIFF_VA_7F4CA2
#undef ANGRIFF_VA_7F4E0C
#if defined(REBREW_GOLD)
#undef gm_GameTime
#endif
}

#if defined(REBREW_GOLD)
#undef gm_StartFilteredEntitySearch
#undef gm_NextEntityQueryMatch
#undef gm_RandomMod
#undef he_MessageBoxQuickjump
#undef gm_SetupEntityQuery
#endif
