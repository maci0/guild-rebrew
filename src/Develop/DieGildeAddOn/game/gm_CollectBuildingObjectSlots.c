extern char* g_entity_type_table;
extern unsigned char g_slot_table[];

#pragma pack(push, 1)
typedef struct {
	unsigned char pad0[0x223];
	unsigned char subkind1;
	unsigned char subkind2;
	unsigned char pad225[0x22f - 0x225];
	unsigned char kind1;
	unsigned char kind2;
	unsigned char pad231[0x24d - 0x231];
} BUILDING_TYPE_INFO;

typedef struct {
	unsigned short id;
	unsigned char pad02[0x162];
	unsigned char subkind;
	unsigned char kind;
	unsigned char pad166[6];
	unsigned char* owner;
	unsigned char pad170[0x21c - 0x170];
} BUILDING_SLOT_ENTRY;
#pragma pack(pop)

typedef struct {
	int count;
	int workers[24];
	int other[12];
	int special;
} BUILDING_SLOTS;

/* ADDRESS: GOLDTL 0x00505d00 */
/* ADDRESS: GOLDDETL 0x004f1080 */
/* ADDRESS: GOLD 0x00502eb0 */
/* ADDRESS: GOLDDE 0x00502eb0 */
int gm_CollectBuildingObjectSlots(unsigned char* building, BUILDING_SLOTS* out)
{
	BUILDING_TYPE_INFO* type;
	int n1;
	int n2;
	int n3;
	int count;
	int i;

	type = &((BUILDING_TYPE_INFO*) g_entity_type_table)[building[0]];
	out->count = 0;
	for (i = 0; i < 0x18; i++) {
		out->workers[i] = 0xffff;
	}
	for (i = 0; i < 0xc; i++) {
		out->other[i] = 0xffff;
	}
	out->special = 0xffff;
	n1 = 0;
	n2 = 0;
	n3 = 0;
	count = 0;
	for (i = 0; i < 0x300; i++) {
		if (((BUILDING_SLOT_ENTRY*) g_slot_table)[i].owner == building) {
			if (type->kind1 == ((BUILDING_SLOT_ENTRY*) g_slot_table)[i].kind) {
				out->workers[n1++] = ((BUILDING_SLOT_ENTRY*) g_slot_table)[i].id;
			}
			else if (type->kind2 == ((BUILDING_SLOT_ENTRY*) g_slot_table)[i].kind) {
				out->workers[12 + n2++] = ((BUILDING_SLOT_ENTRY*) g_slot_table)[i].id;
			}
			else if (
				type->subkind1 != 0 && type->subkind2 != 0 &&
				(type->subkind1 == ((BUILDING_SLOT_ENTRY*) g_slot_table)[i].subkind ||
				 type->subkind2 == ((BUILDING_SLOT_ENTRY*) g_slot_table)[i].subkind)
			) {
				out->special = i;
			}
			else {
				out->other[n3++] = ((BUILDING_SLOT_ENTRY*) g_slot_table)[i].id;
			}
			count++;
		}
	}
	out->count = count;
	return count;
}
