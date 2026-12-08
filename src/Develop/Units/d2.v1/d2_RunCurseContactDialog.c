int d2_ClearInteractionSlots(void);
int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void he_ApplyFluchEffect(char* obj);
extern int sv_ClickedObjekt;
/* ADDRESS: GOLD 0x005d9c70 */
void d2_RunCurseContactDialog(char *p)
{
    int status;
    d2_ClearInteractionSlots();
    while (main_RunFrameLoop((void *)d2_RunCurseContactDialog, 0x67fff)) {
        status = RegisterStatusText("contact_FLUCH_WIRKEN", *(int *)0x144a8c0, 0x16);
        if (sv_ClickedObjekt && sv_ClickedObjekt == status)
            he_ApplyFluchEffect(p);
    }
}
