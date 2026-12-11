typedef struct {
    int unk0[2];
    unsigned int role;
    int unk1[3];
} OFFICE_SLOT;

typedef struct {
    int data[6];
} OFFICE_ROLE_TEMPLATE;

typedef struct {
    int local54;
    unsigned char *candidates[4];
    int items[4];
    OFFICE_SLOT officeSlot;
    OFFICE_ROLE_TEMPLATE roleTemplate;
} LOCALS;

extern int cut_EventLoopFlags;
extern int d2_CurrentElementId;
extern int d2_DialogCloseRequested;
extern int d2_DialogButtonAction;
extern int d2_CurrentWindowId;
extern char *d2_CurrentWindow;

int amt_FindOfficeSlotByKey(int key, void *dst);
int amt_GetRoleTemplate(int role, void *out);
int amt_CollectOfficeCandidates(int role, int max, unsigned char **out);
unsigned char * gm_LookupEntityRecordById(int id);
int ai_SelectOfficeCandidate(int key, unsigned short *out, int *ids, int *local54);
int d2_LoadForm(int a, int b, const char *name);
void d2_CenterForm(int handle, int flag);
int d2_SetForm(int handle, int mode);
int io_AppendText(int first, ...);
int d2_GetWindowListItem(int handle, int item, int index);
int d2_AddWindowSlider(int x, int y, int a3, int a4, int a5, int a6, int a7, int win_id);
int d2_UpdateProgressBar(int h, int total, int reset);
int main_RunFrameLoop(int (*callback)(void), int flags);
void d2_FreeWindowSlot(int handle);
int d2_RunCouncilVoteDialog(void);
/* ADDRESS: GOLD 0x004dab50 */
int d2_RunOfficeCandidateElection(int key, unsigned short *out, int *ids, int *param_4)
{
    LOCALS l;
    int i;
    int n;
    int count;
    int handle;
    int slider;
    int result;
    unsigned char *p;

    *param_4 = 0;
    if (amt_FindOfficeSlotByKey(key, &l.officeSlot) == 0)
        return -1;
    if (amt_GetRoleTemplate(l.officeSlot.role & 0xff, &l.roleTemplate) == 0)
        return -1;

    count = amt_CollectOfficeCandidates(l.officeSlot.role & 0xff, 2, l.candidates);
    i = 0;
    n = 0;
    do {
        p = gm_LookupEntityRecordById(ids[i]);
        if (p != 0) {
            l.candidates[n] = p;
            n++;
        }
        i++;
    } while (i < 4);

    if (n == 0)
        return -1;

    param_4 = (int *)ai_SelectOfficeCandidate(key, out, ids, &l.local54);
    handle = d2_LoadForm(0, 0, "cutscenes\\sitzungen");
    d2_CenterForm(handle, 1);
    d2_SetForm(handle, 0);

    if (count < 2) {
        io_AppendText(0x12dc, *out, *out, (l.officeSlot.role & 0xff) + 0x253);
    } else {
        io_AppendText(0x12dd, *out, *out, (l.officeSlot.role & 0xff) + 0x253);
    }

    for (i = 0; i < n; i++) {
        l.items[i] = d2_GetWindowListItem(handle, 0,
            io_AppendText("%ia[%1N3]$A", *(unsigned short *)l.candidates[i]));
    }
    for (i = n; i < 4; i++) {
        l.items[i] = -1;
    }

    slider = d2_AddWindowSlider((*(short *) (d2_CurrentWindow + 8) - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
    d2_UpdateProgressBar(slider, 0x5dc, 1);
    d2_DialogButtonAction = -1;

    result = main_RunFrameLoop(d2_RunCouncilVoteDialog, cut_EventLoopFlags);
    while (result != 0) {
        if (d2_UpdateProgressBar(slider, 0, 0) == 0) {
            d2_DialogCloseRequested = 1;
        } else if (d2_DialogButtonAction != -1) {
            for (i = 0; i < n; i++) {
                if (d2_CurrentElementId == l.items[i]) {
                    param_4 = *(int **)(l.candidates[i] + 4);
                    d2_DialogCloseRequested = 1;
                    break;
                }
            }
        }
        result = main_RunFrameLoop(d2_RunCouncilVoteDialog, cut_EventLoopFlags);
    }
    d2_FreeWindowSlot(handle);
    return (int)param_4;
}
