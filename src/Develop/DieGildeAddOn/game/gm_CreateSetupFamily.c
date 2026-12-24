/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x8c */
typedef struct {
	unsigned char spouse_look;
	unsigned char child_look;
	char enabled;
	unsigned char look;
	int face;
	unsigned char hair;
	unsigned char body;
	char name[0x20];
	char family[0x22];
	int dynasty;
	char skills[5];
	char motto[0x33];
	int emblem;
} Setup;

/* SIZE 0x208 */
typedef struct {
	unsigned short slot;
	char pad2[2];
	int id;
	char pad8[0x28];
	char name[0x10];
	char family[0x10];
	short look;
	char pad52[2];
	int home;
	char pad58[4];
	int spouse;
	int partner;
	int child;
	int parent;
	char pad6c[0x14];
	char skills[5];
	char pad85[0x107];
	int emblem;
	char pad190[0x64];
	char motto[0x14];
} Figure;

extern char d2_MenuPlayerSetup[];
/* clang-format off */
extern signed char gm_SelectedMissionIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format on */

#ifdef REBREW_GOLD
void gm_ClearMissionJobs(void);
#else
void gm_ClearMissionTable(void);
#endif
void cm_BeginCommandSync(void);
int cm_SendAllocClientSpieler(int, int, int, unsigned char, int, unsigned char, unsigned char, char*, char*);
void cm_EndCommandSync(void);
int cm_AreQueuedCommandsDone(void);
void cm_StepCommandQueue(void);
Figure* cm_GetCommandResult(int);
int cm_RequestAllocSpieler(int, int, int, short, int, unsigned char, int, int);
unsigned short gm_RandomMod(int);
void gm_SelectEntityHeadSet(int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestMoveCredits(int, int, char, int);
void* gm_AllocMissionJob(int entityId, int missionId);

/* ADDRESS: GOLDDETL 0x00529e70 */
/* ADDRESS: GOLDDE 0x0053b840 */
void gm_CreateSetupFamily(void)
{
	Figure* p;
	Figure* spouse;
	Figure* child;
	int h;
	int i;

#ifdef REBREW_GOLD
	gm_ClearMissionJobs();
#else
	gm_ClearMissionTable();
#endif
	if ((*(Setup*) d2_MenuPlayerSetup).enabled == 0) {
		return;
	}
	cm_BeginCommandSync();
	h = cm_SendAllocClientSpieler(
		-1,
		-1,
		0x10,
		(*(Setup*) d2_MenuPlayerSetup).look,
		(*(Setup*) d2_MenuPlayerSetup).face,
		(*(Setup*) d2_MenuPlayerSetup).hair,
		(*(Setup*) d2_MenuPlayerSetup).body,
		(*(Setup*) d2_MenuPlayerSetup).name,
		(*(Setup*) d2_MenuPlayerSetup).family
	);
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	p = cm_GetCommandResult(h);
	cm_BeginCommandSync();
	h = cm_RequestAllocSpieler(9, -1, -1, gm_RandomMod(4) + 0x20, -1, (*(Setup*) d2_MenuPlayerSetup).child_look, 0, 1);
	i = cm_RequestAllocSpieler(9, -1, -1, gm_RandomMod(4) + 0x20, -1, (*(Setup*) d2_MenuPlayerSetup).spouse_look, 0, 0);
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	child = cm_GetCommandResult(h);
	spouse = cm_GetCommandResult(i);
	strncpy(spouse->family, (*(Setup*) d2_MenuPlayerSetup).family, 0x10);
	child->look = p->look;
	child->home = p->home;
	child->parent = p->id;
	strcpy(child->name, txt_TextEntries[TXT_FEMALE_NAMES + gm_RandomMod(0x70)]);
	gm_SelectEntityHeadSet(child->slot);
	spouse->look = p->look;
	spouse->home = p->home;
	spouse->parent = p->id;
	strcpy(spouse->name, txt_TextEntries[679 + gm_RandomMod(0xbf)]);
	gm_SelectEntityHeadSet(spouse->slot);
	child->spouse = spouse->id;
	spouse->spouse = child->id;
	p->partner = spouse->id;
	p->child = child->id;
	child->parent = p->id;
	spouse->parent = p->id;
	strcpy(p->motto, (*(Setup*) d2_MenuPlayerSetup).motto);
	p->emblem = (*(Setup*) d2_MenuPlayerSetup).emblem;
	cm_RequestCopyEntityData(p->id, spouse->id, 0x7f, 0);
	cm_RequestCopyEntityData(spouse->id, p->id, 0x7f, 0);
	cm_RequestCopyEntityData(p->id, child->id, 0x7f, 0);
	cm_RequestCopyEntityData(child->id, p->id, 0x7f, 0);
	cm_RequestCopyEntityData(spouse->id, child->id, 0x7f, 0);
	cm_RequestCopyEntityData(child->id, spouse->id, 0x7f, 0);
	cm_RequestMoveCredits(spouse->id, -1, (*(char*) &gm_ActiveTownIndex), (gm_RandomMod(0x200) + 0x1f4) << 5);
	cm_RequestMoveCredits(child->id, -1, (*(char*) &gm_ActiveTownIndex), (gm_RandomMod(0x200) + 0x1f4) << 5);
	if (gm_SelectedMissionIndex > -1) {
		gm_AllocMissionJob(p->id, (*(Setup*) d2_MenuPlayerSetup).dynasty, 0);
	}
	for (i = 0; i < 5; i++) {
		p->skills[i] = (*(Setup*) d2_MenuPlayerSetup).skills[i];
	}
}
unsigned char _dpad_7e1f70[1136];
unsigned char _dpad_7e23e0[304];
