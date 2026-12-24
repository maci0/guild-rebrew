typedef struct HE_ACTION {
	unsigned char kind;
	char unk_01[3];
	int serial;
	unsigned short house;
	char unk_0a[2];
	int owner;
	int unk_10;
	int unk_14[12];
	char position[0x0e];
	char unk_52[0x0e];
	char unk_60[0x0e];
	char unk_6e[2];
	int unk_70;
	void* slot;
	unsigned char flags;
	char unk_79[3];
	void* data;
	int data_size;
	int unk_84;
	int unk_88;
	int unk_8c[8];
	char unk_ac[0xa0];
} HE_ACTION;
typedef struct {
	int id;
	char state;
	char pad5[3];
	int has_amount;
	int owner;
	int amount;
	char pos[0x0e];
	char name[0x80];
} Deal;
extern int g_6f261c;
extern int g_6f2620;
extern int g_7585e4;
extern int ls_FileVersion;
extern HE_ACTION g_6fab40[];
extern HE_ACTION* g_74db40[];
extern Deal g_74e1e0[];
extern int g_758ca4[];
void he_FreeAllActions(void);
int ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx);
void* m_alloc(unsigned int size, const char* tag);
/* ADDRESS: GOLDTL 0x00524b50 */
/* ADDRESS: GOLDDETL 0x0050de20 */
/* ADDRESS: GOLD 0x0051fbc0 */
/* ADDRESS: GOLDDE 0x0051fb90 */
int ls_LoadActionsAndEvents(void* S)
{
	HE_ACTION* action;
	Deal* deal;
	int* p;
	int cnt;
	int c2;
	int i;
	int j;

	he_FreeAllActions();
	if (!ls_ReadVfsDataChecked(&cnt, 4, 1, S)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&c2, 4, 1, S)) {
		return 0;
	}
	g_6f261c = 0;
	g_6f2620 = 0;
	for (g_7585e4 = 0; g_7585e4 < cnt; g_7585e4++) {
		action = &g_6fab40[g_7585e4];
		if (!ls_ReadVfsDataChecked(&action->kind, 1, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->serial, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->house, 2, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->owner, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->unk_10, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(action->unk_14, 0x30, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(action->position, 0x0e, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(action->unk_52, 0x0e, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(action->unk_60, 0x0e, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->unk_70, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->flags, 1, 1, S)) {
			return 0;
		}
		if (ls_FileVersion >= 0x1002f) {
			for (j = 0; j < 8; j++) {
				if (!ls_ReadVfsDataChecked(&action->unk_8c[j], 4, 1, S)) {
					return 0;
				}
			}
		}
		action->data = 0;
		action->data_size = 0;
		if (!ls_ReadVfsDataChecked(&action->data_size, 4, 1, S)) {
			return 0;
		}
		if (action->data_size != 0) {
			action->data = m_alloc(0x400, "messagebox");
			if (!ls_ReadVfsDataChecked(action->data, action->data_size, 1, S)) {
				return 0;
			}
		}
		if (action->kind == 12) {
			if (!ls_ReadVfsDataChecked(action->unk_ac, c2, 1, S)) {
				return 0;
			}
			*(void**) (action->unk_ac + 0x10) = m_alloc(0x58, "f3_alwin_t:d");
		}
		else if (action->kind == 13) {
			if (!ls_ReadVfsDataChecked(action->unk_ac, c2, 1, S)) {
				return 0;
			}
			*(int*) (action->unk_ac + 0x10) = -1;
			if (action->unk_70 == 6) {
				action->unk_ac[0x24] = 0;
			}
		}
		else {
			if (!ls_ReadVfsDataChecked(action->unk_ac, c2, 1, S)) {
				return 0;
			}
		}
		if (action->flags & 8) {
			g_74db40[g_6f2620++] = action;
		}
	}
	g_6f261c = g_7585e4;
	if (!ls_ReadVfsDataChecked(&cnt, 4, 1, S)) {
		return 0;
	}
	for (i = 0; i < cnt; i++) {
		g_74e1e0[i].id = 0;
		if (!ls_ReadVfsDataChecked(&g_74e1e0[i].id, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&g_74e1e0[i].state, 1, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&g_74e1e0[i].has_amount, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&g_74e1e0[i].owner, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&g_74e1e0[i].amount, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(g_74e1e0[i].pos, 0x0e, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(g_74e1e0[i].name, 0x80, 1, S)) {
			return 0;
		}
	}
	if (!ls_ReadVfsDataChecked(&cnt, 4, 1, S)) {
		return 0;
	}
	for (j = 0; j < cnt; j++) {
		if (!ls_ReadVfsDataChecked(&g_758ca4[j * 0x14 - 1], 1, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&g_758ca4[j * 0x14], 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&g_758ca4[j * 0x14 + 1], 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&g_758ca4[j * 0x14 + 2], 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&g_758ca4[j * 0x14 + 3], 0x40, 1, S)) {
			return 0;
		}
	}
	return 1;
}
