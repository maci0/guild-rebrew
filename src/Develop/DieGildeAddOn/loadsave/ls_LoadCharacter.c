#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#define SCENE_PICK_MASK pick_mask
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#define SCENE_PICK_MASK pick_mask.s32
#endif

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

#include <string.h>
extern int vfs_RootDir;
extern char s_675504[];
extern char s_6a24a8[];
extern char s_6a2498[];
extern char s_6a2490[];
extern char s_68b0d8[];
extern char s_6a2430[];
extern char s_6a23e0[];
extern char s_699760[];
extern char s_699770[];
extern char s_699784[];

extern char* ls_ReadCharacterRecord(void*);
extern char* gm_LookupEntityRecordById(int);
extern unsigned short* gm_QueryEntities(int, int, ...);
extern int gm_SelectEntityHeadSet(int);
extern int vfs_ResolvePath(char*, void*, void*, char*);
extern int ch_CreateMesh(void*, char*, void*);
extern void ch_StartLoopingAnimation(void*, void*);
extern void d3_SetObjectRotation(void*, void*);
extern void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);
extern char* d3_CreateSceneModelObject(int, void*, void*, char*);
extern char SelectTextureSet(void*, void*, unsigned char, char);
extern int ch_AttachTransport(void*, void*);
extern void ch_SetVisible(void*, int);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
extern unsigned char g_entity_base[];
extern int d3_SelectSceneContext(int, int);
extern unsigned short* gm_StartFilteredEntitySearch(int, ...);
extern int init_EnsureObjektSceneContext(char*);
extern int init_AllocateGebaeudeSceneSlot(char*);

typedef char slot_size_must_be_404[(sizeof(CH_QUEUE_SLOT) == 0x194) ? 1 : -1];

/* Steht in derselben Datei wie ls_LoadCharacter: VC6 sieht so, dass der Aufruf
 * keinen Speicher veraendert, und haelt das Artbyte ueber beide Aufrufe. */
/* ADDRESS: GOLD 0x0051ad90 */
/* ADDRESS: GOLDTL 0x0051fd30 */
/* ADDRESS: GOLDDETL 0x00509000 */
/* ADDRESS: GOLDDE 0x0051ad60 */
CH_QUEUE_SLOT* ch_GetQueueEntryByIndex(int index)
{
	if (index == -1) {
		return 0;
	}
	return &((CH_QUEUE_SLOT*) ch_ActionQueuePool)[index];
}

/* Laedt die gespeicherten Figurendatensaetze, wandelt gespeicherte
 * Aktions-/Lagerkennungen zurueck in Zeiger und baut die Meshes neu auf. */
