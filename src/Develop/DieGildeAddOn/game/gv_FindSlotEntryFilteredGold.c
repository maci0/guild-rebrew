extern unsigned char* g_7e3f30;
extern int g_5ee084[];
extern int g_5ee094[];
extern int g_5ee0a4[];
extern int g_5ee0b4[];

typedef struct GvSlotCheckTag {
	int active;
	unsigned char* type;
} GvSlotCheck;

GvSlotCheck __cdecl gv_CheckSlotActive(void*, int);
int __cdecl cm_GetBuildingSlotCount(unsigned char*);
/* ADDRESS: GOLD 0x004ef7c0 */
void* __cdecl gv_FindSlotEntryFilteredGold(void* a0, unsigned char* a1, unsigned char* a2, int (__cdecl* pred)(void*, void*), int kind)
{
	GvSlotCheck check;
	char* group;
	char* end;

	check.type = (unsigned char*)g_7e3f30 + *(unsigned char*)a1;
	check.type = (unsigned char*)((int*)check.type + *(unsigned char*)a1 * 147);
	group = *(char**)((char*)a1 + 0x65);
	if (kind != 0xff) {
		check = gv_CheckSlotActive(group, kind);
		if (!check.active)
			return 0;
	}
	if (kind == 0) {
		end = *(char**)(group + 8) + g_5ee084[check.type[0x247]] * 20;
	} else if (kind == 1) {
		end = *(char**)(group + 0xc) + g_5ee094[check.type[0x247]] * 20;
	} else if (kind == 2) {
		end = *(char**)(group + 0x10) + g_5ee0a4[check.type[0x247]] * 20;
	} else if (kind == 3) {
		end = *(char**)(group + 0x14) + g_5ee0b4[check.type[0x247]] * 20;
	} else if (kind == 0xff) {
		end = *(char**)(group + 0x1c) + cm_GetBuildingSlotCount(a1) * 20;
	} else {
		return 0;
	}
	if (!a2) {
		if (kind == 0)
			a2 = *(unsigned char**)(group + 8);
		else if (kind == 1)
			a2 = *(unsigned char**)(group + 0xc);
		else if (kind == 2)
			a2 = *(unsigned char**)(group + 0x10);
		else if (kind == 3)
			a2 = *(unsigned char**)(group + 0x14);
		else
			a2 = *(unsigned char**)(group + 0x1c);
	} else {
		a2 = a2 + 0x14;
	}
	while ((char*)a2 < end) {
		if (!pred)
			return a2;
		if (pred(a0, a2))
			return a2;
		a2 = a2 + 0x14;
	}
	return 0;
}
