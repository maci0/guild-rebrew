/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/head_set.h"
/* clang-format on */

#include "Develop/DieGildeAddOn/game/sky_presets.h"
extern char str_empty[1];

struct CHARACTER_PORTRAIT_SPEC;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned int cut_RandMod(unsigned int);
void cut_StartSceneCutscene(char*);
int d3_BlendSceneLightingPreset(int, int, float, int);
char d3_InterpolateSceneFog(unsigned int, unsigned int, float);
void d3_InitSkyLayer(char*);
void msx_StartMusicIfAllowed(char*);
void d3_CreateSceneRain(int);
struct CHARACTER_PORTRAIT_SPEC* gm_SelectEntityHeadSet(unsigned int);
int gm_RandomMod(unsigned short);
HEAD_SET* gm_FindOrAllocHeadSet(int, int);
int evt_StartGfxScript(char*, char*);
void cut_WaitForScript(int);
float gm_ApplyEntityHealthDelta(unsigned short, int);
void cut_WaitSeconds(int);
void cut_FadeToBlack(void);
void d3_DestroySceneRain(void);
void d3_DestroySkyLayer(void);
void cut_CleanupCutscene(void);
void msx_RestoreMusicIfAllowed(void);
/* ADDRESS: GOLDTL 0x004e1b00 */
/* ADDRESS: GOLDDETL 0x004ce510 */
/* ADDRESS: GOLD 0x004e01e0 */
/* ADDRESS: GOLDDE 0x004e01e0 */
void cut_PlayHinrichtung(int eventRecord)
{
	unsigned int mode;
	ENTITY_SLOT* p;
	int ranges[5];
	char buf[256];
	ENTITY_SLOT* q;
	ENTITY_SLOT* r;
	ENTITY_SLOT* s;
	int id;
	char* r_dst;
	char* s_dst;

	mode = cut_RandMod(3);
	ranges[0] = 14000;
	ranges[1] = 12000;
	ranges[2] = 12000;
	ranges[3] = 15000;
	ranges[4] = 10000;
	p = gm_LookupEntityRecordById(*(int*) (eventRecord + 0x34));
	if (p == 0) {
		return;
	}
	q = gm_LookupEntityRecordById(*(int*) (eventRecord + 0x38));
	r = gm_LookupEntityRecordById(*(int*) (eventRecord + 0x3c));
	s = gm_LookupEntityRecordById(*(int*) (eventRecord + 0x40));
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	cut_StartSceneCutscene("Richtplatz.ed3");
	d3_BlendSceneLightingPreset(0, 0, 1.0f, 1);
	d3_InterpolateSceneFog(0, 0, 0.0f);
	if (mode == 1) {
		d3_InitSkyLayer((char*) (cut_RandMod(3) * 0x4c + (int) gm_DarkSkyPresets));
	}
	else if (mode == 2) {
		d3_InitSkyLayer((char*) (cut_RandMod(3) * 0x4c + (int) gm_CloudySkyPresets));
	}
	else {
		d3_InitSkyLayer((char*) (cut_RandMod(4) * 0x4c + (int) gm_FineSkyPresets));
	}
	msx_StartMusicIfAllowed("cd2\\ArmerDelinquent.mp3");
	if (mode == 1) {
		d3_CreateSceneRain(500);
	}
	if (q != 0) {
		id = (int) gm_SelectEntityHeadSet(q->entity_index.u16);
	}
	else {
		id = (int) gm_FindOrAllocHeadSet(gm_RandomMod(2) & 0xffff, (gm_RandomMod(0x5e) & 0xffff) + 1);
	}
	sprintf(buf, "%s ", id + 4);

	r_dst = buf + strlen(buf);
	sprintf(r_dst, "%s ", (int) gm_SelectEntityHeadSet(p->entity_index.u16) + 4);

	r_dst = buf + strlen(buf);
	if (r != 0) {
		id = (int) gm_SelectEntityHeadSet(r->entity_index.u16);
	}
	else {
		id = (int) gm_FindOrAllocHeadSet(gm_RandomMod(2) & 0xffff, (gm_RandomMod(0x5e) & 0xffff) + 1);
	}
	sprintf(r_dst, "%s ", id + 4);

	s_dst = buf + strlen(buf);
	if (s != 0) {
		id = (int) gm_SelectEntityHeadSet(s->entity_index.u16);
	}
	else {
		id = (int) gm_FindOrAllocHeadSet(gm_RandomMod(2) & 0xffff, (gm_RandomMod(0x5e) & 0xffff) + 1);
	}
	sprintf(s_dst, str_fmt_s, id + 4);
	evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-create.esc", buf);
	cut_WaitForScript(evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-intro.esc", str_empty));
	if (*(int*) (eventRecord + 0xc) == *(int*) (gm_LocalPlayerSlot * 0x21c + (int) gm_EntityIdField)) {
		gm_ApplyEntityHealthDelta(p->entity_index.u16, -(p->scale.f32 + 5.0f));
	}
	switch (*(signed char*) (eventRecord + 0x7c)) {
	case 0:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-kopf.esc", str_empty);
		break;
	case 1:
	case 2:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-galgen.esc", str_empty);
		break;
	case 3:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-shaufen.esc", str_empty);
		break;
	case 4:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-kanone.esc", str_empty);
		break;
	}
	cut_WaitSeconds(ranges[*(signed char*) (eventRecord + 0x7c)]);
	cut_FadeToBlack();
	cut_WaitForScript(evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-exit.esc", str_empty));
	if (mode != 0) {
		d3_DestroySceneRain();
	}
	d3_DestroySkyLayer();
	cut_StartTick = 0;
	cut_CleanupCutscene();
	d2_SuppressOverlay = 0;
	msx_RestoreMusicIfAllowed();
}
