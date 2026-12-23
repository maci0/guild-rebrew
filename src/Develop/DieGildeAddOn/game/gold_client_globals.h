/* Gold declarations of client globals that game_data.h declares for the T&L builds only. */
#ifndef GOLD_CLIENT_GLOBALS_H
#define GOLD_CLIENT_GLOBALS_H

#ifdef REBREW_GOLD
extern unsigned char gm_PlayerCount;
extern char io_LastKeyScancode;
extern char* txt_TextEntries[];
extern char* d2_FileObjTable;
extern int tp_d2_SelectedControl;
extern unsigned short gm_GameTimeHour;
extern int cut_SkipMode;
#endif

#endif /* GOLD_CLIENT_GLOBALS_H */
