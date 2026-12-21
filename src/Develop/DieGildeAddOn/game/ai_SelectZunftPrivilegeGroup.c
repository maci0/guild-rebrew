/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	char pad2[2];
	int h;
	char pad8[0x166 - 8];
	unsigned char x166;
	unsigned char x167;
	unsigned char x168;
	char pad169[0x21c - 0x169];
} ZUNFT_GROUP_ENTITY;

typedef struct {
	int x0;
	int id;
	unsigned char x8;
	char pad9[0xf];
} ZUNFT_GROUP_SLOT;
/* SIZE 0x18 */

int amt_GetRoleTemplate(int idx, ZUNFT_GROUP_SLOT* out);
int amt_CollectOfficeSlotsByGroup(int k, int max, ZUNFT_GROUP_SLOT* out);
ZUNFT_GROUP_ENTITY* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLDTL 0x004a0020 */
/* ADDRESS: GOLDDETL 0x0048ea50 */
/* ADDRESS: GOLDDE 0x004a05e0 */
int ai_SelectZunftPrivilegeGroup(ZUNFT_GROUP_ENTITY* entity)
{
	float favor_sum;
	int favor_sample_count;
	int i;
	int j;
	int office_slot_count;
	int office_group_order[6];
	ZUNFT_GROUP_SLOT q;
	ZUNFT_GROUP_SLOT list[6];
	ZUNFT_GROUP_ENTITY* d;
	ZUNFT_GROUP_ENTITY* d2;
	int k;
	int a;
	int b;
	int t;

	for (i = 0; i < 6; i++) {
		office_group_order[i] = i + 1;
	}
	if (entity->x168 != 0) {
		j = entity->x168;
	}
	else if (entity->x166 != 0) {
		j = entity->x166;
	}
	else if (entity->x167 != 0) {
		j = entity->x167;
	}
	if (j != 0) {
		if (amt_GetRoleTemplate(j, &q) == 0) {
			return 0;
		}
		j = (q.x8 - 1) / 3;
		if (j == 1) {
			for (i = 0; i < 6; i++) {
				office_group_order[i] = (i + 4) % 6 + 1;
			}
		}
		else if (j == 2) {
			for (i = 0; i < 6; i++) {
				office_group_order[i] = 6 - i;
			}
		}
	}
	for (i = 6; i != 0; i--) {
		a = gm_RandomMod(3);
		b = gm_RandomMod(3);
		t = office_group_order[a];
		office_group_order[a] = office_group_order[b];
		office_group_order[b] = t;
		a = gm_RandomMod(3) + 3;
		b = gm_RandomMod(3) + 3;
		t = office_group_order[a];
		office_group_order[a] = office_group_order[b];
		office_group_order[b] = t;
	}
	for (i = 0; i < 5; i++) {
		favor_sample_count = 0;
		favor_sum = 0;
		office_slot_count = amt_CollectOfficeSlotsByGroup(office_group_order[i], 6, list);
		if (office_slot_count >= 3) {
			for (j = 0; j < office_slot_count - 1; j++) {
				if (list[j].id != entity->h && list[j].id != -1) {
					d = gm_LookupEntityRecordById(list[j].id);
					for (k = j + 1; k < office_slot_count; k++) {
						if (d == 0) {
							break;
						}
						if (list[k].id != entity->h && list[k].id != -1) {
							d2 = gm_LookupEntityRecordById(list[k].id);
							if (d2 != 0) {
								favor_sum += gm_CalcEntityFavor(d->id, d2->id, 1);
								favor_sum += gm_CalcEntityFavor(d2->id, d->id, 1);
								favor_sample_count += 2;
							}
						}
					}
				}
			}
			if (favor_sample_count != 0 && favor_sum / favor_sample_count > 33.0f) {
				return office_group_order[i];
			}
		}
	}
	return 0;
}
