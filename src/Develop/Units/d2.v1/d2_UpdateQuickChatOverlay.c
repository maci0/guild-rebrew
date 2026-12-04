#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct Handler {
	void(__cdecl* fn)(void);
	int arg;
} Handler;
/* SIZE 8 */

extern Handler main_FrameHandlerStack[];
extern int main_FrameLoopDepth;
extern volatile unsigned int gm_GameTicks;
extern char str_dollar_C[];
#if !defined(REBREW_GOLD)
int d2_QuickChatLastTick = 0xffffffff;
#endif
extern int d2_QuickChatFormId;
extern char lb_QuickChatBuffer[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterForm(int, int);
void __cdecl d2_DestroyForm(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);

#if defined(REBREW_GOLD)
void __cdecl d2_FreeWindowSlot(int);
#define QUICK_IN_CONSOLE (*(unsigned int*)(0x75f780 + *(int*)0x6f229c * 8) == 0x52fe40)
#define QUICK_LAST_TICK d2_QuickChatLastTick
#define QUICK_FORM (*(int*)0x623ed0)
#define QUICK_NAME ((char*)0x6244dc)
#define QUICK_CENTER ((void (__cdecl*)(int, int))0x475840)
#define QUICK_DESTROY d2_FreeWindowSlot
#define QUICK_PREFIX str_dollar_C
#define QUICK_BUFFER ((char*)0x75fba0)
#else
#define QUICK_IN_CONSOLE (main_FrameHandlerStack[main_FrameLoopDepth].fn == d2_RunChatConsole)
#define QUICK_LAST_TICK d2_QuickChatLastTick
#define QUICK_FORM d2_QuickChatFormId
#define QUICK_NAME "misc\\quickchat"
#define QUICK_CENTER d2_CenterForm
#define QUICK_DESTROY d2_DestroyForm
#define QUICK_PREFIX str_dollar_C
#define QUICK_BUFFER lb_QuickChatBuffer
#endif
/* ADDRESS: GOLDTL 0x00536b10 */
/* ADDRESS: GOLDDE 0x0051e4d0 */
/* ADDRESS: GOLD 0x00530130 */
void __cdecl d2_UpdateQuickChatOverlay(void)
{
	if (!QUICK_IN_CONSOLE &&
	    QUICK_LAST_TICK > gm_GameTicks - 0x23a &&
	    QUICK_LAST_TICK != -1) {
		if (QUICK_FORM == -1) {
			QUICK_FORM = d2_LoadForm(0, 0, QUICK_NAME);
			QUICK_CENTER(QUICK_FORM, 3);
			if (QUICK_FORM == -1) {
				return;
			}
		}
		d2_SetForm(QUICK_FORM, 0);
		io_AppendText((char*) ((int) QUICK_PREFIX));
		io_AppendText((char*) ((int) QUICK_BUFFER));
		return;
	}
	if (QUICK_FORM == -1) {
		return;
	}
	QUICK_DESTROY(QUICK_FORM);
	QUICK_FORM = -1;
}
#undef QUICK_IN_CONSOLE
#undef QUICK_LAST_TICK
#undef QUICK_FORM
#undef QUICK_NAME
#undef QUICK_CENTER
#undef QUICK_DESTROY
#undef QUICK_PREFIX
#undef QUICK_BUFFER
