#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct Handler {
	void (*fn)(void);
	int arg;
} Handler;
/* SIZE 8 */

extern Handler main_FrameHandlerStack[];
extern int main_FrameLoopDepth;
extern volatile unsigned int gm_GameTicks;
#if !defined(REBREW_GOLD)
int d2_QuickChatLastTick = 0xffffffff;
#endif
extern int d2_QuickChatFormId;
extern char lb_QuickChatBuffer[];

int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d2_DestroyForm(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);

#if defined(REBREW_GOLD)
#define QUICK_DESTROY d2_FreeWindowSlot
#else
#define QUICK_DESTROY d2_DestroyForm
#endif
#define QUICK_IN_CONSOLE (main_FrameHandlerStack[main_FrameLoopDepth].fn == d2_RunChatConsole)
#define QUICK_LAST_TICK d2_QuickChatLastTick
#define QUICK_FORM d2_QuickChatFormId
#define QUICK_NAME "misc\\quickchat"
#define QUICK_CENTER d2_CenterForm
#define QUICK_PREFIX str_dollar_C
#define QUICK_BUFFER lb_QuickChatBuffer
/* ADDRESS: GOLDTL 0x00536b10 */
/* ADDRESS: GOLDDETL 0x0051e4d0 */
/* ADDRESS: GOLD 0x00530130 */
/* ADDRESS: GOLDDE 0x00530100 */
void d2_UpdateQuickChatOverlay(void)
{
	/* A single pass shares the failed load and missing form return at +0x7d. */
	do {
		if (!QUICK_IN_CONSOLE && QUICK_LAST_TICK > gm_GameTicks - 0x23a && QUICK_LAST_TICK != -1) {
			if (QUICK_FORM == -1) {
				QUICK_FORM = d2_LoadForm(0, 0, QUICK_NAME);
				QUICK_CENTER(QUICK_FORM, 3);
				if (QUICK_FORM == -1) {
					continue;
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
	} while (0);
}
#undef QUICK_IN_CONSOLE
#undef QUICK_LAST_TICK
#undef QUICK_FORM
#undef QUICK_NAME
#undef QUICK_CENTER
#undef QUICK_DESTROY
#undef QUICK_PREFIX
#undef QUICK_BUFFER
