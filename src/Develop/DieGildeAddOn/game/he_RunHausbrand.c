/* Gold scan/time operands and cleanup field verified at 0x00564c50. */
#include "Develop/DieGildeAddOn/game/building_record.h"
#if defined(REBREW_GOLD)
#define HAUSBRAND_PLAYER_SCAN_END (0x7d6104)
#define HAUSBRAND_CURRENT_TIME (0x770ae0)
#define HAUSBRAND_VOICE_FIELD (0x20c)
#elif defined(REBREW_GOLDDE)
#define HAUSBRAND_PLAYER_SCAN_END (0x8022c4)
#define HAUSBRAND_CURRENT_TIME (0x79cca0)
#else
#define HAUSBRAND_PLAYER_SCAN_END (0x85a224)
#define HAUSBRAND_CURRENT_TIME (0x7f4c00)
#endif
#if !defined(REBREW_GOLD)
#define HAUSBRAND_VOICE_FIELD (0x210)
#endif

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern volatile int tb_TimerTicks;
extern int d3_CurrentContextIndex;
extern int d3_RainEffect;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_EntityIdField[];
extern char str_empty[];
extern char str_dummy_TUER[];
extern char g_6a2edc[];
extern char g_6a2f08[];
extern char g_6a6b50[];
extern char g_6a6ad0[];
extern char g_6a6ae0[];
extern char g_6a6af4[];
extern char g_6a6afc[];
extern char g_6a6b0c[];
extern char g_6a6b28[];
extern char g_6a6b38[];
extern char g_6a6b48[];

