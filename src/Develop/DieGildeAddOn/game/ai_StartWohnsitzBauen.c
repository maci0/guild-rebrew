/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct Cmd {
	char kind;
	int f1;
	int f2;
	int f3;
	int f4;
	int f5;
} Cmd;

extern unsigned char* g_entity_ptr;
extern int gm_ResidenceBuildingMaskLo;
extern int gm_ResidenceBuildingMaskHi;

/* SIZE 0x24d: building prototype row of lpGebaeudePROT (0x868050) */
typedef struct {
	unsigned char type;
	char rest[0x24c];
} BLD_PROT_TYPE_VIEW;

int he_StartHandlungSearch(int, int, int, int, int);
int gm_GetSeasonTreasury(short*, unsigned char);
int gm_CalcBuildingCost(short*, int);
int ai_PrepareBuildSite(int, short*, int, Cmd*, Cmd*, int);
int ai_StartKreditNehmen(int code, short* target, char* ent, char* out1, char* out2);

/* ADDRESS: GOLDTL 0x00497ec0 */
/* ADDRESS: GOLDDETL 0x00486940 */
int ai_StartWohnsitzBauen(int a0, short* entity, int a2, Cmd* request, Cmd* a4)
{
	char _pad_7[4];
	int n;
	int chain[4] = {7, 6, 5, 4};
	Cmd cmd;
	Cmd out;
	int p;
	unsigned char* q;
	unsigned char* rec;
	unsigned char id;
	unsigned char t;
	int j;
	unsigned int lo;
	unsigned int hi;

	if (*((char*) entity + 2) == 3) {
		return 0;
	}
	if (a2 == 0) {
		if (*(char*) request != 0) {
			return 0;
		}
	}
	else {
		if (a2 == 1) {
			if (*(char*) request != 5 && *(char*) request != 4) {
				return 0;
			}
		}
	}
	if (he_StartHandlungSearch(2, 0, 0xd, 2, *(unsigned short*) entity) != 0) {
		return 0;
	}
	p = (int) g_entity_ptr;
	n = 0;
	do {
		if (*(unsigned char*) p != 0) {
			id = *(unsigned char*) p;
			rec = (unsigned char*) &((BLD_PROT_TYPE_VIEW*) lpGebaeudePROT)[id];
			lo = 0;
			hi = 0;
			if (rec[0] > 0x1f) {
				hi = 1U << (rec[0] - 0x20);
			}
			else {
				lo = 1U << rec[0];
			}
			if (*(unsigned short*) (p + 0x27) == *(unsigned short*) entity &&
				((gm_ResidenceBuildingMaskLo & lo) || (gm_ResidenceBuildingMaskHi & hi))) {
				int need;
				int rem;
				int v;

				/* scan address and money value share one stack slot in the
				 * native body; every hit path returns before the scan resumes */
				p = gm_GetSeasonTreasury(entity, gm_ActiveTownIndex);
				p = ((float) p * 0.66f);
				out.kind = 0;
				out.f1 = 0;
				out.f2 = 0;
				if (*(char*) request == 0) {
					q = *(unsigned char**) ((char*) entity + 0x170);
					if (q != 0) {
						id = *q;
						rec = (unsigned char*) &((BLD_PROT_TYPE_VIEW*) lpGebaeudePROT)[id];
						if (rec[0] == 2 && !(q[0x5a] & 0x41)) {
							t = rec[0x247];
							if (t < 2 || t == 3) {
								int bid;

								cmd.kind = 5;
								bid = *q;
								j = 0;
								if (bid != 7) {
									while (chain[j] != bid) {
										j += 1;
										j += 1;
									}
								}
								cmd.f1 = chain[j - 1];
								cmd.f2 = 1;
								out.kind = 4;
								out.f1 = *(int*) (q + 1);
								out.f2 = 1;
								if (!ai_PrepareBuildSite(a0, entity, a2, &cmd, &out, 0)) {
									return 0;
								}
								v = gm_CalcBuildingCost(entity, cmd.f1);
								if (p < v) {
									if ((float) (v - p) / (float) v < 0.25f) {
										request->kind = 0x12;
										request->f2 = v - p;
										return ((int (*)(int, short*, int, Cmd*, Cmd*))
													ai_StartKreditNehmen)(0x11, entity, a2, request, a4);
									}
									return 0;
								}
								*request = cmd;
								*a4 = out;
								return 0x11;
							}
							if (t == 5) {
								return 0;
							}
						}
					}
					cmd.kind = 5;
					cmd.f1 = 6;
					cmd.f2 = 1;
					if (ai_PrepareBuildSite(a0, entity, a2, &cmd, &out, 1)) {
						need = gm_CalcBuildingCost(entity, cmd.f1);
						if (p < need) {
							if ((float) (need - p) / (float) need < 0.25f) {
								request->kind = 0x12;
								request->f2 = need - p;
								return ((int (*)(int, short*, int, Cmd*, Cmd*))
											ai_StartKreditNehmen)(0x11, entity, a2, request, a4);
							}
						}
						else {
							*request = cmd;
							*a4 = out;
							return 0x11;
						}
					}
					cmd.kind = 5;
					cmd.f1 = 4;
					cmd.f2 = 1;
					if (!ai_PrepareBuildSite(a0, entity, (int) a2, &cmd, &out, 1)) {
						return 0;
					}
					need = gm_CalcBuildingCost(entity, cmd.f1);
					if (p < need) {
						if ((float) (need - p) / (float) need < 0.25f) {
							request->kind = 0x12;
							request->f2 = need - p;
							return ((int (*)(int, short*, int, Cmd*, Cmd*))
										ai_StartKreditNehmen)(0x11, entity, a2, request, a4);
						}
						return 0;
					}
					goto success_last;
				}
				if (*(char*) request != 5) {
					return 0;
				}
				cmd = *request;
				q = *(unsigned char**) ((char*) entity + 0x170);
				if (q != 0) {
					unsigned char u;

					u = *q;
					if (((BLD_PROT_TYPE_VIEW*) lpGebaeudePROT)[u].type != 2) {
						return 0;
					}
					v = *(int*) ((char*) request + 4);
					if (v - u != 1) {
						return 0;
					}
					if (u == 5 || u == 7) {
						return 0;
					}
					cmd.f2 = 1;
					cmd.f1 = v;
					out.kind = 4;
					out.f1 = *(int*) (q + 1);
					out.f2 = 1;
					v = ((float) gm_GetTypeProductValue(v) * 0.3f);
					if (!ai_PrepareBuildSite(a0, entity, a2, &cmd, &out, 0)) {
						return 0;
					}
					if (p < v) {
						if ((float) (v - p) / (float) v < 0.25f) {
							request->kind = 0x12;
							request->f2 = v - p;
							return ((int (*)(int, short*, int, Cmd*, Cmd*))
										ai_StartKreditNehmen)(0x11, entity, a2, request, a4);
						}
						return 0;
					}
					*request = cmd;
					*a4 = out;
					return 0x11;
				}
				else {
					if (((BLD_PROT_TYPE_VIEW*) lpGebaeudePROT)[request->f1].type != 2) {
						return 0;
					}
					if (!ai_PrepareBuildSite(a0, entity, a2, &cmd, &out, 1)) {
						return 0;
					}
					if (*((char*) entity + 2) != 5) {
						return 0;
					}
					rem = gm_CalcBuildingCost(entity, cmd.f1);
					if (p < rem) {
						if ((float) (rem - p) / (float) rem < 0.25f) {
							request->kind = 0x12;
							request->f2 = rem - p;
							return ((int (*)(int, short*, int, Cmd*, Cmd*))
										ai_StartKreditNehmen)(0x11, entity, a2, request, a4);
						}
						return 0;
					}
					goto success_last;
				}
			}
		}
		n += 1;
		p += 0xa9;
	} while (n < 0x100);
	return 0;
success_last:
	*request = cmd;
	*a4 = out;
	return 0x11;
}
