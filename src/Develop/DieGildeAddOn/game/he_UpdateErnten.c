#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/plant_record.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;
extern char gm_EntityIdField[];
extern unsigned char* lpGebaeudePROT;
extern char* lpObjektePROT;
extern void* vfs_RootDir;
extern int d3_CurrentContextIndex;
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
PLANT_RECORD* __cdecl plt_FindRecordById(char*, int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl cm_GetCommandStatus(unsigned int);
int __cdecl init_AllocateGebaeudeSceneSlot(unsigned char*);
void __cdecl he_FreeAction(void*);
void __cdecl he_AssignActionSlot(char*, int, int, int);
char* __cdecl evt_FindScriptById(int);
void __cdecl evt_RequestScriptExit(char*);
EVT_SCRIPT_RECORD* __cdecl evt_LoadScript(char*);
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* __cdecl vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
int __cdecl evt_CallScriptFunction(char*, int, ...);
void __cdecl cm_SendChainRecordLookup(int, char, char, short, char, int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, ...);
int __cdecl cm_SendSellObjekt(int, int, unsigned int, int, char, int);
void __cdecl cm_SendCopyEntityData(int);
void __cdecl gm_AddTime(void*, int, int, int);
char* __cdecl plt_FindPlantInfo(int);

/* ADDRESS: GOLDTL 0x00565ab0 */
/* ADDRESS: GOLDDE 0x0054bc00 */
void __cdecl he_UpdateErnten(char* ev)
{
	char* v8;
	char* plantInfo;
	BUILDING_RECORD* v4;
	ENTITY_SLOT* v15;
	char* v24;
	char spname[0x40];
	char pkt[0xf8];
	char path[0x80];
	char erm[0x80];
	PLANT_RECORD* v5;

	v4 = gm_StartFilteredEntitySearch(1, 1, *(int*) (ev + 0xac));
	if (v4 != 0) {
		v24 = v4->f_71.p;
		v5 = plt_FindRecordById(v24, *(int*) (ev + 0xb8));
		v15 = gm_LookupEntityRecordById(*(int*) (ev + 0xb0));
		if (v5 != 0) {
			if (v15 != 0) {
				if (v5->f_10 == -1 || v5->f_10 == *(int*) (ev + 4)) {
					v8 = v15->f_184.p;
					plantInfo = plt_FindPlantInfo(v5->f_a.u16);
					switch (*(int*) (ev + 0x70)) {
					case 0:
						if (!cm_GetCommandStatus(*(int*) (ev + 0xc0))) {
							return;
						}
						if (d3_CurrentContextIndex == init_AllocateGebaeudeSceneSlot((unsigned char*) v4)) {
							void* found;
							char* ent = (char *)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[(unsigned char)v4->type.c];

							sprintf(erm, "Ernten_start_%s", plantInfo + 2);
							sprintf(path, "%slocations/%s/%s_%s.esc", "x:\\engine\\gfx\\scripts\\",
							        ent + 1, erm, ent + 1);
							if (vfs_LookupPath(path, (VFS_DIR*) vfs_RootDir, (VFS_DIR**) &found)) {
								EVT_SCRIPT_RECORD* script = evt_LoadScript(path);

								if (script != 0) {
									sprintf(spname, "sp_%i", *(int*) (ev + 0xb0));
									evt_CallScriptFunction((char *) script, 3, spname, v5->f_14,
									             (int) v5->f_d.c / (int) *(unsigned char*) (plantInfo + 0x43));
									script->f_c94 = (int) v8;
									*(int*) (v8 + 0x28) = script->f_100;
									*(int*) (ev + 0xb4) = script->f_100;
								}
							}
						}
						else {
							*(int*) (ev + 0xc0) = -1;
						}
						*(pos14_7f4c00*) (ev + 0x52) = gm_GameTime;
						gm_AddTime(ev + 0x52, 0, 0, 1);
						*(int*) (ev + 0x70) = *(int*) (ev + 0x70) + 1;
						return;
					case 1:
						*(int*) (ev + 0xc0) = -1;
						{
							unsigned short type = v5->f_a.u16;
							char* def = ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[type]);

							*(pos14_7f4c00*) (ev + 0x52) = gm_GameTime;
							gm_AddTime(ev + 0x52, 0,
							             (int) ((double) (v5->f_d.c * ((OBJECT_PROTOTYPE *)def)->value_022) * 0.25), 0);
						}
						*(int*) (ev + 0x70) = *(int*) (ev + 0x70) + 1;
						return;
					case 2:
						if (*(int*) (ev + 0xb4) != -1) {
							evt_RequestScriptExit(evt_FindScriptById(*(int*) (ev + 0xb4)));
						}
						if (d3_CurrentContextIndex == init_AllocateGebaeudeSceneSlot((unsigned char*) v4)) {
							void* found;
							char* ent = (char *)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[(unsigned char)v4->type.c];

							sprintf(erm, "Ernten_end_%s", plantInfo + 2);
							sprintf(path, "%slocations/%s/%s_%s.esc", "x:\\engine\\gfx\\scripts\\",
							        ent + 1, erm, ent + 1);
							if (vfs_LookupPath(path, (VFS_DIR*) vfs_RootDir, (VFS_DIR**) &found)) {
								EVT_SCRIPT_RECORD* script = evt_LoadScript(path);

								if (script != 0) {
									sprintf(spname, "sp_%i", *(int*) (ev + 0xb0));
									evt_CallScriptFunction((char *) script, 3, spname, v5->f_14,
									             (int) v5->f_d.c / (int) *(unsigned char*) (plantInfo + 0x43));
									script->f_c94 = (int) v8;
									*(int*) (v8 + 0x28) = script->f_100;
									*(int*) (ev + 0xb4) = script->f_100;
								}
							}
						}
						*(pos14_7f4c00*) (ev + 0x52) = gm_GameTime;
						gm_AddTime(ev + 0x52, 0, 10, 0);
						*(int*) (ev + 0x70) = *(int*) (ev + 0x70) + 1;
						return;
					case 3:
						{
							OBJECT_INSTANCE* rec;
							char* p;
							char* rec2;
							int k;
							int c;

							cm_SendChainRecordLookup(*(int*) (ev + 0xac), v5->f_8.c, v5->f_9.c, 0, 0, -1);
							rec = gm_QueryEntities(v4->f_5d.s32, 2, 0, 0x2a, 6);
							if (rec != 0) {
								cm_SendSellObjekt(rec->entity_id.s32, -1, v5->f_a.u16,
								             1 << (v5->f_d.u8 - 1), gm_ActiveTownIndex, 0);
							}
							k = 0;
							p = v24 + 0xd;
							for (;;) {
								if (*(char*) p != -1 && *(int*) (p - 0xd) != *(int*) (ev + 0xb8)
								    && *(char*) p >= v5->f_d.c
								    && v5->f_a.s16 == *(short*) (p - 3)) {
									if (v5->f_8.u8 < (unsigned char) p[-5] + 2 + *(unsigned char*) (plantInfo + 0x42)
									    && (int) v5->f_8.u8 > (int) ((unsigned char) p[-5] - *(unsigned char*) (plantInfo + 0x42) - 2)
									    && v5->f_9.u8 < (unsigned char) p[-4] + 2 + *(unsigned char*) (plantInfo + 0x42)
									    && (int) v5->f_9.u8 > (int) ((unsigned char) p[-4] - *(unsigned char*) (plantInfo + 0x42) - 2)) {
										rec2 = v24 + k * 0x18;
										if (rec2 != 0) {
											int id;
											int first = *(int*) rec2;

											memset(pkt, 0, 0xf8);
											pkt[4] = 0x28;
											*(int*) (pkt + 8) = *(int*) (gm_EntityIdField + *(unsigned short*) (ev + 8) * (int)sizeof(ENTITY_RECORD));
											id = v4->entity_id.s32;
											*(int*) (pkt + 0x0c) = id;
											*(int*) (pkt + 0x10) = 1;
											*(int*) (pkt + 0x14) = 0;
											*(int*) (pkt + 0x28) = gm_GameTime.a;
											*(int*) (pkt + 0x2c) = gm_GameTime.b;
											*(int*) (pkt + 0x30) = gm_GameTime.c;
											*(short*) (pkt + 0x34) = gm_GameTime.d;
											pkt[0x36] = 1;
											*(int*) (pkt + 0x58) = id;
											*(int*) (pkt + 0x5c) = *(int*) (ev + 0xb0);
											*(int*) (pkt + 0x64) = first;
											cm_SendCopyEntityData((int) pkt);
										}
										break;
									}
								}
								p += 0x18;
								k += 1;
								if (k >= 0x40) {
									break;
								}
							}
							he_AssignActionSlot((char *) v4, 0, v15->entity_index.u16, 0);
							he_FreeAction(ev);
							return;
						}
					case -1:
					case -2:
						cm_SendChainRecordLookup(*(int*) (ev + 0xac), v5->f_8.c, v5->f_9.c,
						             v5->f_a.u16, 0, *(int*) (ev + 4));
						he_FreeAction(ev);
						return;
					default:
						return;
					}
				}
			}
		}
		if (v15 != 0) {
			he_AssignActionSlot((char *) v4, 0, v15->entity_index.u16, 0);
		}
	}
	he_FreeAction(ev);
}
