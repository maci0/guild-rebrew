extern char gm_EntitySlotTable[];
#if defined(REBREW_GOLD)
typedef struct PLAYER_RANK_ROW PLAYER_RANK_ROW;
struct PLAYER_RANK_ROW {
	unsigned short id;
	short pad;
	int count;
	float ratio;
	float vc;
	float v10;
	float v14;
	float v18;
	float comb;
	int points;
};

int amt_GetRoleTemplate(int, int*);
int gm_CalcPersonWealth(unsigned short);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int sprintf(char*, const char*, ...);

#define ADDR_7F4CA2 0x770b82
#define ADDR_85A0A2 0x7d5f82
#define ADDR_7F4D20 ((int) gm_EntitySlotTable + 0x80)
#define ADDR_7F4CAD ((int) gm_EntitySlotTable + 0xd)
#define ADDR_7F4E06 ((int) gm_EntitySlotTable + 0x166)
#define ADDR_7F4E09 ((int) gm_EntitySlotTable + 0x169)
/* ADDRESS: GOLD 0x00506180 */
/* ADDRESS: GOLDDE 0x00506180 */
void gm_RankPlayers(int* pn, void* rowsArg)
{
	PLAYER_RANK_ROW* rows = (PLAYER_RANK_ROW*) rowsArg;
	int max;
	char buf[0x100];
	int n;
	int i;
	int j;
	int sum;
	int cnt;
	int tmp[6];
	int v;
	float fsum;
	float fpts;
	float statValue;
	unsigned char* p;
	PLAYER_RANK_ROW* q;
	PLAYER_RANK_ROW* r;
	int off;

	max = 0;
	i = 0;
	n = 0;
	q = rows;
	p = (unsigned char*) ADDR_7F4CA2;
	do {
		if (n >= 8) {
			break;
		}
		if (*p == 6 || *p == 7 || *p == 5) {
			q->id = i;
			n++;
			q++;
		}
		p += 0x21c;
		i++;
	} while ((int) p < ADDR_85A0A2);
	*pn = n;
	if (n == 0) {
		return;
	}
	for (i = 0; i < *pn; i++) {
		r = rows + i;
		sum = 0;
		off = r->id * 0x21c;
		p = (unsigned char*) (off + ADDR_7F4D20);
		for (j = 0; j < 5; j++) {
			sum += *p++;
		}
		r->v18 = (float) sum * 0.0007936508f;
		r->vc = (float) *(unsigned char*) (off + ADDR_7F4CAD) * 0.11111111f;
		amt_GetRoleTemplate(*(unsigned char*) (off + ADDR_7F4E06), tmp);
		statValue = (tmp[2] & 0xff);
		amt_GetRoleTemplate(*(unsigned char*) (r->id * 0x21c + ADDR_7F4E09), tmp);
		r->v10 = ((float) (tmp[2] & 0xff) + statValue) * 0.07692308f;
		fsum = 0.0f;
		j = 0;
		cnt = 0;
		for (p = (unsigned char*) ADDR_7F4CA2; (int) p < ADDR_85A0A2; j++, p += 0x21c) {
			if (j == r->id) {
				continue;
			}
			if (*(unsigned short*) (p - 2) == 0xffff) {
				continue;
			}
			if (*p == 6 || *p == 7 || *p == 5 || *p == 4) {
				fsum += gm_CalcEntityFavor(r->id, j, 1);
				cnt++;
			}
		}
		r->v14 = fsum * 0.01f / (float) cnt;
		v = gm_CalcPersonWealth(r->id);
		if (v > 1) {
			v = gm_CalcPersonWealth(r->id);
		}
		else {
			v = 1;
		}
		r->count = v;
		if (v > max) {
			max = v;
		}
	}
	fpts = (float) max * 0.0001f;
	for (i = 0; i < *pn; i++) {
		r = rows + i;
		r->ratio = (float) r->count / (float) max;
		fsum = r->vc;
		fsum += r->v10;
		fsum += r->v14;
		fsum *= 0.15f;
		fsum += r->ratio * 0.3f;
		r->comb = fsum + r->v18 * 0.25f;
		r->points = (fpts * r->comb);
		sprintf(
			buf,
			"player %i: sum:%f points:%i verm\xf6gen:%i vermoegen_trend:%f ansehen:%f talente:%f amt:%f",
			i,
			(double) r->comb,
			r->points,
			r->count,
			(double) r->ratio,
			(double) r->v14,
			(double) r->v18,
			(double) r->v10
		);
	}
}
#else
typedef struct PLAYER_RANK_ROW PLAYER_RANK_ROW;
struct PLAYER_RANK_ROW {
	unsigned short id;
	short pad;
	int count;
	float ratio;
	float vc;
	float v10;
	float v14;
	float v18;
	float comb;
	int points;
};

