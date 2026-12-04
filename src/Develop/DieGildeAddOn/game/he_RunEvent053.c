#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern unsigned char g_entity_base[];
extern char gm_SlotTableKindView[];

extern unsigned char gm_ActiveTownIndex;
extern float flt_0_01;
extern char gm_CityDisplayNames[];






void __cdecl he_FreeAction(void*);
void __cdecl io_FormatTextBuffer(char*, int, ...);
int __cdecl gm_RandomMod(int);
int __cdecl ai_FindEntityInFavorRange(unsigned short*, int, int, int, float, float, int*);
void __cdecl gm_ResolveEntityById(void**, void**, void**, int);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);
int __cdecl gm_CalcPersonWealth(unsigned short);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);

/* ADDRESS: GOLDTL 0x005505b0 */
/* ADDRESS: GOLDDE 0x00536a10 */
void __cdecl he_RunEvent053(HE_ACTION_RECORD* a)
{
#if defined(REBREW_GOLDDE)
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



	if (a->f_70 == -2) {
		he_FreeAction((void*) a);
		return;
	}
	io_FormatTextBuffer(buf, 0x10c2, gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4, (gm_RandomMod(3) & 0xffff) + 0x10c4);
	id = 0;
	q = gm_SlotTableKindView;
	do {
		p = q - 2;
		if (*(short*) p != -1 && *(unsigned char*) (p + 8) >= 2
		    && (p[2] == 6 || p[2] == 7 || p[2] == 5)) {
			if (ai_FindEntityInFavorRange((unsigned short*) p, 4, 0x400080, 0, 0.0f, 100.0f, &found)) {
				gm_ResolveEntityById((void**) &id, 0, 0, found);
			}
			if (p[2] == 6 || p[2] == 7) {
				he_PostEntityMessage(*(int*) (p + 4), -1, buf, 0x20, 0x601, 0);
			}
			if (id != 0) {
				n = ((double) gm_CalcPersonWealth(*(unsigned short*) p) * flt_0_01);
				n *= (gm_RandomMod(4) & 0xffff) + 2;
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
#if defined(REBREW_GOLDDE)
#undef gm_ActiveTownIndex
#undef gm_CityDisplayNames
#undef flt_0_01
#endif
}
