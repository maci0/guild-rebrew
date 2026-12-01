#include "Develop/DieGildeAddOn/game/client_town.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

extern char* lpObjektePROT;
extern int __cdecl gm_CalcTownSlotTargetStock(int a, int b);
extern int __cdecl gm_CalcTownSlotProductionSupply(int a, int b);
extern float __cdecl eval_ObjektPreis2Credits(int a, int b);

#if defined(REBREW_GOLDDE)
#define TOWN_GOODS_DEST_BASE 0x802c60
#define TOWN_GOODS_TEMPLATE_BASE 0x640b88
#elif defined(REBREW_GOLD)
#define TOWN_GOODS_DEST_BASE 0x7d6aa0
#define TOWN_GOODS_TEMPLATE_BASE 0x6178d8
#else
#define TOWN_GOODS_DEST_BASE 0x85abc0
#define TOWN_GOODS_TEMPLATE_BASE 0x696608
#endif

/* ADDRESS: GOLD 0x004feb60 */
/* ADDRESS: GOLDTL 0x005016f0 */
/* ADDRESS: GOLDDE 0x004ecd30 */
void __cdecl gm_InitTownGoodsTable(int which)
{
	char* def;
	char* dst;
	unsigned char kind;
	int i;

	i = 0;
	dst = (char*) TOWN_GOODS_DEST_BASE + which * 0x2a90;
	do {
		def = ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[*(unsigned short*) (dst - 0x30)]); *(int*) (dst - 0x24) = *(int*) (TOWN_GOODS_TEMPLATE_BASE - 0x24 + i * 0x80);
		*(int*) dst = *(int*) (TOWN_GOODS_TEMPLATE_BASE + i * 0x80);
		kind = *def;
		if (kind != 0x17 && kind != 0x25) {
			*(float*) (dst - 0x10) = (float) gm_CalcTownSlotTargetStock(which, i);
		} else {
			*(int*) (dst + 4) = gm_CalcTownSlotProductionSupply(which, i);
		}
		*(float*) (dst + 8) = eval_ObjektPreis2Credits(*(unsigned short*) (dst - 0x30), 100);
		*(int*) (dst - 0xc) = *(int*) (dst - 0x10);
		i++;
		dst += 0x80;
	} while (i < 0x55);
}
