#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern unsigned char g_entity_base[];
extern char gm_SlotTableKindView[];

extern char gm_CityDisplayNames[];

void he_FreeAction(void*);
void io_FormatTextBuffer(char*, int, ...);
int gm_RandomMod(int);
typedef struct {
	int mask;
	int b;
} HE_FAVOR_FILTER;

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
void gm_ResolveEntityById(void**, void**, void**, int);
void he_PostEntityMessage(int, int, char*, int, int, int);
int gm_CalcPersonWealth(unsigned short);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);

/* ADDRESS: GOLDTL 0x005505b0 */
/* ADDRESS: GOLD 0x00548600 */
/* ADDRESS: GOLDDETL 0x00536a10 */
/* ADDRESS: GOLDDE 0x005483f0 */
void he_RunEvent053(int a)
{
#if defined(REBREW_GOLDDETL)
#define gm_CityDisplayNames ((char*) 0x810120)
#else
#endif
	char buf[0x800];
	char msg[0x200];

	char* p;
	char* q;
	int id;
	int found;
	int n;
	HE_FAVOR_FILTER f;

	if (((HE_ACTION_RECORD*) a)->action_state == -2) {
		he_FreeAction((void*) a);
		return;
	}
	io_FormatTextBuffer(
		buf,
		0x10c2,
		gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4,
		(gm_RandomMod(3) & 0xffff) + 0x10c4
	);
	f.mask = 0x400080;
	f.b = 0;
	id = 0;
	q = gm_SlotTableKindView;
	do {
		p = q - 2;
		if (*(unsigned short*) p != 0xffff && *(unsigned char*) (p + 8) >= 2 && (p[2] == 6 || p[2] == 7 || p[2] == 5)) {
			if (((int (*)(unsigned short*, int, HE_FAVOR_FILTER, int, float, int*))
					 ai_FindEntityInFavorRange)((unsigned short*) p, 4, f, 0, 100.0f, &found)) {
				gm_ResolveEntityById((void**) &id, 0, 0, found);
			}
			if (p[2] == 6 || p[2] == 7) {
				he_PostEntityMessage(*(int*) (p + 4), -1, buf, 0x20, 0x601, 0);
			}
			if (id != 0) {
				n = (int) ((double) gm_CalcPersonWealth(*(unsigned short*) p) * flt_0_01) *
					((gm_RandomMod(4) & 0xffff) + 2);
				cm_RequestTransferCurrencyNoKill(*(int*) (p + 4), -1, gm_ActiveTownIndex, n);
				if (p[2] == 6 || p[2] == 7) {
					io_FormatTextBuffer(msg, 0x10c3, id, n);
					he_PostEntityMessage(*(int*) (p + 4), -1, msg, 0, 0x5ff, 0);
				}
			}
		}
		q += 0x21c;
		id = 0;
	} while ((int) q < ((int) g_entity_base + 0x2));
	he_FreeAction((void*) a);
#if defined(REBREW_GOLDDETL)
#undef gm_ActiveTownIndex
#undef gm_CityDisplayNames
#undef flt_0_01
#endif
}
