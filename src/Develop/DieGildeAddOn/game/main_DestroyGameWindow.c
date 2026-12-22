extern char main_AppInstance[];
int(__stdcall* f1_5eb25c)(int);
int(__stdcall* f2_5eb218)(int, int);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005316a0 */
/* ADDRESS: GOLDDE 0x00531670 */
void main_DestroyGameWindow(void)
{
	((int(__stdcall*)(int)) * (void**) 0x5eb25c)(*(int*) 0x6f2588);
	((int(__stdcall*)(int, int)) * (void**) 0x5eb218)(0x624944, *(int*) main_AppInstance);
}
#else
extern char main_AppInstance[];
#if defined(REBREW_GOLDDETL)
#define DESTROY_WINDOW_SLOT 0x615264
#define UNREGISTER_CLASS_SLOT 0x615224
#define GAME_WINDOW 0x71da60
#define WINDOW_CLASS_NAME 0x64dbcc
#else
#define DESTROY_WINDOW_SLOT 0x6622cc
#define UNREGISTER_CLASS_SLOT 0x662280
#define GAME_WINDOW 0x774940
#define WINDOW_CLASS_NAME 0x6a37fc
#endif

/* ADDRESS: GOLDTL 0x00538140 */
/* ADDRESS: GOLDDETL 0x0051fa10 */
void main_DestroyGameWindow(void)
{
	((int(__stdcall*)(int)) * (void**) DESTROY_WINDOW_SLOT)(*(int*) GAME_WINDOW);
	((int(__stdcall*)(int, int)) * (void**) UNREGISTER_CLASS_SLOT)(WINDOW_CLASS_NAME, *(int*) main_AppInstance);
}
#endif
