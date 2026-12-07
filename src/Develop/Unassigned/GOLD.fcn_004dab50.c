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

extern int g_60d340;
extern int g_5fe710;
extern int g_6f22a0;
extern int g_f8a668;
extern int g_6ed938;
extern short *g_6ed980;

int __cdecl amt_FindOfficeSlotByKey(int key, void *dst);
int __cdecl amt_GetRoleTemplate(int role, void *out);
int __cdecl amt_CollectOfficeCandidates(int role, int max, unsigned char **out);
unsigned char * __cdecl gm_LookupEntityRecordById(int id);
int __cdecl ai_SelectOfficeCandidate(int key, unsigned short *out, int *ids, int *local54);
int __cdecl d2_LoadForm(int a, int b, const char *name);
int __cdecl fcn_00475840(int handle, int flag);
int __cdecl d2_SetForm(int handle, int mode);
int __cdecl io_AppendText(int first, ...);
int __cdecl d2_GetWindowListItem(int handle, int item, int index);
int __cdecl d2_AddWindowSlider(int x, int y, int a3, int a4, int a5, int a6, int a7, int win_id);
int __cdecl d2_UpdateProgressBar(int h, int total, int reset);
int __cdecl main_RunFrameLoop(int (__cdecl *callback)(void), int flags);
void __cdecl d2_FreeWindowSlot(int handle);
int __cdecl d2_RunCouncilVoteDialog(void);
/* ADDRESS: GOLD 0x004dab50 */
int __cdecl d2_RunOfficeCandidateElection(int key, unsigned short *out, int *ids, int *param_4)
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
    fcn_00475840(handle, 1);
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

    slider = d2_AddWindowSlider((g_6ed980[4] - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, g_6ed938);
    d2_UpdateProgressBar(slider, 0x5dc, 1);
    g_f8a668 = -1;

    result = main_RunFrameLoop(d2_RunCouncilVoteDialog, g_60d340);
    while (result != 0) {
        if (d2_UpdateProgressBar(slider, 0, 0) == 0) {
            g_6f22a0 = 1;
        } else if (g_f8a668 != -1) {
            for (i = 0; i < n; i++) {
                if (g_5fe710 == l.items[i]) {
                    param_4 = *(int **)(l.candidates[i] + 4);
                    g_6f22a0 = 1;
                    break;
                }
            }
        }
        result = main_RunFrameLoop(d2_RunCouncilVoteDialog, g_60d340);
    }
    d2_FreeWindowSlot(handle);
    return (int)param_4;
}