int __cdecl cm_GetCommandStatus(int);
BUILDING_RECORD*__cdecl gm_StartFilteredEntitySearch(int, ...);
int __cdecl gm_CalcWorkMinutesBetween(int *, int *);
void __cdecl gm_AdjustGebaeudeCondition(char *, int);
int __cdecl d3snd_QueueSound(int, int, char *, int, int);
void __cdecl gm_AddTime(char *, int, int, int);
char *__cdecl gm_LookupEntityRecordById(int);
char *__cdecl d3_FindSceneObject(char *, int, int, char *);
void __cdecl d3_TransformPoint(char *, char *, float *);
int __cdecl CompareVector3WithinTolerance(float *, float *, float);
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
#define g_6a2edc ((char*) 0x62418c)
#define g_6a6ad0 ((char*) 0x627a80)
#define g_6a6ae0 ((char*) 0x627a90)
#define g_6a6af4 ((char*) 0x627aa4)
#define g_6a6afc ((char*) 0x627aac)
#define g_6a6b0c ((char*) 0x627abc)
#define g_6a6b28 ((char*) 0x627ad8)
#define g_6a6b38 ((char*) 0x627ae8)
#define g_6a6b48 ((char*) 0x627af8)
#define str_empty ((char*) 0x631090)
#define str_dummy_TUER ((char*) 0x602834)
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

	if ((*(unsigned char *)(action + 0x78) & 2) &&
	    (n = *(int *)(action + 0x84)) != -1) {
		if (!cm_GetCommandStatus(n))
			return;
		*(int *)(action + 0x84) = -1;
	}
	switch (*(int *)(action + 0x70)) {
	case 0:
		e = gm_StartFilteredEntitySearch(1, 1, *(int *)(action + 0xac));
		if (e != 0) {
			if (e->f_5a.u8[0] & 1) {
				*(int *)(action + 0x70) = -1;
				return;
			}
			if (*(unsigned char *)(action + 0xb4) >= 3)
				goto inc_step;
			{
				char names[3][64] = {"dummy_FAHNE", "dummy_RAUCH_0", "dummy_BRAND"};
				float pos[3] = {-243.0f, -90.0f, 190.0f};
				char text[0x400];
				int v10 = d3_CurrentContextIndex;

				if (e->f_61.s32 != 0) {
					d3_SelectSceneContext(0, 1);
					if (*(char *)(action + 0xb4) == 1) {
						r = sb_PrepareVoice(0, g_6a6b48);
						if (r != 0 &&
						    (r = (char *)d3snd_AttachSoundSource((int)r, e->f_61.s32, 0x6b, 2200.0f)) != 0)
							d3snd_PlaySource((int)r, 0, 0, 0);
					} else if (*(char *)(action + 0xb4) == 0) {
						r = sb_PrepareVoice(0, g_6a6b38);
						if (r != 0)
							d3snd_PlayObjectSound((int)r, e->f_61.s32, 0x6b, 2200.0f);
						if (e->slot_index.u16 == gm_LocalPlayerSlot) {
							d3snd_QueueSound(-8, 0, g_6a6b28, 0, 100);
							if (*(char *)(action + 0x104)) {
								io_FormatTextBuffer(text, 0x42d6, e);
								he_MessageBoxQuickjump(
									*(int *)(gm_EntityIdField + (unsigned short)gm_LocalPlayerSlot * 0x21c),
									-1, text, 0, 0x5ed, e->entity_id.s32, -1, 0,
									str_empty);
							}
						}
					}
					r = d3_FindSceneObject((char *)e->f_61.s32, 0x100, 0,
							 &names[(unsigned char)*(unsigned char *)(action + 0xb4)][0]);
					if (r != 0) {
						d3_TransformPoint(r, r + 0x4c, pos);
					} else {
						r = d3_FindSceneObject((char *)e->f_61.s32, 0x100, 0,
								 g_6a2edc);
					}
					if (r != 0) {
						d3_TransformPoint(r, r + 0x4c, pos);
						pos[0] = (float)(gm_RandomMod(0x40) & 0xffff) + pos[0] - 32.0f;
						pos[2] = (float)(gm_RandomMod(0x40) & 0xffff) + pos[2] - 32.0f;
						pos[1] = pos[1] - 20.0;
						m = evt_LoadGfxScript(g_6a6b0c);
						if (m != 0) {
							sprintf(m, g_6a6afc, *(int *)(action + 4),
								*(unsigned char *)(action + 0xb4));
							evt_CallScriptFunction((int)m, 3, (int)pos[0], (int)pos[1],
								     (int)pos[2]);
							*(int *)(m + 0x104) = 0;
						}
					}
				} else if (*(unsigned char *)(action + 0x78) & 2) {
					*(int *)(action + 0x84) = cm_SendSetHE(-1, (char *)action);
					return;
				}
				*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_GameTime;



				*(pos14_7f4c00*) (action + 0x60) = *(pos14_7f4c00*) &gm_GameTime;



				gm_AddTime(action + 0x52, 0, 4, 0);
				d3_SelectSceneContext(v10, 1);
			}
		} else {
inc_step:
			(*(int *)(action + 0x70))++;
		}
		if (e == 0) {
			*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_GameTime;



		}
		if ((*(unsigned char *)(action + 0x78) & 2) &&
		    *(unsigned char *)(action + 0xb4) == 1) {
			i = 0;
			n = (int)gm_FindNearestBuildingByKind((char *) e, 3);
			if (n != 0) {
				h = gm_EntityIdField + 0x180;
				q = (int *)(action + 0xb8);
				do {
					if (*(char *)(h - 0x17c) != 0 &&
					    *(int *)h != 0 &&
					    *(int *)(*(int *)h + 0x2c) == e->entity_id.s32 &&
					    (*(char *)(h - 4) == 0 || *(char *)(h - 4) == 4) &&
					    i < 0x10) {
						m = (char *)*(int *)(h - 0x180);
						*q = (int)m;
						cm_RequestChangePlayerHe((int)m, 0, 0);
						cm_SendCancelCharacterActions(*q);
						ch_StartMovement(*q, *(int *)(n + 1), -1, 0, 1, g_6a6af4);
						cm_RequestPlayAnimation(*q, g_6a6ae0,
							     (gm_RandomMod(2) & 0xffff) + 1);
						i++;
						q++;
					}
					h += 0x21c;
				} while ((int)h < HAUSBRAND_PLAYER_SCAN_END);
			}
		}
		if (*(unsigned char *)(action + 0xb4) >= 3)
			break;
		*(unsigned char *)(action + 0xb4) = *(unsigned char *)(action + 0xb4) + 1;
		return;
	case 1:
		if (!(*(unsigned char *)(action + 0x78) & 2))
			return;
		e = gm_StartFilteredEntitySearch(1, 1, *(int *)(action + 0xac));
		if (*(int *)(action + 0xb0) > 0) {
			if (e != 0) {
				float pos[3];
				float tmp;
				double dtmp;

				f = 1.0f;
				p = (int *)(action + 0x60);
				tmp = (float)gm_CalcWorkMinutesBetween(p, (int *)HAUSBRAND_CURRENT_TIME) * (1.0f / 6.0f);
				n = (int)(tmp + tmp);
				if (d3_RainEffect != 0) {
					dtmp = *(int *)d3_RainEffect * 0.002;
					f = 1.0 + dtmp * 0.7;
				}
				*(int *)(action + 0xb0) =
					(int)((float)*(int *)(action + 0xb0) - n * f);
				gm_AdjustGebaeudeCondition((char *) e, -n);
				if (e->slot_index.u16 == gm_LocalPlayerSlot &&
				    *(unsigned int *)(action + 0xfc) + 0x20d < (unsigned int)tb_TimerTicks) {
					d = e->f_5c.c - n;
					if (d <= 0) {
						d3snd_QueueSound(-8, 0, g_6a6ad0, 2, 100);
						*(int *)(action + 0xfc) = tb_TimerTicks;
					} else if (d <= 0xa) {
						d3snd_QueueSound(-8, 0, g_6a6ad0, 1, 100);
						*(int *)(action + 0xfc) = tb_TimerTicks;
					} else if (d <= 0x19) {
						d3snd_QueueSound(-8, 0, g_6a6ad0, 0, 100);
						*(int *)(action + 0xfc) = tb_TimerTicks;
					}
				}
				*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_GameTime;



				*(pos14_7f4c00*) (action + 0x60) = *(pos14_7f4c00*) &gm_GameTime;



				e = 0;
				gm_AddTime(action + 0x52, 0, 4, 0);
				if (*(unsigned char *)(action + 0xb4) < 3)
					*(int *)(action + 0x70) = 0;
				i = 0;
				p = (int *)(action + 0xb8);
				n = 0x10;
				do {
					if (*p != -1) {
						if (e == 0) {
							e = gm_StartFilteredEntitySearch(1, 1,
										 *(int *)(action + 0xac));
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
									     g_6a6af4);
							} else {
								if (i != 0)
									ch_StartMovement(*p, *(int *)(i + 1), -1, 0, 1,
										     g_6a6af4);
							}
						}
					}
					p++;
				} while (--n);
			}
			if (*(int *)(action + 0xb0) > 0 && e != 0)
				return;
		}
		*(int *)(action + 0x84) = cm_SendSetHE(-1, (char *)action);
		return;
	case 0xfffffffe:
	case 0xffffffff: {
		char buf[0x40];

		e = gm_StartFilteredEntitySearch(1, 1, *(int *)(action + 0xac));
		if ((*(unsigned char *)(action + 0x78) & 2) && e != 0) {
			p = (int *)(action + 0xb8);
			i = 0x10;
			do {
				if (*p != -1) {
					cm_SendCancelCharacterActions(*p);
					ch_StartMovement(*p, e->entity_id.s32, -1, 0, 0, g_6a6af4);
				}
				p++;
			} while (--i);
		}
		for (i = 0; i < 3; i++) {
			sprintf(buf, g_6a6afc, *(int *)(action + 4), i);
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
