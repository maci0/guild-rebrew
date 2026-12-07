extern int g_14673a0;
extern int g_f8a668;
extern int g_6f22a0;
extern char g_6024c4;

char * __cdecl gm_LookupMissionSpec(int key);
int __cdecl d2_LoadForm(int, int, char *);
void __cdecl d2_CenterTopLevelWindows(int);
int __cdecl d2_SetForm(int, int);
void __cdecl io_AppendText(int);
int __cdecl fcn_005de7a2(char *, char *, ...);
int __cdecl d3snd_PlaySoundEffect(int, int, char *, int);
int __cdecl main_RunFrameLoop(int (__cdecl *)(int, int), int);
void __cdecl d2_FreeWindowSlot(int);
int __cdecl sb_CheckVoicePlaying(int);
void __cdecl sb_StopVoice(int, int);

/* ADDRESS: GOLD 0x004b3d50 */
int __cdecl d2_RunMissionAssignmentDialog(int param_1, int param_2)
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
    io_AppendText((int)&g_6024c4);
    io_AppendText(0x7d);
    io_AppendText((int)&g_6024c4);
    io_AppendText(0x7e);
    fcn_005de7a2(buffer, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int *)(spec + 0xc));
    sound = d3snd_PlaySoundEffect(-7, 0, buffer, -1);
    loop = main_RunFrameLoop(d2_RunMissionAssignmentDialog, param_2);
    while (loop != 0)
    {
        if (g_14673a0 != 0 || g_f8a668 == 1)
        {
            g_6f22a0 = 1;
        }
        if (g_f8a668 == 0)
        {
            result = 1;
            g_6f22a0 = 1;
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
