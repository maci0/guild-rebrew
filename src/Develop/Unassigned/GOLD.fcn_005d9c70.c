int __cdecl d2_ClearInteractionSlots(void);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl RegisterStatusText(char*, int, int);
void __cdecl fcn_005d8de0(char* obj);
extern int sv_ClickedObjekt;
/* ADDRESS: GOLD 0x005d9c70 */
void __cdecl d2_RunCurseContactDialog(char *p)
{
    int status;
    d2_ClearInteractionSlots();
    while (main_RunFrameLoop((void *)d2_RunCurseContactDialog, 0x67fff)) {
        status = RegisterStatusText("contact_FLUCH_WIRKEN", *(int *)0x144a8c0, 0x16);
        if (sv_ClickedObjekt && sv_ClickedObjekt == status)
            fcn_005d8de0(p);
    }
}
