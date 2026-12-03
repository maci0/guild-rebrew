#include <stdio.h>
#include <string.h>
#include "game_data.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int cut_EventLoopFlags;
extern int d2_SuppressOverlay;
extern int cut_StartTick;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl cut_RandMod(int);
void __cdecl cut_StartSceneCutscene(char*);
void __cdecl d3_InitSkyLayer(char*);
void __cdecl msx_StartMusicIfAllowed(char*);
void __cdecl d3_CreateSceneRain(int);
int __cdecl gm_SelectEntityHeadSet(int);
int __cdecl gm_FindOrAllocHeadSet(int, int);
int __cdecl evt_StartGfxScript(char*, char*);
void __cdecl cut_WaitForScript(int);
int __cdecl gm_RandomMod(unsigned short);
float __cdecl gm_ApplyEntityHealthDelta(unsigned short, int);
void __cdecl cut_FadeToBlack(void);
void __cdecl d3_DestroySceneRain(void);
void __cdecl d3_DestroySkyLayer(void);
void __cdecl cut_CleanupCutscene(void);
void __cdecl msx_RestoreMusicIfAllowed(void);
int __cdecl d3_BlendSceneLightingPreset(int, float, float, int);

/* ADDRESS: GOLDTL 0x004e1b00 */
/* ADDRESS: GOLDDE 0x004ce510 */
void __cdecl cut_PlayHinrichtung(int eventRecord)
{
	int mode;
	ENTITY_SLOT* p;
	int ranges[5];
	char buf[256];
	ENTITY_SLOT* q;
	ENTITY_SLOT* r;
	ENTITY_SLOT* s;
	char* scene;
	int id;
	char* s_dst;
	char* r_dst;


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
	d3_InterpolateSceneFog(0, 0, 0);
	if (mode == 1) {
#if defined(REBREW_GOLDDE)
		d3_InitSkyLayer((char*) (cut_RandMod(3) * 0x4c + 0x64cd50));
#else
		d3_InitSkyLayer((char*) (cut_RandMod(3) * 0x4c + ((int) &str_fmt_s + 0x297b8)));
#endif
	} else if (mode == 2) {
#if defined(REBREW_GOLDDE)
		d3_InitSkyLayer((char*) (cut_RandMod(3) * 0x4c + 0x64cc68));
#else
		d3_InitSkyLayer((char*) (cut_RandMod(3) * 0x4c + ((int) &str_fmt_s + 0x296d0)));
#endif
	} else {
#if defined(REBREW_GOLDDE)
		d3_InitSkyLayer((char*) (cut_RandMod(4) * 0x4c + 0x64cb38));
#else
		d3_InitSkyLayer((char*) (cut_RandMod(4) * 0x4c + ((int) &str_fmt_s + 0x295a0)));
#endif
	}
	msx_StartMusicIfAllowed("cd2\\ArmerDelinquent.mp3");
	if (mode == 1) {
		d3_CreateSceneRain(500);
	}
	if (q != 0) {
		id = gm_SelectEntityHeadSet(q->entity_index.u16);
	} else {
		id = gm_FindOrAllocHeadSet(gm_RandomMod(2) & 0xffff, (gm_RandomMod(0x5e) & 0xffff) + 1);
	}
	sprintf(buf, "%s ", id + 4);

	r_dst = buf + strlen(buf);
	sprintf(r_dst, "%s ", gm_SelectEntityHeadSet(p->entity_index.u16) + 4);

	r_dst = buf + strlen(buf);
	if (r != 0) {
		id = gm_SelectEntityHeadSet(r->entity_index.u16);
	} else {
		id = gm_FindOrAllocHeadSet(gm_RandomMod(2) & 0xffff, (gm_RandomMod(0x5e) & 0xffff) + 1);
	}
	sprintf(r_dst, "%s ", id + 4);

	s_dst = buf + strlen(buf);
	if (s != 0) {
		id = gm_SelectEntityHeadSet(s->entity_index.u16);
	} else {
		id = gm_FindOrAllocHeadSet(gm_RandomMod(2) & 0xffff, (gm_RandomMod(0x5e) & 0xffff) + 1);
	}
	sprintf(s_dst, (char*) &str_fmt_s, id + 4);
	evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-create.esc", buf);
	cut_WaitForScript(evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-intro.esc", ""));
	if (*(int*) (eventRecord + 0xc) == *(int*) (gm_LocalPlayerSlot * 0x21c + (int) &gm_EntityIdField)) {
		gm_ApplyEntityHealthDelta(p->entity_index.u16, -(p->scale.f32 + 5.0f));
	}
	switch (*(char*) (eventRecord + 0x7c)) {
	case 0:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-kopf.esc", "");
		break;
	case 1:
	case 2:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-galgen.esc", "");
		break;
	case 3:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-shaufen.esc", "");
		break;
	case 4:
		evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-kanone.esc", "");
		break;
	}
	cut_WaitSeconds(ranges[*(char*) (eventRecord + 0x7c)]);
	cut_FadeToBlack();
	cut_WaitForScript(evt_StartGfxScript("cutscenes\\hinrichtung\\hinrichtung-exit.esc", ""));
	if (mode != 0) {
		d3_DestroySceneRain();
	}
	d3_DestroySkyLayer();
	cut_StartTick = 0;
	cut_CleanupCutscene();
	d2_SuppressOverlay = 0;
	msx_RestoreMusicIfAllowed();
}