struct path_421350;
extern struct path_421350 ch_WalkPathState;
#define LS_CHARACTERS_END ((int) &ch_WalkPathState)
#define LS_ACTION_DESCRIPTORS ((int) ch_ActionDefinitions)
#if defined(REBREW_GOLD)
#define LS_SCENE_ENTITY_OFFSET 0x200
#else
#define LS_SCENE_ENTITY_OFFSET 0x204
#endif
/* ADDRESS: GOLD 0x0051e930 */
/* ADDRESS: GOLDTL 0x005238c0 */
/* ADDRESS: GOLDDETL 0x0050cb90 */
/* ADDRESS: GOLDDE 0x0051e900 */
int ls_LoadCharacter(void* stream)
{
	char name[128];
	char path[260];
	char text[260];
	char* e;
	char* rec;
	char* p;
	unsigned short* found;
	OBJECT_INSTANCE* alloc;
	unsigned int** list;
	unsigned int* u;
	int count;
	int total;
	int i;
	int n;
	int v;
	int tex;
	unsigned char t;

	found = 0;
	alloc = 0;
	count = 0;
	total = d3_CurrentContextIndex;
	if (!ls_ReadVfsDataChecked(&count, 4, 1, stream)) {
		return 0;
	}
	i = 0;
	if (count > 0) {
		do {
			e = ls_ReadCharacterRecord(stream);
			*(char**) (e + 0x12c) = gm_LookupEntityRecordById((int) *(char**) (e + 0x12c));
			i++;
		} while (i < count);
	}
	if (!ls_ReadVfsDataChecked(&count, 4, 1, stream)) {
		return 0;
	}
	i = 0;
	if (count > 0) {
		do {
			e = ls_ReadCharacterRecord(stream);
			*(unsigned short**) (e + 0x12c) = gm_QueryEntities(0, 2, 7, 1, *(unsigned int*) (e + 0x12c));
			i++;
		} while (i < count);
	}
	list = (unsigned int**) ch_CharacterSlots;
	do {
		rec = (char*) *list;
		if (rec != 0) {
			alloc = 0;
			found = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (rec + 0x2c));
			if (found != 0) {
				alloc = (OBJECT_INSTANCE*)
					gm_QueryEntities(*(unsigned int*) ((char*) found + 0x5d), 2, 6, 1, *(unsigned int*) (rec + 0x30));
				if (alloc != 0 && alloc->type.s16 != 0xfd) {
					v = init_EnsureObjektSceneContext((char*) alloc);
				}
				else {
					v = init_AllocateGebaeudeSceneSlot((char*) found);
				}
			}
			else {
				v = 0;
			}
			d3_SelectSceneContext(v, 1);
			sprintf(name, s_675504, rec + 0x170, rec + 0x130);
			if (strstr(name, s_6a24a8) != 0) {
				sprintf(name, s_6a2498, rec + 0x130);
			}
			sprintf(path, s_6a2490, name);
			_strupr(path);
			if (vfs_ResolvePath(path, (void*) vfs_RootDir, (void*) vfs_RootDir, text) == 0) {
				p = *(char**) (rec + 0x12c);
				*(p + 0x1f4) = 0;
				strcpy(rec + 0x170, (char*) (gm_SelectEntityHeadSet(*(unsigned short*) p) + 4));
				p = strrchr(rec + 0x170, '_');
				if (p != 0) {
					strcpy(rec + 0x130, p + 1);
					*p = 0;
				}
				sprintf(name, s_675504, rec + 0x170, rec + 0x130);
			}
			ch_CreateMesh(rec, name, rec + 0x38);
			if (found != 0) {
				*(unsigned int*) (rec + 0x2c) = *(unsigned int*) ((char*) found + 1);
			}
			if (alloc != 0) {
				*(unsigned int*) (rec + 0x30) = alloc->entity_id.u32;
			}
			if (*(int*) (rec + 0x34) != 0) {
				if (rec[0x1a8] != 0) {
					ch_SetBodyAttachment(rec, 2, rec + 0x1a8);
				}
				if (rec[0x1e8] != 0) {
					p = strrchr(rec + 0x1e8, '_');
					if (p != 0) {
						*p = 0;
					}
					ch_StartLoopingAnimation(rec, rec + 0x1e8);
				}
				u = *(unsigned int**) (rec + 0x12c);
				if (u != 0 && (unsigned int) u >= (int) gm_EntitySlotTable && (unsigned int) u < (int) g_entity_base) {
					d3_SetObjectRotation(*(char**) (rec + 0x34), rec + 0x48);
					sprintf(*(char**) (rec + 0x34), s_68b0d8, u[1]);
					*(unsigned int*) (*(char**) (rec + 0x34) + LS_SCENE_ENTITY_OFFSET) = (unsigned int) u;
					*(unsigned int*) (*(char**) (rec + 0x34) + 0x48) = (unsigned int) *(unsigned short*) u | 0x3000000;
					*(unsigned int*) ((char*) u + 0x184) = (unsigned int) rec;
					if (*(char**) ((char*) u + 0x17c) != 0) {
						*((char*) u + 0x180) = **(char**) ((char*) u + 0x17c);
					}
					ch_UpdateHeldObjectAttachment((char*) u);
				}
				else if (*(unsigned int**) (rec + 0x12c) != 0) {
					d3_BindEntitySceneObject(*(char**) (rec + 0x34), (unsigned char*) u, 1);
					sprintf(*(char**) (rec + 0x34), s_68b0d8, *(unsigned int*) ((char*) u + 2));
					*(unsigned int*) ((char*) u + 0x3b) = (unsigned int) rec;
					if (*(unsigned short*) u == 0x134) {
						found = (unsigned short*) d3_CreateSceneModelObject(0, rec + 0x38, rec + 0x48, s_699784);
					}
					else if (*(unsigned short*) u == 0x135) {
						found = (unsigned short*) d3_CreateSceneModelObject(0, rec + 0x38, rec + 0x48, s_699770);
					}
					else if (*(unsigned short*) u == 0x136) {
						found = (unsigned short*) d3_CreateSceneModelObject(0, rec + 0x38, rec + 0x48, s_699760);
					}
					else {
						found = 0;
					}
					if (found != 0) {
						e = (char*) gm_ResolveEntityOwnerBuilding((short*) u);
						if (e != 0 && *(int*) (e + 0x54) != 0 &&
							(*(unsigned char*) (e + 2) == 5 || *(unsigned char*) (e + 2) == 6 ||
							 *(unsigned char*) (e + 2) == 7)) {
							*(unsigned char*) &tex = *(unsigned char*) (e + 0x54) + 0x67;
						}
						else {
							*(unsigned char*) &tex = 0;
						}
						SelectTextureSet(found, *(void**) ((char*) found + 0x1cc), tex, 1);
						ch_AttachTransport(rec, found);
						((SCENE_OBJECT_VIEW*) found)->SCENE_PICK_MASK = 1;
						d3_BindEntitySceneObject((char*) found, (unsigned char*) u, 1);
					}
				}
				if ((*(unsigned char*) (rec + 0x8c) & 0x20) != 0) {
					ch_SetVisible(rec, 0);
				}
			}
		}
		list++;
	} while ((int) list < LS_CHARACTERS_END);
	d3_SelectSceneContext(total, 1);
	{
		*(unsigned int*) ch_ActionQueuePool = 0;
		n = 0;
		if (ls_SaveVersion < 0x10044) {
			count = 0x300;
		}
		else if (ls_SaveVersion < 0x10058) {
			count = 0x500;
		}
		else {
			count = 0x7d0;
		}
		i = 0;
		do {
			u = (unsigned int*) (ch_ActionQueuePool + i);
			memset(u, 0, 0x194);
			if (!ls_ReadVfsDataChecked(&t, 1, 1, stream)) {
				return 0;
			}
			*((char*) u + 9) = t;
			if (!ls_ReadVfsDataChecked((char*) u + 0xc, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x14, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x30, 0x20, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x50, 0x20, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0xf0, 0xa0, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x190, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x24, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x28, 4, 1, stream)) {
				return 0;
			}
			n++;
			i += 0x194;
		} while (n < count);
	}
	i = 0;
	do {
		u = (unsigned int*) (ch_ActionQueuePool + i * 0x194);
		if (*((unsigned char*) u + 9) != 0) {
			v = ((unsigned int*) ch_CharacterSlots)[u[5]];
			u[5] = v;
			if (v != 0) {
				v = (int) ch_GetQueueEntryByIndex(u[9]);
				u[9] = v;
				u[10] = (int) ch_GetQueueEntryByIndex(u[10]);
				*u = ((unsigned int*) ch_ActionDefinitions)[*((unsigned char*) u + 9) * 19];
				u[3] = 0;
				if (v == 0) {
					if (u[5] != 0) {
						if (*(int*) ((char*) u[5] + 0x128) != 0) {
							ch_ClearActionQueue((void*) u[5]);
						}
						*(unsigned int*) ((char*) u[5] + 0x128) = (unsigned int) u;
					}
					else {
						sprintf(text, s_6a2430, *((unsigned char*) u + 9));
						*((char*) u + 9) = 0;
					}
				}
				if (*((unsigned char*) u + 9) == 0x33) {
					e = (char*) gm_StartFilteredEntitySearch(1, 1, u[0xd]);
					if (e != 0) {
						alloc = (OBJECT_INSTANCE*) gm_QueryEntities(*(unsigned int*) (e + 0x5d), 2, 6, 1, u[0xe]);
						if (alloc != 0 && alloc->type.s16 != 0xfd) {
							v = init_EnsureObjektSceneContext((char*) alloc);
						}
						else {
							v = init_AllocateGebaeudeSceneSlot(e);
						}
					}
					else {
						v = 0;
					}
					u[0xc] = v;
					u[0x5c] = v;
				}
				else if (*((unsigned char*) u + 9) == 0x2d) {
					u[0x55] = 0xffffffff;
					u[0x3d] = 0;
				}
			}
			else {
				memset(u, 0, 0x194);
				i++;
				continue;
			}
		}
		if (u[9] == 0xffffffff || u[10] == 0xffffffff) {
			sprintf(path, s_6a23e0, *((unsigned char*) u + 9));
			u[9] = 0;
			u[10] = 0;
			n = 0;
			do {
				if (*(unsigned int*) (ch_ActionQueuePool + n * 0x194 + 0x28) == (unsigned int) u) {
					*(unsigned int*) (ch_ActionQueuePool + n * 0x194 + 0x28) = 0;
				}
				if (*(unsigned int*) (ch_ActionQueuePool + n * 0x194 + 0x24) == (unsigned int) u) {
					*(unsigned int*) (ch_ActionQueuePool + n * 0x194 + 0x24) = 0;
				}
				n++;
			} while (n < 2000);
			memset(u, 0, 0x194);
		}
		i++;
	} while (i < 2000);
	return 1;
}
