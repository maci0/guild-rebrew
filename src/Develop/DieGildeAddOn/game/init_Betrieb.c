#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char* g_entity_type_table; /* 0x868050 */
extern char* g_item_def_table;    /* 0x99ec10 */
extern unsigned char gm_ActiveTownIndex;

#pragma pack(push, 1)
typedef struct init_Betrieb_Item {
    char type;                  /* +0x00 */
    char pad1[0x25];            /* +0x01 */
    unsigned short weight[4];   /* +0x26 */
    unsigned short child[4];    /* +0x2e */
    unsigned short div;         /* +0x36 */
    int cache;                  /* +0x38 */
    char pad3c[5];              /* +0x3c */
} init_Betrieb_Item;            /* SIZE 0x41 */
#pragma pack(pop)

int __cdecl gm_GetBuildingTypeCategory(int arg1);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int a1, int a2, int a3, ...);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
float __cdecl eval_ObjektPreis2Credits(int id, int a1);
int __cdecl gm_GetStorageSlotCapacity(char* a1, int a2);
int __cdecl cm_SendSellObjekt(int a1, int a2, int a3, int a4, char a5, int a6);
void __cdecl ReportClientMessage(const char* msg);

/* ADDRESS: GOLDTL 0x00512b40 */
/* ADDRESS: GOLDDE 0x004fd6e0 */
void __cdecl init_Betrieb(unsigned char* building)
{
    char* geb;
    init_Betrieb_Item* item;
    OBJECT_INSTANCE* obj;
    OBJECT_INSTANCE* ent;
    int category;
    int total;
    int limit;
    int i;
    int qty;

    category = gm_GetBuildingTypeCategory(*building);
    geb = g_entity_type_table + *building * 0x24d;
    if (category != 1 && category != 4) {
        return;
    }
    ent = gm_QueryEntities(*(int*)(building + 0x5d), 1, 0, 0xff);
    if (ent == 0) {
        return;
    }
    obj = gm_QueryEntities(ent->children, 1, 5);
    while (obj != 0) {
        if (((init_Betrieb_Item*)g_item_def_table)[obj->type.u16].type
            != '%') {
            break;
        }
        obj = gm_NextEntityQueryMatch();
    }
    if (obj == 0) {
        return;
    }
    item = &((init_Betrieb_Item*)g_item_def_table)[obj->type.u16];
    total = 0;
    for (i = 0; i < 4; i++) {
        if (item->child[i] == 0) {
            break;
        }
        if (item->child[i] != 0xffff) {
            total += (int)(eval_ObjektPreis2Credits(item->child[i], 100) *
                           item->weight[i]);
        }
    }
    if (total != 0) {
        if (*geb == 0x15) {
            limit = (int)(24000.0f / total);
        } else {
            limit = 16000 / total;
        }
        if (limit <= 1) {
            limit = 1;
        }
        obj = gm_QueryEntities(*(int*)(building + 0x5d), 1, 4, 5);
        if (obj == 0) {
            return;
        }
        i = 0;
        do {
            if (item->child[i] == 0) {
                return;
            }
            if (item->child[i] != 0xffff) {
                qty = item->weight[i];
                if (qty * limit < gm_GetStorageSlotCapacity((char *) obj, item->child[i])) {
                    limit = qty * limit;
                } else {
                    limit = gm_GetStorageSlotCapacity((char *) obj, item->child[i]);
                }
                cm_SendSellObjekt(obj->entity_id.s32, -1, item->child[i], limit,
                             gm_ActiveTownIndex, 0);
            }
            i++;
        } while (i < 4);
    } else {
        ReportClientMessage("init_Betrieb(): costs are zero");
    }
}
