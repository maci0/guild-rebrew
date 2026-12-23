#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <stdio.h>
#include <string.h>
extern char gm_MarketRows[4][10896];
extern char gm_TownTable[];
char* m_alloc(int, const char*);
void gm_InitItemBuildingMap(void);
void gm_KillAllSpieler(void);
void srv_SeedRandomWithTime(void);
typedef struct ENTITY_TYPE {
	char head[0x21];
	char count;
	char pad;
	char slots[0x80];
	char rest[0x1aa];
} ENTITY_TYPE;
extern char *g_entity_type_table, *g_item_def_table;
extern unsigned char* g_entity_ptr;
extern unsigned short* g_query_base;
extern unsigned int gm_ProducerInitDataTable[2720];
/* ADDRESS: GOLD 0x004fe570 */
/* ADDRESS: GOLDDE 0x004fe570 */
int gm_InitializeGameTables(char* prefix)
{
	int result;
	char path[0x200];
	char* d;
	char* src;
	char* p;
	char* items;
	char* instances;
	OBJECT_PROTOTYPE* obj;
	FILE* file;
	int i;
	int j;
	int n;
	unsigned short id;
	unsigned int index;
	for (src = (char*) ((char*) gm_TownTable + 0xb8), d = (char*) ((char*) gm_MarketRows + 0x4);
		 (int) src < ((int) &gm_TownTable + 0xf7c);
		 src += 0x2f4, d += 0x2a90) {
		char *base = d + 8, *copy_dst = d + 0xc;
		*(int*) (base - 0xc) = *(int*) (src - 0x50);
		*(int*) (base - 8) = 1000;
		*(int*) (base - 4) = *(int*) src;
		*(int*) base = 1000;
		memcpy(copy_dst, gm_ProducerInitDataTable, 0x2a80);
	}
	g_entity_type_table = m_alloc(0xca78, "f3_gm:lpGebaeudePROT");
	if (!g_entity_type_table) {
		result = -1;
		goto done;
	}
	instances = m_alloc(0xa900, "f3_gm:lpGebaeudeINST");
	g_entity_ptr = (unsigned char*) instances;
	memset(instances, 0, 0xa900);
	if (!g_entity_ptr) {
		result = -2;
		goto done;
	}
	sprintf(path, "%s%s", prefix, "A_Geb.dat");
	file = fopen(path, "rb");
	if (!file) {
		result = -3;
		goto done;
	}
	fread(g_entity_type_table, 0x24d, 0x58, file);
	fclose(file);
	g_item_def_table = m_alloc(0xb9dc, "f3_gm:lpObjektePROT");
	if (!g_item_def_table) {
		result = -4;
		goto done;
	}
	instances = m_alloc(0x14f218, "f3_gm:lpObjekteINST");
	g_query_base = (unsigned short*) instances;
	if (!instances) {
		result = -5;
		goto done;
	}
	memset(instances, 0, 0x14f218);
	sprintf(path, "%s%s", prefix, "A_Obj.dat");
	file = fopen(path, "rb");
	if (!file) {
		result = -6;
		goto done;
	}
	fread(g_item_def_table, 0x41, 0x2dc, file);
	fclose(file);
	gm_InitItemBuildingMap();
	gm_KillAllSpieler();
	i = 0;
	do {
		n = 0;
		p = ((ENTITY_TYPE*) g_entity_type_table)[i].slots;
		j = 0x40;
		do {
			id = *(unsigned short*) p;
			if (id != 0xffff) {
				index = id & 0x7fff;
				obj = &((OBJECT_PROTOTYPE*) g_item_def_table)[index];
				if ((obj->kind == 2 || obj->kind == 6) && index != 0xfd && (id & 0x8000)) {
					n++;
				}
			}
			p += 2;
		} while (--j != 0);
		items = g_entity_type_table;
		((ENTITY_TYPE*) items)[i].count = ((ENTITY_TYPE*) items)[i].count + (char) n;
		i++;
	} while (i < 0x58);
	srv_SeedRandomWithTime();
	result = 0;
done:
	return result;
}
