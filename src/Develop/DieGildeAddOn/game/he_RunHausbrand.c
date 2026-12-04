/* Gold scan/time operands and cleanup field verified at 0x00564c50. */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern unsigned char g_entity_base[];
#if defined(REBREW_GOLD)
#define HAUSBRAND_VOICE_FIELD (0x20c)
#elif defined(REBREW_GOLDDE)
#else
#endif
#if !defined(REBREW_GOLD)
#define HAUSBRAND_VOICE_FIELD (0x210)
#endif

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int d3_CurrentContextIndex;
extern int d3_RainEffect;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_EntityIdField[];
extern char str_empty[];
extern char str_dummy_TUER[];
extern char str_dummy_FAHNE[];
extern char str_dummy_RAUCH_0[];
extern char str_dummy_BRAND[];
extern char str_Brand_Zerstoert[];
extern char str_arbeit_schoepfen[];
extern char str_Brand[];
extern char str_brand_he_i_i[];
extern char str_specialEvents_hausbrand_esc[];
extern char str_Brand_Betroffen[];
extern char str_Stichflamme_s[];
extern char str_Brand_l[];

int __cdecl cm_GetCommandStatus(int);
BUILDING_RECORD*__cdecl gm_StartFilteredEntitySearch(int, ...);
int __cdecl gm_CalcWorkMinutesBetween(int *, int *);
void __cdecl gm_AdjustGebaeudeCondition(char *, int);
int __cdecl d3snd_QueueSound(int, int, char *, int, int);
void __cdecl gm_AddTime(char *, int, int, int);
char *__cdecl gm_LookupEntityRecordById(int);
char *__cdecl d3_FindSceneObject(char *, int, int, char *);
void __cdecl d3_TransformPoint(char *, char *, float *);
int __cdecl ch_StartMovement(int, int, int, char *, int, char *);
int __cdecl cm_SendSetHE(int, char *);
void __cdecl cm_SendCancelCharacterActions(int);
int __cdecl sprintf(char *, char *, ...);
int __cdecl evt_FindScriptByName(char *);
int __cdecl evt_RequestScriptExit(char *);
void __cdecl d3snd_StopSourceVoiceSafe(int);
void __cdecl he_FreeAction(char *);
void __cdecl d3_SelectSceneContext(int, int);
char *__cdecl sb_PrepareVoice(int, char *);
int __cdecl d3snd_AttachSoundSource(int, int, int, float);
void __cdecl d3snd_PlaySource(int, int, int, int);
void __cdecl d3snd_PlayObjectSound(int, int, int, float);
void __cdecl io_FormatTextBuffer(char *, int, ...);
int __cdecl he_MessageBoxQuickjump(int, int, char *, unsigned char, int, int, int, char *, char *);
int __cdecl gm_RandomMod(unsigned short);
char *__cdecl evt_LoadGfxScript(char *);
int __cdecl evt_CallScriptFunction(int, int, int, int, int);
char *__cdecl gm_FindNearestBuildingByKind(char *, int);
void __cdecl cm_RequestChangePlayerHe(int, int, int);
void __cdecl cm_RequestPlayAnimation(int, char *, int);

/* Gold native pushes name these existing string views and lookup callee. */
#if defined(REBREW_GOLD)
#define str_dummy_FAHNE ((char*) 0x62418c)
#define str_Brand_Zerstoert ((char*) 0x627a80)
#define str_arbeit_schoepfen ((char*) 0x627a90)
#define str_Brand ((char*) 0x627aa4)
#define str_brand_he_i_i ((char*) 0x627aac)
#define str_specialEvents_hausbrand_esc ((char*) 0x627abc)
#define str_Brand_Betroffen ((char*) 0x627ad8)
#define str_Stichflamme_s ((char*) 0x627ae8)
#define str_Brand_l ((char*) 0x627af8)
char* __cdecl d3_FindSceneObjectGold(char*, int, char*, char*);
#define d3_FindSceneObject d3_FindSceneObjectGold
#endif