int amt_GetRoleTemplate(int, int*);
int gm_CalcPersonWealth(unsigned short);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int sprintf(char*, const char*, ...);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4f4350: addresses read from its body (D18) */
#define ADDR_7F4CA2 0x79cd42
#define ADDR_85A0A2 0x802142
#define ADDR_7F4D20 ((int) gm_EntitySlotTable + 0x80)
#define ADDR_7F4CAD ((int) gm_EntitySlotTable + 0xd)
#define ADDR_7F4E06 ((int) gm_EntitySlotTable + 0x166)
#define ADDR_7F4E09 ((int) gm_EntitySlotTable + 0x169)
#else
#define ADDR_7F4CA2 0x7f4ca2
#define ADDR_85A0A2 0x85a0a2
#define ADDR_7F4D20 ((int) gm_EntitySlotTable + 0x80)
#define ADDR_7F4CAD ((int) gm_EntitySlotTable + 0xd)
#define ADDR_7F4E06 ((int) gm_EntitySlotTable + 0x166)
#define ADDR_7F4E09 ((int) gm_EntitySlotTable + 0x169)
#endif
/* ADDRESS: GOLDTL 0x005091d0 */
/* ADDRESS: GOLDDETL 0x004f4350 */
void gm_RankPlayers(int* pn, PLAYER_RANK_ROW* rows)
{
	int max;
	char buf[0x100];
	int n;
	int i;
	int j;
	int sum;
	int cnt;
	int tmp[6];
	int v;
	float fsum;
	float fpts;
	float statValue;
	unsigned char* p;
	PLAYER_RANK_ROW* q;
	PLAYER_RANK_ROW* r;
	int off;

	max = 0;
	i = 0;
	n = 0;
	q = rows;
	p = (unsigned char*) ADDR_7F4CA2;
	do {
		if (n >= 8) {
			break;
		}
		if (*p == 6 || *p == 7 || *p == 5) {
			q->id = i;
			n++;
			q++;
		}
		p += 0x21c;
		i++;
	} while ((int) p < ADDR_85A0A2);
	*pn = n;
	if (n == 0) {
		return;
	}
	for (i = 0; i < *pn; i++) {
		r = rows + i;
		sum = 0;
		off = r->id * 0x21c;
		p = (unsigned char*) (off + ADDR_7F4D20);
		for (j = 0; j < 5; j++) {
			sum += *p++;
		}
		r->v18 = (float) sum * 0.0007936508f;
		r->vc = (float) *(unsigned char*) (off + ADDR_7F4CAD) * 0.11111111f;
		amt_GetRoleTemplate(*(unsigned char*) (off + ADDR_7F4E06), tmp);
		statValue = (tmp[2] & 0xff);
		amt_GetRoleTemplate(*(unsigned char*) (r->id * 0x21c + ADDR_7F4E09), tmp);
		r->v10 = ((float) (tmp[2] & 0xff) + statValue) * 0.07692308f;
		fsum = 0.0f;
		j = 0;
		cnt = 0;
		for (p = (unsigned char*) ADDR_7F4CA2; (int) p < ADDR_85A0A2; j++, p += 0x21c) {
			if (j == r->id) {
				continue;
			}
			if (*(unsigned short*) (p - 2) == 0xffff) {
				continue;
			}
			if (*p == 6 || *p == 7 || *p == 5 || *p == 4) {
				fsum += gm_CalcEntityFavor(r->id, j, 1);
				cnt++;
			}
		}
		r->v14 = fsum * 0.01f / (float) cnt;
		v = gm_CalcPersonWealth(r->id);
		if (v > 1) {
			v = gm_CalcPersonWealth(r->id);
		}
		else {
			v = 1;
		}
		r->count = v;
		if (v > max) {
			max = v;
		}
	}
	fpts = (float) max * 0.0001f;
	for (i = 0; i < *pn; i++) {
		r = rows + i;
		r->ratio = (float) r->count / (float) max;
		fsum = r->vc;
		fsum += r->v10;
		fsum += r->v14;
		fsum *= 0.15f;
		fsum += r->ratio * 0.3f;
		r->comb = fsum + r->v18 * 0.25f;
		r->points = (fpts * r->comb);
		sprintf(
			buf,
			"player %i: sum:%f points:%i verm\xf6gen:%i vermoegen_trend:%f ansehen:%f talente:%f amt:%f",
			i,
			(double) r->comb,
			r->points,
			r->count,
			(double) r->ratio,
			(double) r->v14,
			(double) r->v18,
			(double) r->v10
		);
	}
}
#endif
