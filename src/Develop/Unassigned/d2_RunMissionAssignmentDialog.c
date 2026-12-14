extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern int d2_DialogCloseRequested;
extern char str_N[3];

char * gm_LookupMissionSpec(int key);
int d2_LoadForm(int, int, char *);
void d2_CenterTopLevelWindows(int);
int d2_SetForm(int, int);
void io_AppendText(int);
int sprintf(char *, char *, ...);
int d3snd_PlaySoundEffect(int, int, char *, int);
int main_RunFrameLoop(int (*)(int, int), int);
void d2_FreeWindowSlot(int);
int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);

/* ADDRESS: GOLD 0x004b3d50 */
int d2_RunMissionAssignmentDialog(int param_1, int param_2)
{
    int result;
    char *spec;
    int form;
    int sound;
    int loop;
    char buffer[256];

    result = 0;
    spec = gm_LookupMissionSpec(param_1);
    form = d2_LoadForm(0, 0, "special\\mission");
    d2_CenterTopLevelWindows(form);
    d2_SetForm(form, 1);
    io_AppendText(*(int *)(spec + 8) + 1);
    io_AppendText((int)&str_N);
    io_AppendText(0x7d);
    io_AppendText((int)&str_N);
    io_AppendText(0x7e);
    sprintf(buffer, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int *)(spec + 0xc));
    sound = d3snd_PlaySoundEffect(-7, 0, buffer, -1);
    loop = main_RunFrameLoop(d2_RunMissionAssignmentDialog, param_2);
    while (loop != 0)
    {
        if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1)
        {
            d2_DialogCloseRequested = 1;
        }
        if (d2_DialogButtonAction == 0)
        {
            result = 1;
            d2_DialogCloseRequested = 1;
        }
        loop = main_RunFrameLoop(d2_RunMissionAssignmentDialog, param_2);
    }
    if (form != -1)
    {
        d2_FreeWindowSlot(form);
    }
    if (sb_CheckVoicePlaying(sound) != 0)
    {
        sb_StopVoice(sound, 0x19);
    }
    return result;
}