/* ADDRESS: GOLDTL 0x0056cfc0 */
/* ADDRESS: GOLDDE 0x00552fc0 */
void __cdecl he_RunHausbrand(char *action)
{
	BUILDING_RECORD* e;
	char *r;
	char *m;
	char *h;
	int *p;
	int *q;
	int i;
	int n;
	int d;
	float f;

	if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) &&
	    (n = ((HE_ACTION_RECORD*) action)->f_84) != -1) {
		if (!cm_GetCommandStatus(n))
			return;
		((HE_ACTION_RECORD*) action)->f_84 = -1;
	}
	switch (((HE_ACTION_RECORD*) action)->f_70) {
	case 0:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (e != 0) {
			if (e->f_5a.u8[0] & 1) {
				((HE_ACTION_RECORD*) action)->f_70 = -1;
				return;
			}
			if (((HE_ACTION_RECORD*) action)->f_b4.u8 >= 3)
				goto inc_step;
			{
				char names[3][64] = {"dummy_FAHNE", "dummy_RAUCH_0", "dummy_BRAND"};
				float pos[3] = {-243.0f, -90.0f, 190.0f};
				char text[0x400];
				int v10 = d3_CurrentContextIndex;

				if (e->f_61.s32 != 0) {
					d3_SelectSceneContext(0, 1);
					if (action[0xb4] == 1) {
						r = sb_PrepareVoice(0, str_Brand_l);
						if (r != 0 &&
						    (r = (char *)d3snd_AttachSoundSource((int)r, e->f_61.s32, 0x6b, 2200.0f)) != 0)
							d3snd_PlaySource((int)r, 0, 0, 0);
					} else if (action[0xb4] == 0) {
						r = sb_PrepareVoice(0, str_Stichflamme_s);
						if (r != 0)
							d3snd_PlayObjectSound((int)r, e->f_61.s32, 0x6b, 2200.0f);
						if (e->slot_index.u16 == gm_LocalPlayerSlot) {
							d3snd_QueueSound(-8, 0, str_Brand_Betroffen, 0, 100);
							if (action[0x104]) {
								io_FormatTextBuffer(text, 0x42d6, e);
								he_MessageBoxQuickjump(
									*(int *)(gm_EntityIdField + gm_LocalPlayerSlot * 0x21c),
									-1, text, 0, 0x5ed, e->entity_id.s32, -1, 0,
									str_empty);
							}
						}
					}
					r = d3_FindSceneObject((char *)e->f_61.s32, 0x100, 0,
							 &names[((HE_ACTION_RECORD*) action)->f_b4.u8][0]);
					if (r != 0) {
						d3_TransformPoint(r, r + 0x4c, pos);
					} else {
						r = d3_FindSceneObject((char *)e->f_61.s32, 0x100, 0,
								 str_dummy_FAHNE);
					}
					if (r != 0) {
						d3_TransformPoint(r, r + 0x4c, pos);
						pos[0] = (float)(gm_RandomMod(0x40) & 0xffff) + pos[0] - 32.0f;
						pos[2] = (float)(gm_RandomMod(0x40) & 0xffff) + pos[2] - 32.0f;
						pos[1] = pos[1] - 20.0;
						m = evt_LoadGfxScript(str_specialEvents_hausbrand_esc);
						if (m != 0) {
							sprintf(m, str_brand_he_i_i, ((HE_ACTION_RECORD*) action)->serial,
								((HE_ACTION_RECORD*) action)->f_b4.u8);
							evt_CallScriptFunction((int)m, 3, pos[0], pos[1],
								     pos[2]);
							*(int *)(m + 0x104) = 0;
						}
					}
				} else if (((HE_ACTION_RECORD*) action)->flags.u8 & 2) {
					((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(-1, action);
					return;
				}
				*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_GameTime;


				*(pos14_7f4c00*) (action + 0x60) = *(pos14_7f4c00*) &gm_GameTime;


				gm_AddTime(action + 0x52, 0, 4, 0);
				d3_SelectSceneContext(v10, 1);
			}
		} else {
inc_step:
			(((HE_ACTION_RECORD*) action)->f_70)++;
		}
		if (e == 0) {
			*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_GameTime;


		}
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) &&
		    ((HE_ACTION_RECORD*) action)->f_b4.u8 == 1) {
			i = 0;
			n = (int)gm_FindNearestBuildingByKind((char *) e, 3);
			if (n != 0) {
				h = gm_EntityIdField + 0x180;
				q = (int *)(action + 0xb8);
				do {
					if (*(h - 0x17c) != 0 &&
					    *(int *)h != 0 &&
					    *(int *)(*(int *)h + 0x2c) == e->entity_id.s32 &&
					    (*(h - 4) == 0 || *(h - 4) == 4) &&
					    i < 0x10) {
						m = (char *)*(int *)(h - 0x180);
						*q = (int)m;
						cm_RequestChangePlayerHe((int)m, 0, 0);
						cm_SendCancelCharacterActions(*q);
						ch_StartMovement(*q, *(int *)(n + 1), -1, 0, 1, str_Brand);
						cm_RequestPlayAnimation(*q, str_arbeit_schoepfen,
							     (gm_RandomMod(2) & 0xffff) + 1);
						i++;
						q++;
					}
					h += 0x21c;
				} while ((int)h < ((int) g_entity_base + 0x184));
			}
		}
		if (((HE_ACTION_RECORD*) action)->f_b4.u8 >= 3)
			break;
		((HE_ACTION_RECORD*) action)->f_b4.u8 = ((HE_ACTION_RECORD*) action)->f_b4.u8 + 1;
		return;
	case 1:
		if (!(((HE_ACTION_RECORD*) action)->flags.u8 & 2))
			return;
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (((HE_ACTION_RECORD*) action)->f_b0 > 0) {
			if (e != 0) {
				float pos[3];
				float tmp;
				double dtmp;

				f = 1.0f;
				p = (int *)(action + 0x60);
				tmp = (float)gm_CalcWorkMinutesBetween(p, &gm_GameTime) * (1.0f / 6.0f);
				n = (tmp + tmp);
				if (d3_RainEffect != 0) {
					dtmp = *(int *)d3_RainEffect * 0.002;
					f = 1.0 + dtmp * 0.7;
				}
				((HE_ACTION_RECORD*) action)->f_b0 =
					((float)((HE_ACTION_RECORD*) action)->f_b0 - n * f);
				gm_AdjustGebaeudeCondition((char *) e, -n);
				if (e->slot_index.u16 == gm_LocalPlayerSlot &&
				    ((HE_ACTION_RECORD*) action)->f_fc.u32 + 0x20d < (unsigned int)tb_TimerTicks) {
					d = e->f_5c.c - n;
					if (d <= 0) {
						d3snd_QueueSound(-8, 0, str_Brand_Zerstoert, 2, 100);
						((HE_ACTION_RECORD*) action)->f_fc.s32 = tb_TimerTicks;
					} else if (d <= 0xa) {
						d3snd_QueueSound(-8, 0, str_Brand_Zerstoert, 1, 100);
						((HE_ACTION_RECORD*) action)->f_fc.s32 = tb_TimerTicks;
					} else if (d <= 0x19) {
						d3snd_QueueSound(-8, 0, str_Brand_Zerstoert, 0, 100);
						((HE_ACTION_RECORD*) action)->f_fc.s32 = tb_TimerTicks;
					}
				}
				*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_GameTime;


				*(pos14_7f4c00*) (action + 0x60) = *(pos14_7f4c00*) &gm_GameTime;


				e = 0;
				gm_AddTime(action + 0x52, 0, 4, 0);
				if (((HE_ACTION_RECORD*) action)->f_b4.u8 < 3)
					((HE_ACTION_RECORD*) action)->f_70 = 0;
				i = 0;
				p = (int *)(action + 0xb8);
				n = 0x10;
				do {
					if (*p != -1) {
						if (e == 0) {
							e = gm_StartFilteredEntitySearch(1, 1,
										 ((HE_ACTION_RECORD*) action)->f_ac.s32);
							i = (int)gm_FindNearestBuildingByKind((char *) e, 3);
						}
						r = gm_LookupEntityRecordById(*p);
						if (r != 0 &&
						    (m = *(char **)(r + 0x184)) != 0 &&
						    *(int *)(m + 0x2c) == -1 &&
						    *(int *)(m + 0x128) == 0 &&
						    (m = d3_FindSceneObject((char *)e->f_61.s32, 0x100, 0,
								      str_dummy_TUER)) != 0) {
							d3_TransformPoint(m, m + 0x4c, pos);
							if (!(CompareVector3WithinTolerance(
								    (float *)(*(int *)(*(int *)(r + 0x184) + 0x34) + 0x4c),
								    pos, 80.0f) != 0)) {
								ch_StartMovement(*p, e->entity_id.s32, -1, 0, 1,
									     str_Brand);
							} else {
								if (i != 0)
									ch_StartMovement(*p, *(int *)(i + 1), -1, 0, 1,
										     str_Brand);
							}
						}
					}
					p++;
				} while (--n);
			}
			if (((HE_ACTION_RECORD*) action)->f_b0 > 0 && e != 0)
				return;
		}
		((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(-1, action);
		return;
	case 0xfffffffe:
	case 0xffffffff: {
		char buf[0x40];

		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) && e != 0) {
			p = (int *)(action + 0xb8);
			i = 0x10;
			do {
				if (*p != -1) {
					cm_SendCancelCharacterActions(*p);
					ch_StartMovement(*p, e->entity_id.s32, -1, 0, 0, str_Brand);
				}
				p++;
			} while (--i);
		}
		for (i = 0; i < 3; i++) {
			sprintf(buf, str_brand_he_i_i, ((HE_ACTION_RECORD*) action)->serial, i);
			n = evt_FindScriptByName(buf);
			if (n != 0)
				evt_RequestScriptExit((char *)n);
		}
		if (e != 0 && e->f_61.s32 != 0 &&
		    (n = *(int *)(e->f_61.s32 + HAUSBRAND_VOICE_FIELD)) != 0)
			d3snd_StopSourceVoiceSafe(n);
		he_FreeAction(action);
		break;
	}
	default:
		break;
	}
}
