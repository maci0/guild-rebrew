extern int d2_SelectedEntityUiFlags;
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
extern char* lpObjektePROT;
extern char* cm_PacketDeltaBase;

typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;

extern Pair g_778d48[4];
extern Pair g_779128[2];
extern Slot_778da0 g_778da0[16];
extern Slot_778da0 g_7796e0[16];

char* __cdecl gm_QueryEntities(int, int, int, ...);
char* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl gm_GetBuildingTypeCategory(int);
int __cdecl gm_GetStorageSlotCapacity(char*, int);
int __cdecl gm_GetMsgField(char*, void*);
int __cdecl cm_BeginPacketFieldDelta(int, int);
int __cdecl cm_AppendCommandSyncField(int, int, int, int*);
void __cdecl cm_SendSetAttribute(void);
int __cdecl d2_GetControlValue(int);
int __cdecl CountDisplayCounters(void);

/* ADDRESS: GOLDTL 0x00595e20 */
/* ADDRESS: GOLDDE 0x0057b8e0 */
int __cdecl d2_SyncWareProduktionSlotGrid(char* building, char* a1)
{
	unsigned int tbl1[9][4] = {
		{ 2, 0 },
		{ 2, 0 },
		{ 2, 0 },
		{ 3, 0 },
		{ 4, 0 },
		{ 3, 2 },
		{ 4, 2 },
		{ 4, 3 },
		{ 4, 4 }
	};
	unsigned int tbl2[9][2] = {
		{ 0, 2 },
		{ 0, 2 },
		{ 0, 2 },
		{ 0, 3 },
		{ 0, 4 },
		{ 2, 3 },
		{ 2, 4 },
		{ 3, 4 },
		{ 4, 4 }
	};
	int cat;
	register int found;
	int i;
	char* ent;

	cat = gm_GetBuildingTypeCategory(*(unsigned char*) building);

	for (i = 0; i < 4; i++) {
		g_778d48[i].x4 = tbl1[*(unsigned char*) (a1 + 0x1c)][i];
	}
	for (i = 0; i < 2; i++) {
		g_779128[i].x4 = tbl2[*(unsigned char*) (a1 + 0x1d)][i];
	}

	ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 5);
	while (ent != 0) {
		if ((cat == 2 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) ent].kind == 0x17)
		    || (cat != 2
		        && (((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) ent].kind == 0x17
		            || ((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) ent].kind == 0x25))) {
			for (i = 0; i < 16; i++) {
				if (g_778da0[i].x0 == *(unsigned short*) ent)
					break;
			}
			if (i >= 16) {
				for (i = 0; i < 16; i++) {
					if (g_778da0[i].x0 == 0)
						break;
				}
				if (i < 16) {
					g_778da0[i].x0 = *(unsigned short*) ent;
					g_778da0[i].x2c =
					    (unsigned int) (gm_GetStorageSlotCapacity(a1, *(unsigned short*) ent) * *(int*) (ent + 0x1c)) >> 2;
					g_778da0[i].x30 = gm_GetMsgField(a1, ent);
					g_778da0[i].x34 = gm_GetStorageSlotCapacity(a1, *(unsigned short*) ent);
				}
			} else {
				g_778da0[i].x2c =
				    (unsigned int) (gm_GetStorageSlotCapacity(a1, *(unsigned short*) ent) * *(int*) (ent + 0x1c)) >> 2;
				g_778da0[i].x30 = gm_GetMsgField(a1, ent);
				g_778da0[i].x34 = gm_GetStorageSlotCapacity(a1, *(unsigned short*) ent);
			}
		} else {
			for (i = 0; i < 8; i++) {
				if (g_7796e0[i].x0 == *(unsigned short*) ent)
					break;
			}
			if (i >= 8) {
				for (i = 0; i < 8; i++) {
					if (g_7796e0[i].x0 == 0)
						break;
				}
				if (i < 8) {
					g_7796e0[i].x0 = *(unsigned short*) ent;
					g_7796e0[i].x2c =
					    (unsigned int) (gm_GetStorageSlotCapacity(a1, *(unsigned short*) ent) * *(int*) (ent + 0x1c)) >> 2;
					g_7796e0[i].x30 = gm_GetMsgField(a1, ent);
					g_7796e0[i].x34 = gm_GetStorageSlotCapacity(a1, *(unsigned short*) ent);
				}
			} else {
				g_7796e0[i].x2c =
				    (unsigned int) (gm_GetStorageSlotCapacity(a1, *(unsigned short*) ent) * *(int*) (ent + 0x1c)) >> 2;
				g_7796e0[i].x30 = gm_GetMsgField(a1, ent);
				g_7796e0[i].x34 = gm_GetStorageSlotCapacity(a1, *(unsigned short*) ent);
			}
		}
		ent = gm_NextEntityQueryMatch();
	}

	for (i = 0; i < 16; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, g_778da0[i].x0))
			g_778da0[i].x0 = 0;
	}
	for (i = 0; i < 8; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, g_7796e0[i].x0))
			g_7796e0[i].x0 = 0;
	}

	found = 0;
	for (i = 0; !found && i < 16; i++) {
		if (g_778da0[i].x10 != -1
		    && *(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[g_778da0[i].x10].kind)) == 0x41
		    && d2_GetControlValue(g_778da0[i].x10))
			found = 1;
	}
	for (i = 0; !found && i < 8; i++) {
		if (g_7796e0[i].x10 != -1
		    && *(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[g_7796e0[i].x10].kind)) == 0x41
		    && d2_GetControlValue(g_7796e0[i].x10))
			found = 1;
	}

	if ((d2_SelectedEntityUiFlags & 0x200) != 0 && g_14ce8d8 != 0 && !CountDisplayCounters()) {
		for (i = 0; i < 16; i++) {
			if (g_778da0[i].x20 == -1 || g_778da0[i].x20 != d2_CurrentElementId)
				continue;
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, g_778da0[i].x0);
			if (ent == 0)
				break;
			if (*(unsigned int*) (ent + 0x1c) >= 4)
				cat = 0;
			else
				cat = *(unsigned int*) (ent + 0x1c) + 1;
			cm_BeginPacketFieldDelta((int) ent, *(int*) (ent + 2));
			cm_AppendCommandSyncField(4, 1, (ent - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			*(int*) (ent + 0x1c) = cat;
		}
		for (i = 0; i < 8; i++) {
			if (g_7796e0[i].x20 == -1 || g_7796e0[i].x20 != d2_CurrentElementId)
				continue;
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, g_7796e0[i].x0);
			if (ent == 0)
				break;
			if (*(unsigned int*) (ent + 0x1c) >= 4)
				cat = 0;
			else
				cat = *(unsigned int*) (ent + 0x1c) + 1;
			cm_BeginPacketFieldDelta((int) ent, *(int*) (ent + 2));
			cm_AppendCommandSyncField(4, 1, (ent - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			*(int*) (ent + 0x1c) = cat;
		}
	}
	return found;
}
