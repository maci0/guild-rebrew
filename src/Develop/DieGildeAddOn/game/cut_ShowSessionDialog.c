#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"

extern int* d2_CurrentWindow;
#ifdef REBREW_GOLD
#define WINDOW_WIDTH (*(short*) ((char*) d2_CurrentWindow + 8))
#else
#define WINDOW_WIDTH (d2_CurrentWindow[3])
#endif
extern int cut_EventLoopFlags;

int d2_RunCouncilVoteDialog(ENTITY_SLOT* voter, ENTITY_SLOT* first, char* second, int* out);
int amt_FindOfficeSlotByKey(unsigned char key, void* out);
int amt_GetRoleTemplate(int role, void* out);
int amt_CollectOfficeCandidates(int key, int max, void* out);
char* gm_LookupEntityRecordById(int id);
int ai_SelectOfficeCandidate(int officeKey, unsigned short* referenceId, int* entityIds, int* out);
int d2_LoadForm(int x, int y, char* name);
void d2_CenterForm(int form, int flags);
void d2_SetForm(int form, int flag);
int io_AppendText(char* fmt, ...);
int d2_GetWindowListItem(int form, int a, int b);
int d2_AddWindowValueGauge(int x, int y, int len, int val, int max, int res, int flags, int id);
int main_RunFrameLoop(void* callback, int flags);
void d2_DestroyForm(int form);
/* ADDRESS: GOLDTL 0x004dc3a0 */
/* ADDRESS: GOLDDETL 0x004c8e70 */
/* ADDRESS: GOLD 0x004dab50 */
/* ADDRESS: GOLDDE 0x004dab50 */
int cut_ShowSessionDialog(int officeKey, unsigned short* referenceId, int* entityIds, int* out)
{
	char officeSlot[0x18];
	char roleTemplate[24];
	void* candidates[4];
	int candidateHandles[4];
	int selectionOut;
	int candidateCount;
	int gauge;
	int i;
	int foundCount;
	int form;
	int result;

	*out = 0;
	if (amt_FindOfficeSlotByKey(officeKey, officeSlot) == 0) {
		return -1;
	}
	if (amt_GetRoleTemplate(*(int*) (officeSlot + 8) & 0xff, roleTemplate) == 0) {
		return -1;
	}
	candidateCount = amt_CollectOfficeCandidates(*(int*) (officeSlot + 8) & 0xff, 2, candidates);
	i = 0;
	foundCount = 0;
	for (; i < 4; i++) {
		char* candidate;

		candidate = gm_LookupEntityRecordById(entityIds[i]);
		if (candidate != 0) {
			candidates[foundCount] = candidate;
			foundCount++;
		}
	}
	if (foundCount == 0) {
		return -1;
	}
	result = ai_SelectOfficeCandidate(officeKey, referenceId, entityIds, &selectionOut);
	form = d2_LoadForm(0, 0, "cutscenes\\sitzungen");
	d2_CenterForm(form, 1);
	d2_SetForm(form, 0);
	if (candidateCount < 2) {
		io_AppendText((char*) 0x12dc, referenceId[0], referenceId[0], (*(int*) (officeSlot + 8) & 0xff) + 0x253);
	}
	else {
		io_AppendText((char*) 0x12dd, referenceId[0], referenceId[0], (*(int*) (officeSlot + 8) & 0xff) + 0x253);
	}
	for (i = 0; i < foundCount; i++) {
		candidateHandles[i] =
			d2_GetWindowListItem(form, 0, io_AppendText("%ia[%1N3]$A", *(unsigned short*) candidates[i]));
	}
	for (i = foundCount; i < 4; i++) {
		candidateHandles[i] = -1;
	}
	gauge = d2_AddWindowValueGauge((WINDOW_WIDTH - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(gauge, 0x5dc, 1);
	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((void*) d2_RunCouncilVoteDialog, cut_EventLoopFlags) != 0) {
		if (d2_UpdateProgressBar(gauge, 0, 0) == 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			for (i = 0; i < foundCount; i++) {
				if (d2_CurrentElementId == candidateHandles[i]) {
					result = *(int*) ((char*) candidates[i] + 4);
					d2_DialogCloseRequested = 1;
					break;
				}
			}
		}
	}
	d2_DestroyForm(form);
	return result;
}
