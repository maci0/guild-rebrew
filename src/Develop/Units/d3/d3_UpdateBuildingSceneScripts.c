#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
extern char* sv_SelectedBuilding;
#include "../../DieGildeAddOn/game/game_data.h"
#ifdef REBREW_GOLD
extern volatile int gm_GameTicks;
extern char* lpObjektePROT;
#endif
typedef struct JobProto { unsigned char kind; unsigned char rest[0x24c]; } JobProto;
extern char gm_EntityIdField[];
extern unsigned int g_6a2520;

extern int d3_ActiveScene;
extern float g_696540[];
extern float g_696550[];
extern int vfs_RootDir;

extern pos14_7f4c00 gm_GameTime;
extern s_7e2ac0 g_7e2ac0[48];

int __cdecl gm_GetSeason(int*);
int __cdecl he_FindActionMetaName(char*, int, char*);
int __cdecl cm_GetCommandStatus(unsigned int);
int __cdecl evt_FindScriptById(int);
void __cdecl evt_RequestScriptExit(void*);
EVT_SCRIPT_RECORD* __cdecl evt_LoadScript(char*);
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* __cdecl vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
int __cdecl evt_CallScriptFunction(char*, int, ...);
void __cdecl init_GetGebaeudeSceneName(int, char*);

/* ADDRESS: GOLDTL 0x00530c60 */
/* ADDRESS: GOLDDE 0x005195e0 */
void __cdecl d3_UpdateBuildingSceneScripts(unsigned char* building)
{
	int mode;
	int id;
	int stop;
	int hit;
	int j;
	int k;
	int i;
	int hour;
	int n;
	int r;
	int c;
	char* itemdef;
	BUILDING_PROTOTYPE* type_row;
	char* ent;
	char* info;
	char* info2;
	char* p;
	char* h;
	char* s;
	EVT_SCRIPT_RECORD* script;
	void* found;
	char job[0x60];
	char name[0x80];
	char path[0x80];
	char sp[0x80];
	int flags[8];

	itemdef = 0;
	if (sv_SelectedBuilding != 0 && *(unsigned short*) sv_SelectedBuilding != 0xfd) {
		itemdef = ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[*(unsigned short*) sv_SelectedBuilding]);
	}
	type_row = &((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*building];
	if ((unsigned int)gm_GameTicks > g_6a2520 + 500) {
		if (d3_ActiveScene != 0) {
			info = *(char**) (d3_ActiveScene + 0x3c8);
			if (info != 0 && *(int*) (info + 0x318) != 0) {
				((void (__cdecl*) (int, int, int, int)) *(int*) (info + 0x318)) (d3_ActiveScene, 6, (int) (info + 0x31c), 0);
			}
		}
		g_6a2520 = gm_GameTicks;
	}
	hour = gm_GetSeason((int*) &gm_GameTime);
	i = 0;
	do {
		ent = ch_ContextCharacters[i];
		if (ent != 0 && (info = *(char**) (ent + 0x184)) != 0
		    && *(int*) (info + 0x2c) == *(int*) (building + 1)
		    && *(unsigned char*) (ent + 8) > 0
		    && *(int*) (info + 0x88) == d3_ActiveScene) {
			mode = 0;
			job[0] = 0;
			r = he_FindActionMetaName(ent, (int) building, job);
			if (r != 0) {
				if (type_row->category == 0x0d) {
					if (sv_SelectedBuilding != 0) {
						if (*(unsigned short*) sv_SelectedBuilding == 0x37
						    && *(int*) (*(char**) (ent + 0x184) + 0x30) == *(int*) (sv_SelectedBuilding + 2)) {
							mode = 1;
						}
						else if (*(unsigned short*) sv_SelectedBuilding == 0xfd
						         && *(int*) (*(char**) (ent + 0x184) + 0x30) == *(int*) (sv_SelectedBuilding + 2)) {
							p = *(char**) (ent + 0x17c);
							mode = 1;
							if (p != 0 && *(int*) (p + 0xc8) != 0) {
								mode = 0;
							}
						}
					}
					else {
						p = *(char**) (ent + 0x17c);
						mode = 1;
						if (p != 0 && *(int*) (p + 0xc8) != 0) {
							mode = 0;
						}
					}
				}
				else {
					if (type_row->category == 8 && *(unsigned short*) sv_SelectedBuilding == 0xdd
					    && *(char*) (ent + 0x180) == 0x15) {
						mode = 1;
					}
					else {
						p = *(char**) (ent + 0x17c);
						mode = 1;
						if (p != 0 && *p == 4 && *(int*) (p + 0xc8) != 0) {
							mode = 0;
						}
					}
				}
			}
			else {
				if (type_row->category == 0x16 && sv_SelectedBuilding != 0 && *(unsigned short*) sv_SelectedBuilding == 0x120
				    && *(int*) (*(char**) (ent + 0x184) + 0x30) == *(int*) (sv_SelectedBuilding + 2)
				    && (*(unsigned int*) (ent + 0x1c8) & 0x1000) == 0) {
					strcpy(job, "besucher");
					mode = 1;
				}
				else if (type_row->category == 1 && *(char**) (ent + 0x170) == (char*) building
				         && (*(unsigned int*) (ent + 0x1c8) & 0x1000) == 0) {
					strcpy(job, "bewohner");
					mode = 1;
				}
				else if (*(char*) (ent + 0x180) == 0 && *(char**) (ent + 0x16c) == (char*) building
				         && *(int*) (*(char**) (ent + 0x184) + 0x28) == -1) {
					if (*(char*) (ent + 0x164)) {
						strcpy(job, "meister");
					}
					else if (*(char*) (ent + 0x165) == 0x1c
					         && (*(unsigned char*) (ent + 0x1b4) & 1)) {
						strcpy(job, "faulenzen");
					}
					else {
						strcpy(job, "pause");
					}
					mode = 1;
				}
			}
			if (*(char*) (ent + 0x165) == 0x1c && (*(unsigned char*) (ent + 0x1b4) & 1)
			    && *(int*) (*(char**) (ent + 0x184) + 0x28) == -1) {
				strcpy(job, "faulenzen");
				mode = 1;
			}
			if (mode && job[0] != 0) {
				info = *(char**) (ent + 0x184);
				if (*(int*) (info + 0x28) != -1 && evt_FindScriptById(*(int*) (info + 0x28)) != 0) {
					/* already running */
				}
				else if (*(int*) (info + 0x28) == -1) {
					k = 0;
					while (k < 8) {
						flags[k] = 1;
						k += 1;
					}
					for (j = 0; j < 32; j++) {
						info2 = ch_ContextCharacters[j];
						if (info2 != 0 && (info2 = *(char**) (info2 + 0x184)) != 0
						    && (id = *(int*) (info2 + 0x28)) != -1
						    && (h = evt_FindScriptById(id)) != 0
						    && (s = strstr(h, job)) != 0) {
							n = strlen(job);
							c = s[n] - '0';
							if (c < 0 || c > 9) {
								break;
							}
							flags[c] = 0;
						}
					}
					k = 0;
					while (k < 8) {
						if (flags[k]) {
							break;
						}
						k += 1;
					}
					if (*(char*) (ent + 0x180) == 0x16) {
						strcpy(name, "Training_Allgemein");
					} else {
						if (itemdef == 0) {
							init_GetGebaeudeSceneName((int) *building, name);
						} else {
							strcpy(name, itemdef + 1);
						}
					}
					sprintf(path, "%slocations\\%s\\%s%i_%s.esc", "x:\\engine\\gfx\\scripts\\",
					        name, job, k, name);
					if (!vfs_LookupPath(path, (VFS_DIR*) vfs_RootDir, (VFS_DIR**) &found)) {
						sprintf(path, "%slocations\\%s\\%s0_%s.esc", "x:\\engine\\gfx\\scripts\\",
						        name, job, name);
					}
					if (vfs_LookupPath(path, (VFS_DIR*) vfs_RootDir, (VFS_DIR**) &found)) {
						sprintf(sp, "sp_%i", *(int*) (ent + 4));
						script = evt_LoadScript(path);
						if (script != 0) {
							evt_CallScriptFunction((char *) script, 1, sp);
							script->f_c94 = (int) info;
							*(int*) (info + 0x28) = script->f_100;
						}
					}
				}
			}
			else {
				stop = 0;
				if (*(char**) (ent + 0x16c) == (char*) building
				    && (info = *(char**) (ent + 0x184)) != 0
				    && (id = *(int*) (info + 0x28)) != -1) {
					if (*(char*) (ent + 0x180) == 0
					    || (float) (gm_GameTime.b & 0xffff) > g_696550[hour]) {
						stop = 1;
					}
					p = *(char**) (ent + 0x17c);
					if ((p != 0 && *p == 4 && *(int*) (p + 0xc8) != 0) || stop) {
						hit = 0;
						h = evt_FindScriptById(id);
						if (h != 0) {
							for (j = 0; j < 48; j++) {
								if (hit) {
									break;
								}
								if (g_7e2ac0[j].key != 0 && *(char*) g_7e2ac0[j].pad != 0
								    && strstr(h, (char*) g_7e2ac0[j].pad) != 0) {
									hit = 1;
								}
							}
							if (hit) {
								evt_RequestScriptExit(h);
							}
						}
					}
				}
			}
		}
		i += 1;
	} while (i < 0x20);
}
