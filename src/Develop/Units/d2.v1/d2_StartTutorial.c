typedef char* (*pagefn)(void);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_TutorialNodeList;
extern int d2_CompletedTutorialFlags[5];
extern pagefn d2_TutorialChapterInitFns[5];
extern int* const d2_TutorialState;

char* d2_InitTutorialMainIntro(void);
char* d2_InitTutorialMainOutro(void);
int d2_LoadForm(int, int, char*);
void d2_SetFormVisibility(int, int);
void d2_CenterForm(int, int);

/* ADDRESS: GOLDDETL 0x005667a0 */
/* ADDRESS: GOLDDE 0x00578180 */
int d2_StartTutorial(void)
{
	char* last_tutorial_node;
	int n;
	int i;

	if (d2_TutorialActive != 0) {
		return -3;
	}
	n = 0;
	for (i = 0; i < 5; i++) {
		if (d2_CompletedTutorialFlags[i] == 1) {
			n++;
		}
	}
	if (n == 0) {
		return -2;
	}
	d2_TutorialNodeList = d2_InitTutorialMainIntro();
	if (d2_TutorialNodeList == 0) {
		goto fail;
	}
	last_tutorial_node = d2_TutorialNodeList;
	while (*(char**) (last_tutorial_node + 0x70) != 0) {
		last_tutorial_node = *(char**) (last_tutorial_node + 0x70);
	}
	for (i = 0; i < 5; i++) {
		if (d2_CompletedTutorialFlags[i] == 1) {
			*(char**) (last_tutorial_node + 0x70) = d2_TutorialChapterInitFns[i]();
			if (*(char**) (last_tutorial_node + 0x70) == 0) {
				goto fail;
			}
			while (*(char**) (last_tutorial_node + 0x70) != 0) {
				last_tutorial_node = *(char**) (last_tutorial_node + 0x70);
			}
		}
	}
	*(char**) (last_tutorial_node + 0x70) = d2_InitTutorialMainOutro();
	if (*(char**) (last_tutorial_node + 0x70) == 0) {
	fail:
		d2_ShutdownTutorial();
		return -1;
	}
	d2_TutorialState[0] = 1;
	d2_TutorialState[1] = 1;
	d2_TutorialState[2] = gm_GameTicks;
	d2_TutorialState[3] = gm_GameTicks;
	d2_TutorialState[4] = 0;
	d2_TutorialState[5] = 0;
	d2_TutorialState[6] = (int) d2_TutorialNodeList;
	d2_TutorialState[5] = 0;
	d2_TutorialState[7] = 0;
	d2_TutorialState[8] = -1;
	d2_TutorialState[9] = d2_LoadForm(0, 0, "tutorial\\inline_form");
	d2_SetFormVisibility(d2_TutorialState[9], 0);
	d2_CenterForm(d2_TutorialState[9], 3);
	d2_TutorialState[10] = 0;
	d2_TutorialState[11] = 0;
	d2_TutorialState[12] = 0;
	d2_TutorialState[13] = d2_LoadForm(0, 0, "tutorial\\aux_form");
	d2_SetFormVisibility(d2_TutorialState[13], 0);
	d2_CenterForm(d2_TutorialState[13], 3);
	d2_TutorialState[15] = 0;
	d2_TutorialState[16] = 0;
	d2_TutorialState[22] = 0;
	d2_TutorialState[21] = 0;
	d2_TutorialState[23] = 0;
	d2_TutorialState[24] = -1;
	d2_TutorialState[26] = -1;
	d2_TutorialState[27] = -1;
	d2_TutorialActive = 1;
	d2_TutorialPaused = 1;
	return 0;
}

int* d2_CreateTutorialChapter1(void);
int* d2_CreateTutorialChapter2(void);
void* d2_CreateTutorialChapter3(void);
int* d2_CreateTutorialChapter4(void);
int* d2_CreateTutorialChapter5(void);

/* ADDRESS: GOLDTL 0x006a81f0 */
/* ADDRESS: GOLDDETL 0x00652460 */
/* ADDRESS: GOLD 0x006291a0 */
/* ADDRESS: GOLDDE 0x006291a0 */
pagefn d2_TutorialChapterInitFns[5] = {
	(pagefn) d2_CreateTutorialChapter1,
	(pagefn) d2_CreateTutorialChapter2,
	(pagefn) d2_CreateTutorialChapter3,
	(pagefn) d2_CreateTutorialChapter4,
	(pagefn) d2_CreateTutorialChapter5,
};
