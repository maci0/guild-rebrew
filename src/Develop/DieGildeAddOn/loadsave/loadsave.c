extern int gm_NextEntityId;
extern char gm_DynastyInitialAttributeBase[];
#include "loadsave.h"

#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "../../Units/vfs/vfs.h"
#include "../../download_state.h"
#include "../game/entity.h"
#include "Develop/DieGildeAddOn/auxillary/bk_box.h"
#include "Develop/DieGildeAddOn/game/friedhof_logic.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/units_storage.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"

#include <stdlib.h>

#if !defined(REBREW_GOLD)
unsigned short* gm_StartFilteredEntitySearch(int, int, int, ...);
#endif
extern int cm_NextCrimeId;
extern int g_save_info[2];
extern int g_recv_game_buffer;

extern unsigned int gm_LookupEntityRecordById(unsigned int);

#if !defined(REBREW_SERVER)
static const char main_LanguageNames[5][64] = {"GERMAN", "ENGLISH", "FRENCH", "ITALIAN", "SPANISH"};

int main_LanguageId = 65535;
unsigned short ls_SavePreviewPixels[19200];
#endif

int ls_FileVersion = 0x1005a;

#if defined(REBREW_SERVER)
char ls_LegacyTitle[] = "Savegame";
#else
char ls_SaveSlotIndex = 0;
#endif

#if defined(REBREW_SERVER)
/* MSVC's legacy save unit accesses the first equipment dword as a scalar. */
extern int gm_RichterKatholisch;
extern int gm_RichterEvangelisch;
extern int gm_DuelistEquippedItems;
#else
extern char* gm_DuelistEquippedItems[8];
#endif

/* ls_LoadEntities: deserializes the static-entity table from the save stream. Reads the header
 * (2-byte id/count slot reused for the per-record id read, 4-byte header field living in the ctx
 * arg slot, extra fields), then loops `header_field` times reading one entity record (0x21c stride)
 * with version-gated sections.
 *
 * Byte-match note: RELOC 2268/2268. The reference reuses ONE local slot for the initial 2-byte read
 * and the per-iteration id read (hence the single `id` variable), bounds the loop with
 * `header_field`, and allocates header_field to the dead ctx arg slot (sub esp,0xc: 3 frame
 * dwords). */

int amt_fio_LoadAemter(void* stream, int version);

/* The box-buffer pointer is declared by bk_box.h. */

#include <string.h>

#if defined(REBREW_SERVER)
extern unsigned char gm_ActiveTownIndex;
extern int gm_ActiveObjectCount;
extern int gm_ActiveCharacterCount;
extern int cut_ServerNextCutsceneId;
extern char* gm_MarketEntity;
#endif

extern int gm_RandomMod(int n);
extern int gm_AddObjekt(int parent_entity_id, int object_type, int amount);
/* 189 4-byte entries per object type; only the low word of each entry is read. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVER 0x100122e0 */
/* ADDRESS: SERVERDE 0x10011020 */
void InitNewDynastyEntity(int a, void* unused, unsigned short word_arg, void* entity)
{
	int i;
	int j;
	int cursor;
	int off;
	int flags;
	int k;

	(void) unused;

	if (a == 0x15) {
		flags = *(int*) ((char*) entity + 0x1cc);
		flags |= 0x1000;
		*(int*) ((char*) entity + 0x1cc) = flags;
		amt_SetType26OfficeHolder(*(int*) ((char*) entity + 4));
	}
	else {
		flags = *(int*) ((char*) entity + 0x1cc);
		flags |= 0x2000;
		*(int*) ((char*) entity + 0x1cc) = flags;
		amt_SetOfficeType0x27Handle(*(int*) ((char*) entity + 4));
	}
	*(unsigned short*) ((char*) entity + 0xa) = word_arg;
	*(char*) ((char*) entity + 0xc) = 0;
	for (cursor = (int) ((char*) spiel_DiplomacyRecords.gm_EntityRelationMatrix);
		 cursor < (int) ((char*) spiel_DiplomacyRecords.gm_EntityRelationMatrix) + 0x90000;
		 cursor += 0x300) {
		i = 0;
		off = cursor - (int) ((char*) spiel_DiplomacyRecords.gm_EntityRelationMatrix);
		for (; i < 0x300; i++) {
			((char*) spiel_DiplomacyRecords.gm_EntityRelationMatrix)[off + i] =
				(unsigned char) (gm_RandomMod(0x40) - 0x20);
			((char*) spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix)[off + i] = 0;
		}
	}
	*(unsigned short*) ((char*) entity + 0x50) = 0x7fff;
	*(int*) ((char*) entity + 0x7c) = 0;
	*(char*) ((char*) entity + 0x58) = 0;
	for (k = 0; k < 8; k++) {
		((int*) ((char*) entity + 0x5c))[k] = -1;
	}
	*(int*) ((char*) entity + 0x170) = 0;
	*(int*) ((char*) entity + 0x16c) = 0;
	*(float*) ((char*) entity + 0x1c) = 1000.0f;
	*(float*) ((char*) entity + 0x14) = 1.0f;
	*(float*) ((char*) entity + 0x20) = 12.0f;
	*(float*) ((char*) entity + 0x10) = 330.0f;
	*(float*) ((char*) entity + 0x18) = 1000.0f;
	for (j = 0; j < 5; j++) {
		*(char*) ((char*) entity + 0x80 + j) =
			(char) (long) ((float) (gm_RandomMod(0x2a) & 0xffff) + *(float*) &gm_DynastyInitialAttributeBase);
	}
	*(char*) ((char*) entity + 0xd) = 9;
	gm_AddObjekt(
		*(int*) ((char*) entity + 4),
		(unsigned short) ((unsigned int*) ((char*) gm_TownBaseBlock.gm_TownTable +
										   0x54))[(unsigned int) gm_ActiveTownIndex * 189],
		0xf42400
	);
	gm_RandomMod(2);
	*(char*) ((char*) entity + 2) = 3;
}
#else
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"

extern int cut_NextCutsceneId;
extern int g_6f1bcc;
int ls_SaveFiguresAndAnimQueue(void* stream);
int ls_SaveMarketsAndSeasons(void* stream);
int ls_SaveAvatarStatesThunk(void* stream);
int ls_SaveMissionJobs(void* stream);
int ls_SaveCameraBookmarks(void* stream);
int ls_SaveProdSettings(void* stream);

/* ADDRESS: GOLDDETL 0x005072b0 */
/* ADDRESS: GOLDDE 0x00519010 */
/* ADDRESS: GOLD 0x00519040 */
/* ADDRESS: GOLDTL 0x0051dfe0 */
int main_SetLanguageByName(char* s)
{
	char buf[64];
	int i;

	strcpy(buf, s);
	strupr(buf);
	main_LanguageId = 0xffff;
	for (i = 0; i < 5; i++) {
		if (strcmp(main_LanguageNames[i], buf) == 0) {
			main_LanguageId = i;
			return i;
		}
	}
	return 0xffff;
}

/* ADDRESS: GOLDTL 0x0051e070 */
/* ADDRESS: GOLDDETL 0x00507340 */
/* ADDRESS: GOLD 0x005190d0 */
/* ADDRESS: GOLDDE 0x005190a0 */
int main_GetLanguage(void)
{
	return main_LanguageId;
}

/* Each failing step is written as if/else nesting, not a flat run of `if (x == 0) {cleanup; return 0;}`:
 * flat checks let MSVC6 merge the identical CloseVfsStream/ls_RebindSavedSceneRefs tails into one shared block,
 * while the original keeps one inline cleanup per check. The last check carries the success tail in its else. */
/* ADDRESS: GOLDTL 0x0051e080 */
/* ADDRESS: GOLD 0x005190e0 */
/* ADDRESS: GOLDDETL 0x00507350 */
/* ADDRESS: GOLDDE 0x005190b0 */
int ls_SaveGame(char* name, char* slot, int flags)
{
	void* stream;

	stream = vfs_Tfopen(name, "wb", vfs_RootDir);
	if (stream == 0) {
		return 0;
	}
	strcpy(d2_NewGameSlots.ls_CurrentSaveTitle, slot);
	ls_PrepareSavedSceneRefs();
	if (ls_WriteSaveHeader(stream, flags) == 0) {
		goto failure;
	}
	vfs_fwrite((void*) &gm_NextEntityId, 4, 1, stream);
	vfs_fwrite((void*) &he_NextEventSerial, 4, 1, stream);
	vfs_fwrite((void*) &gm_ClockTimestampNow, 0xe, 1, stream);
	vfs_fwrite((void*) &gm_ActiveTownIndex, 1, 1, stream);
	vfs_fwrite(gm_CityEntity + 4, 4, 1, stream);
	vfs_fwrite((void*) &gm_NextNonHumanFamilyId, 4, 1, stream);
	vfs_fwrite((void*) &gm_CurrentHumanFamilyCount, 4, 1, stream);
	vfs_fwrite((void*) &gm_ActiveCharacterCount, 4, 1, stream);
	vfs_fwrite((void*) &g_6f1bcc, 4, 1, stream);
	vfs_fwrite((void*) &ai_NextTurnEntityIndex, 0x18, 1, stream);
	vfs_fwrite((void*) &cut_NextCutsceneId, 4, 1, stream);
	vfs_fwrite((void*) &cm_LastCrimeId, 4, 1, stream);
	if (ls_fio_SaveObjekteINST(stream) == 0) {
		CloseVfsStream(stream);
		ls_RebindSavedSceneRefs();
		return 0;
	}
	else {
		if (ls_WriteBuildingEntityState(stream) == 0) {
			CloseVfsStream(stream);
			ls_RebindSavedSceneRefs();
			return 0;
		}
		else {
			if (ls_SaveDynamicEntities(stream) == 0) {
				CloseVfsStream(stream);
				ls_RebindSavedSceneRefs();
				return 0;
			}
			else {
				if (ls_SaveEntities(stream) == 0) {
					CloseVfsStream(stream);
					ls_RebindSavedSceneRefs();
					return 0;
				}
				else {
					if (ls_SaveMarketsAndSeasons(stream) == 0) {
						CloseVfsStream(stream);
						ls_RebindSavedSceneRefs();
						return 0;
					}
					else {
						if (amt_fio_SaveAemter(stream) == 0) {
							CloseVfsStream(stream);
							ls_RebindSavedSceneRefs();
							return 0;
						}
						else {
							if (gm_SaveSceneSnapshot((int) stream) == 0) {
								CloseVfsStream(stream);
								ls_RebindSavedSceneRefs();
								return 0;
							}
							if (!(flags & 2)) {
								if (ls_SaveCrimeRecords((int) stream) == 0) {
									CloseVfsStream(stream);
									ls_RebindSavedSceneRefs();
									return 0;
								}
								else {
									if (ls_SaveRelationMatrices((int) stream) == 0) {
										CloseVfsStream(stream);
										ls_RebindSavedSceneRefs();
										return 0;
									}
									else {
										if (ls_SaveCityStatsAndCrimeGrid(stream) == 0) {
											CloseVfsStream(stream);
											ls_RebindSavedSceneRefs();
											return 0;
										}
										else {
											if (ls_SaveAvatarStatesThunk(stream) == 0) {
												CloseVfsStream(stream);
												ls_RebindSavedSceneRefs();
												return 0;
											}
											else {
												if (he_SaveEvents(stream) == 0) {
													CloseVfsStream(stream);
													ls_RebindSavedSceneRefs();
													return 0;
												}
												else {
													if (ls_SaveCutscenes((int) stream) == 0) {
														CloseVfsStream(stream);
														ls_RebindSavedSceneRefs();
														return 0;
													}
													else {
														if (ls_SaveHistoryState(stream) == 0) {
															CloseVfsStream(stream);
															ls_RebindSavedSceneRefs();
															return 0;
														}
														else {
															if (ls_SaveNodePools(stream) == 0) {
																CloseVfsStream(stream);
																ls_RebindSavedSceneRefs();
																return 0;
															}
															else {
																if (ls_SaveWeatherAndSlots((int) stream) == 0) {
																	CloseVfsStream(stream);
																	ls_RebindSavedSceneRefs();
																	return 0;
																}
																else {
																	if (ls_SaveFiguresAndAnimQueue(stream) == 0) {
																		CloseVfsStream(stream);
																		ls_RebindSavedSceneRefs();
																		return 0;
																	}
																	else {
																		if (ls_SaveMissionJobs(stream) == 0) {
																			CloseVfsStream(stream);
																			ls_RebindSavedSceneRefs();
																			return 0;
																		}
																		else {
																			if (ls_SaveCameraBookmarks(stream) == 0) {
																				CloseVfsStream(stream);
																				ls_RebindSavedSceneRefs();
																				return 0;
																			}
																			else {
																				if (ls_SaveProdSettings(stream) == 0) {
																					CloseVfsStream(stream);
																					ls_RebindSavedSceneRefs();
																					return 0;
																				}
																				else {
																					if (ls_SaveAlchemyDrawSlots(
																							stream
																						) == 0) {
																						CloseVfsStream(stream);
																						ls_RebindSavedSceneRefs();
																						return 0;
																					}
																					else {
																						if (ls_SaveHighOfficeTargets(
																								stream
																							) == 0) {
																							CloseVfsStream(stream);
																							ls_RebindSavedSceneRefs();
																							return 0;
																						}
																						else {
																							if (ls_SaveRoutes(stream) ==
																								0) {
																								CloseVfsStream(stream);
																								ls_RebindSavedSceneRefs();
																								return 0;
																							}
																							else {
																								CloseVfsStream(stream);
																								ls_RebindSavedSceneRefs();
																								return 1;
																							}
																						}
																					}
																				}
																			}
																		}
																	}
																}
															}
														}
													}
												}
											}
										}
									}
								}
							}
							CloseVfsStream(stream);
							ls_RebindSavedSceneRefs();
							return 1;
						}
					}
				}
			}
		}
	}
failure:
	CloseVfsStream(stream);
	ls_RebindSavedSceneRefs();
	return 0;
}

void gfx_UnpackPixelRgb(unsigned int, char*, char*, char*);
#if !defined(REBREW_GOLDDETL)
int d2_PackColorForPixelFormat(char a, char b, char c);
#endif
int gm_CalcPersonWealth(unsigned short);
int gm_AmountToUnits(int, unsigned char);
int gm_FindRecordById(int);
int gm_SearchTable67(int);
int cut_FindCutsceneById(int);

/* ADDRESS: GOLDTL 0x0051e490 */
/* ADDRESS: GOLD 0x005194f0 */
/* ADDRESS: GOLDDETL 0x00507760 */
/* ADDRESS: GOLDDE 0x005194c0 */
int ls_WriteSaveHeader(void* f, int flags)
{
	char b0;
	char b1;
	char b2;
	char b3;
	int negOne;
	int amount;
	int count;
	char* buf;
	int version;
	char hdr[16] = "SCENARIO";
	char header[0xfc];
	char* base;
	char* q;
	char* p;
	char* s;
	int i;
	int j;
	int no_id;

	b1 = 0;
	b3 = 0;
	b0 = 0;
	b2 = 0;
	no_id = -1;
	negOne = no_id;
	i = 0;
	buf = m_alloc(0xe100, "ls:tmp");
	version = 0x1005a;
	ls_FileVersion = 0x1005a;
	if (vfs_fwrite(&version, 4, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&flags, 1, 1, f) <= 0) {
		goto fail;
	}

	base = gm_TownBaseBlock.gm_TownTable + gm_ActiveTownIndex * 0x2f4;
	p = header + 5;
	q = base;
	do {
		*p = *q;
		p++;
	} while (*q++ != 0);
	*(int*) (header + 0x28) = *(int*) (base + 0x40);
	*(int*) (header + 0x2c) = *(int*) (base + 0x44);
	header[0x30] = base[0x48];
	header[0x31] = gm_PlayerCount;

	if (vfs_fwrite(header + 5, 0x20, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(header + 0x28, 8, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(header + 0x30, 1, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(header + 0x31, 1, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&gm_ClockTimestampNow, 0xe, 1, f) <= 0) {
		goto fail;
	}

	if (gm_LocalPlayerSlot != 0xffff) {
		if (vfs_fwrite(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x30 + gm_LocalPlayerSlot * 0x21c, 0x10, 1, f) <=
			0) {
			goto fail;
		}
		if (vfs_fwrite(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x40 + gm_LocalPlayerSlot * 0x21c, 0x10, 1, f) <=
			0) {
			goto fail;
		}
		if (vfs_fwrite(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0xc + gm_LocalPlayerSlot * 0x21c, 1, 1, f) <=
			0) {
			goto fail;
		}
		if (vfs_fwrite(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x54 + gm_LocalPlayerSlot * 0x21c, 4, 1, f) <=
			0) {
			goto fail;
		}
		if (vfs_fwrite(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x164 + gm_LocalPlayerSlot * 0x21c, 1, 1, f) <=
			0) {
			goto fail;
		}
		if (vfs_fwrite(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x166 + gm_LocalPlayerSlot * 0x21c, 1, 1, f) <=
			0) {
			goto fail;
		}
		if (vfs_fwrite(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0xd + gm_LocalPlayerSlot * 0x21c, 1, 1, f) <=
			0) {
			goto fail;
		}
		amount = gm_AmountToUnits(gm_CalcPersonWealth(gm_LocalPlayerSlot), gm_ActiveTownIndex);
		if (vfs_fwrite(&amount, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x9 + gm_LocalPlayerSlot * 0x21c, 1, 1, f) <=
			0) {
		fail:
			return 0;
		}
	}
	else {
		if (vfs_fwrite(hdr, 0x10, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&b1, 1, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&b3, 1, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&b0, 1, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&amount, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&b2, 1, 1, f) <= 0) {
			return 0;
		}
	}

	if (vfs_fwrite(&ls_SaveSlotIndex, 1, 1, f) <= 0) {
		return 0;
	}

	if (d2_VisitedBuilding != 0) {
		negOne = *(int*) (d2_VisitedBuilding + 1);
	}
	else if (d2_InteriorBuilding != 0) {
		negOne = *(int*) (d2_InteriorBuilding + 1);
	}
	else {
		negOne = no_id;
	}
	vfs_fwrite(&negOne, 4, 1, f);

	if (sv_SelectedBuilding != 0) {
		negOne = *(int*) (sv_SelectedBuilding + 2);
	}
	else {
		negOne = no_id;
	}
	vfs_fwrite(&negOne, 4, 1, f);

	q = loadsave_Storage.ls_NetSavePeerChecksums + 4;
	while ((int) q < (int) (loadsave_Storage.ls_NetSavePeerChecksums + 0x44)) {
		vfs_fwrite(q, 4, 1, f);
		q += 8;
	}

	count = 0x78;
	do {
		p = buf + i * 3 + 1;
		j = 0xa0;
		do {
			gfx_UnpackPixelRgb(ls_SavePreviewPixels[i], p - 1, p, p + 1);
			i++;
			p += 3;
			j--;
		} while (j != 0);
		count--;
	} while (count != 0);

	if (vfs_fwrite(buf, 0xe100, 1, f) <= 0) {
		return 0;
	}
	if (buf != 0) {
		m_FreeTracked(buf);
	}
	vfs_fwrite(&gm_DifficultyLevel, 4, 1, f);
	vfs_fwrite(d2_NewGameSlots.ls_CurrentSaveTitle, 0x60, 1, f);
	return 1;
}

#if defined(REBREW_GOLD)
#define SCENE_OBJECT_ENTITY_ID 0x200
#else
#define SCENE_OBJECT_ENTITY_ID 0x204
#endif

#include "Develop/DieGildeAddOn/command/command_status_queue.h"

void d3_SelectSceneContext(int, int);

/* The scene objects and the command results name their records by id while the
 * savegame is written. */
/* ADDRESS: GOLDTL 0x0051e9d0 */
/* ADDRESS: GOLD 0x00519a30 */
/* ADDRESS: GOLDDETL 0x00507ca0 */
/* ADDRESS: GOLDDE 0x00519a00 */
void ls_PrepareSavedSceneRefs(void)
{
	int savedContextIndex;
	int buildingIndex;
	int referenceIndex;

	savedContextIndex = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (buildingIndex = 0; buildingIndex < 0x100; buildingIndex++) {
		if (((char*) spiel_BuildingStateData.lpGebaeudeINST)[buildingIndex * 0xa9] != 0 &&
			*(char**) (((char*) spiel_BuildingStateData.lpGebaeudeINST) + buildingIndex * 0xa9 + 0x61) != 0) {
			*(int*) (*(char**) (((char*) spiel_BuildingStateData.lpGebaeudeINST) + buildingIndex * 0xa9 + 0x61) +
					 SCENE_OBJECT_ENTITY_ID) =
				*(int*) (((char*) spiel_BuildingStateData.lpGebaeudeINST) + buildingIndex * 0xa9 + 1);
		}
	}
	d3_SelectSceneContext(savedContextIndex, 1);
	for (referenceIndex = 0; referenceIndex < 0x8000; referenceIndex++) {
		if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result != 0) {
			if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].f1 == 1) {
				command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result =
					*(int*) (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result + 4);
			}
			if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].f1 == 3) {
				command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result =
					*(int*) (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result + 2);
			}
			if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].f1 == 2) {
				command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result =
					*(int*) (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result + 1);
			}
			if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].f1 == 9) {
				command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result =
					*(int*) command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result;
			}
		}
	}
}

/* Turns the ids back into pointers after the savegame was written. */
/* ADDRESS: GOLDTL 0x0051ea70 */
/* ADDRESS: GOLD 0x00519ad0 */
/* ADDRESS: GOLDDETL 0x00507d40 */
/* ADDRESS: GOLDDE 0x00519aa0 */
void ls_RebindSavedSceneRefs(void)
{
	int savedContextIndex;
	int buildingIndex;
	int referenceIndex;
	char* buildingRecord;

	savedContextIndex = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (buildingIndex = 0; buildingIndex < 0x100; buildingIndex++) {
		buildingRecord = ((char*) spiel_BuildingStateData.lpGebaeudeINST) + buildingIndex * 0xa9;
		if (*buildingRecord != 0 && ((BUILDING_RECORD*) buildingRecord)->scene_object.p != 0) {
			*(char**) (((BUILDING_RECORD*) buildingRecord)->scene_object.p + SCENE_OBJECT_ENTITY_ID) = buildingRecord;
		}
	}
	d3_SelectSceneContext(savedContextIndex, 1);
	for (referenceIndex = 0; referenceIndex < 0x8000; referenceIndex++) {
		if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result != 0) {
			if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].f1 == 1) {
				command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result =
					gm_LookupEntityRecordById(command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result);
			}
			if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].f1 == 3) {
				command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result =
					gm_FindRecordById(command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result);
			}
			if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].f1 == 2) {
				command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result =
					gm_SearchTable67(command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result);
			}
			if (command_StatusBlock.cm_CommandStatusQueue[referenceIndex].f1 == 9) {
				command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result =
					cut_FindCutsceneById(command_StatusBlock.cm_CommandStatusQueue[referenceIndex].result);
			}
		}
	}
}

void d3_SaveScene(int, int);

/* ADDRESS: GOLDTL 0x0051eb20 */
/* ADDRESS: GOLD 0x00519b80 */
/* ADDRESS: GOLDDETL 0x00507df0 */
/* ADDRESS: GOLDDE 0x00519b50 */
int gm_SaveSceneSnapshot(int a)
{
	int save;
	int i;
	char* e;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 0x100; i++) {
		if (((char*) spiel_BuildingStateData.lpGebaeudeINST)[i * 0xa9] != 0 &&
			*(char**) (((char*) spiel_BuildingStateData.lpGebaeudeINST) + i * 0xa9 + 0x61) != 0) {
			*(int*) (*(char**) (((char*) spiel_BuildingStateData.lpGebaeudeINST) + i * 0xa9 + 0x61) +
					 SCENE_OBJECT_ENTITY_ID) =
				*(int*) (((char*) spiel_BuildingStateData.lpGebaeudeINST) + i * 0xa9 + 1);
		}
	}
	d3_SaveScene(0, a);
	for (i = 0; i < 0x100; i++) {
		e = ((char*) spiel_BuildingStateData.lpGebaeudeINST) + i * 0xa9;
		if (*e != 0 && ((BUILDING_RECORD*) e)->scene_object.p != 0) {
			*(char**) (((BUILDING_RECORD*) e)->scene_object.p + SCENE_OBJECT_ENTITY_ID) = e;
		}
	}
	d3_SelectSceneContext(save, 1);
	return 1;
}
#endif

/* Savegame writers. Each writes what the matching loader reads back. The server
 * compiles the ones below but never calls them, so /OPT:REF discards them.
 * vfs_fwrite returns an unsigned count; 0 means failure. */

/* ADDRESS: GOLDTL 0x0051ebc0 */
/* ADDRESS: GOLD 0x00519c20 */
/* ADDRESS: GOLDDETL 0x00507e90 */
/* ADDRESS: GOLDDE 0x00519bf0 */
int ls_fio_SaveObjekteINST(void* file)
{
	int count;
	int i;
	unsigned char* rec;

	count = 0;
	for (i = 0; i < 0x5008; i++) {
		if (*(short*) ((unsigned char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43) != 0) {
			count++;
		}
	}
	if (vfs_fwrite(&count, 4, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 0x5008; i++) {
		rec = (unsigned char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43;
		if (*(short*) rec != 0) {
			if (vfs_fwrite(rec, 2, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 2, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 6, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 0xa, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 0xe, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 0x12, 1, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(rec + 0x13, 1, 1, file) <= 0) {
				return 0;
			}
			rec += 0x1c;
			if (vfs_fwrite(rec, 0x1f, 1, file) <= 0) {
				return 0;
			}
		}
	}
	return 1;
}

int ahm_fio_SaveAhmInfo(void* file, char* obj);

/* Writes the building table that the building loaders read back, the plant map,
 * graveyard and alchemist records of special buildings, then the building-site
 * boxes. Reallocates the box buffer to its own size before writing it. */
/* ADDRESS: GOLDTL 0x0051ecf0 */
/* ADDRESS: GOLD 0x00519d50 */
/* ADDRESS: GOLDDETL 0x00507fc0 */
/* ADDRESS: GOLDDE 0x00519d20 */
int ls_WriteBuildingEntityState(char* file)
{
	int count;
	int i;
	char* esi;
	int j;

	count = 0;
	for (i = 0; i < 0x100; i++) {
		if (spiel_BuildingStateData.lpGebaeudeINST[i * 0xa9] != 0) {
			count++;
		}
	}
	if (vfs_fwrite(&count, 4, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 0x100; i++) {
		esi = (char*) (spiel_BuildingStateData.lpGebaeudeINST + i * 0xa9);
		if (esi[0] == 0) {
			continue;
		}
		if (vfs_fwrite(esi, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x01, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x05, 0x20, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x25, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x27, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x29, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x2b, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x2f, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x34, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x35, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x39, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x3d, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x41, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x45, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x49, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x4d, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x51, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x55, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x5a, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(esi + 0x5c, 1, 1, file) <= 0) {
			return 0;
		}
		if (esi[0] == 0x1e) {
			for (j = 0; j < 0x40; j++) {
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18), 4, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 4), 4, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 8), 1, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 9), 1, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 0xa), 2, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 0x10), 4, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 0xc), 1, 1, file) <= 0) {
					return 0;
				}
				if (vfs_fwrite((void*) (*(int*) (esi + 0x71) + j * 0x18 + 0xd), 1, 1, file) <= 0) {
					return 0;
				}
			}
		}
		else if (esi[0] == 0x48 || esi[0] == 0x49 || esi[0] == 0x4a) {
			if (gv_SaveGraveyardField(file, (unsigned char*) esi) == 0) {
				return 0;
			}
		}
		else if (esi[0] == 0x4b || esi[0] == 0x4c || esi[0] == 0x4d) {
			if (ahm_fio_SaveAhmInfo(file, esi) == 0) {
				return 0;
			}
		}
		else {
			if (vfs_fwrite(esi + 0x65, 0x30, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(esi + 0x99, 0x10, 1, file) <= 0) {
			return 0;
		}
	}
	if (vfs_fwrite(&g_aux_entity_count, 4, 1, file) <= 0) {
		return 0;
	}
	gm_AuxEntityBuffer = realloc((void*) gm_AuxEntityBuffer, g_aux_entity_count * 0x60);
	for (i = 0; i < g_aux_entity_count; i++) {
		if (vfs_fwrite((void*) ((char*) gm_AuxEntityBuffer + i * 0x60), 0x40, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((char*) gm_AuxEntityBuffer + i * 0x60 + 0x40), 0x10, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((char*) gm_AuxEntityBuffer + i * 0x60 + 0x50), 0x10, 1, file) <= 0) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x0051f170 */
/* ADDRESS: GOLD 0x0051a1d0 */
/* ADDRESS: GOLDDETL 0x00508440 */
/* ADDRESS: GOLDDE 0x0051a1a0 */
int ls_SaveDynamicEntities(void* f)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0, 2, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x2, 0x10, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x14, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x28, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x1c, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x20, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x2c, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x30, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x34, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x38, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x40, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x44, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x48, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x4c, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x50, 4, 1, f) <= 0) {
			return 0;
		}
		if (ls_FileVersion >= 0x10014) {
			if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x54, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x58, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x5c, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x3c, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x64, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x68, 4, 1, f) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x6c, 4, 1, f) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x60, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x74, 0x11, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x88, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x8c, 0x10, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x9c, 0xc, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0xa8, 4, 1, f) <= 0) {
			return 0;
		}
		if (vfs_fwrite((char*) spiel_ActorSlots.g_entity_base + i * 0xac + 0x70, 4, 1, f) <= 0) {
			return 0;
		}
	}
	return 1;
}

/* Client-only (TL 0x51f480, discarded): writes the player slots that ls_LoadEntities reads back,
 * after the slot count and the ids of the records the header pointers name (-1 for none). Two
 * fields follow the server's loader, not the client's: the client writes its local player slot
 * (0x774970) first, which the server reads into a local because it has no such variable; and the
 * client writes the fields at slot + 0x54 and + 0x18c less 0x59a and 0x639, which its loader adds
 * back and the server's does not. */
/* ADDRESS: GOLD 0x0051a4e0 */
/* ADDRESS: GOLDTL 0x0051f480 */
/* ADDRESS: GOLDDETL 0x00508750 */
/* ADDRESS: GOLDDE 0x0051a4b0 */
int ls_SaveEntities(void* s)
{
#if defined(REBREW_SERVER)
	char* slot;
#else
	register char* slot;
#endif
	int i;
	int count;
	struct {
		int none, tmp, id;
	} ids;

	ids.none = -1;
#if defined(REBREW_SERVER)
	if (vfs_fwrite(&ids.none, 2, 1, s) <= 0) {
		return 0;
	}
#else
	if (vfs_fwrite(&gm_LocalPlayerSlot, 2, 1, s) <= 0) {
		return 0;
	}
#endif
	count = 0;
	for (slot = (char*) spiel_ActorSlots.gm_EntitySlotTable;
		 (int) slot < (int) spiel_ActorSlots.gm_EntitySlotTable + 0x65400;
		 slot += 0x21c) {
		if (*(unsigned short*) slot != 0xffff) {
			count++;
		}
	}
	if (vfs_fwrite(&count, 4, 1, s) <= 0) {
		return 0;
	}
#if defined(REBREW_SERVER)
	if (vfs_fwrite(gm_RichterKatholisch ? (char*) gm_RichterKatholisch + 4 : (char*) &ids.none, 4, 1, s) <= 0) {
		return 0;
	}
	if (vfs_fwrite(gm_RichterEvangelisch ? (char*) gm_RichterEvangelisch + 4 : (char*) &ids.none, 4, 1, s) <= 0) {
		return 0;
	}
	for (i = 0; i < 8; i++) {
		ids.id = -1;
		if (vfs_fwrite(
				(&gm_DuelistEquippedItems)[i] ? (char*) (&gm_DuelistEquippedItems)[i] + 4 : (char*) &ids.id,
				4,
				1,
				s
			) <= 0) {
			return 0;
		}
	}
	for (slot = (char*) spiel_ActorSlots.gm_EntitySlotTable;
		 (int) slot < (int) spiel_ActorSlots.gm_EntitySlotTable + 0x65400;
		 slot += 0x21c) {
#else
	if (gm_RichterKatholisch) {
		if (vfs_fwrite(gm_RichterKatholisch + 4, 4, 1, s) <= 0) {
			return 0;
		}
	}
	else {
		if (vfs_fwrite((char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
	}
	if (gm_RichterEvangelisch) {
		if (vfs_fwrite(gm_RichterEvangelisch + 4, 4, 1, s) <= 0) {
			return 0;
		}
	}
	else {
		if (vfs_fwrite((char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
	}
	slot = (char*) &gm_DuelistEquippedItems;
	while ((int) slot < (int) &gm_DuelistEquippedItems + 0x20) {
		ids.id = -1;
		if (*(char**) slot) {
			if (vfs_fwrite(*(char**) slot + 4, 4, 1, s) <= 0) {
				return 0;
			}
		}
		else {
			if (vfs_fwrite((char*) &ids.id, 4, 1, s) <= 0) {
				return 0;
			}
		}
		slot += 4;
	}
	for (i = 0; i < 0x300; i++) {
		slot = (char*) spiel_ActorSlots.gm_EntitySlotTable + i * 0x21c;
#endif
		if (*(unsigned short*) slot == 0xffff) {
			continue;
		}
		if (vfs_fwrite(slot, 2, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x20c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 2, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 4, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 8, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 9, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0xa, 2, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0xc, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0xd, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x10, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x14, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x18, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x20, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x24, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x28, 2, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x2c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x30, 0x10, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x40, 0x10, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x50, 2, 1, s) <= 0) {
			return 0;
		}
#if defined(REBREW_SERVER)
		if (vfs_fwrite(slot + 0x54, 4, 1, s) <= 0) {
			return 0;
		}
#else
		count = *(int*) (slot + 0x54) - 0x59a;
		if (vfs_fwrite(&count, 4, 1, s) <= 0) {
			return 0;
		}
#endif
		if (vfs_fwrite(slot + 0x58, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x5c, 0x20, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x7c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x80, 5, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x88, 0xa8, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x164, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x165, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x166, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x167, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x168, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x169, 1, 1, s) <= 0) {
			return 0;
		}
#if defined(REBREW_SERVER)
		ids.none = -1;
		if (vfs_fwrite(*(char**) (slot + 0x16c) ? *(char**) (slot + 0x16c) + 1 : (char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
		ids.none = -1;
		if (vfs_fwrite(*(char**) (slot + 0x170) ? *(char**) (slot + 0x170) + 1 : (char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x174, 4, 1, s) <= 0) {
			return 0;
		}
		ids.none = -1;
		if (vfs_fwrite(*(char**) (slot + 0x17c) ? *(char**) (slot + 0x17c) + 4 : (char*) &ids.none, 4, 1, s) <= 0) {
			return 0;
		}
#else
		if (*(char**) (slot + 0x16c)) {
			if (vfs_fwrite(*(char**) (slot + 0x16c) + 1, 4, 1, s) <= 0) {
				return 0;
			}
		}
		else {
			ids.id = -1;
			if (vfs_fwrite((char*) &ids.id, 4, 1, s) <= 0) {
				return 0;
			}
		}
		if (*(char**) (slot + 0x170)) {
			if (vfs_fwrite(*(char**) (slot + 0x170) + 1, 4, 1, s) <= 0) {
				return 0;
			}
		}
		else {
			ids.id = -1;
			if (vfs_fwrite((char*) &ids.id, 4, 1, s) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(slot + 0x174, 4, 1, s) <= 0) {
			return 0;
		}
		if (*(char**) (slot + 0x17c)) {
			if (vfs_fwrite(*(char**) (slot + 0x17c) + 4, 4, 1, s) <= 0) {
				return 0;
			}
		}
		else {
			ids.id = -1;
			if (vfs_fwrite((char*) &ids.id, 4, 1, s) <= 0) {
				return 0;
			}
		}
#endif
		if (vfs_fwrite(slot + 0x180, 1, 1, s) <= 0) {
			return 0;
		}
#if defined(REBREW_SERVER)
		if (vfs_fwrite(slot + 0x18c, 4, 1, s) <= 0) {
			return 0;
		}
#else
		count = *(int*) (slot + 0x18c) - 0x639;
		if (vfs_fwrite(&count, 4, 1, s) <= 0) {
			return 0;
		}
#endif
		if (vfs_fwrite(slot + 0x190, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x194, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x198, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x19c, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1a0, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1a4, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1a8, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1ac, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1b0, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1b1, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1b4, 0x10, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1c8, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1cc, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1d0, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1d4, 0x10, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1e4, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1e8, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1ec, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1f0, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x1c5, 1, 1, s) <= 0) {
			return 0;
		}
#if defined(REBREW_SERVER)
		ids.id = *(int**) (slot + 0x184) ? **(int**) (slot + 0x184) : -1;
		if (vfs_fwrite(&ids.id, 4, 1, s) <= 0) {
#else
		ids.tmp = *(int**) (slot + 0x184) ? **(int**) (slot + 0x184) : -1;
		if (vfs_fwrite(&ids.tmp, 4, 1, s) <= 0) {
#endif
			return 0;
		}
		if (vfs_fwrite(slot + 0x1f4, 0x18, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x210, 4, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x214, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x215, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x216, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + 0x217, 1, 1, s) <= 0) {
			return 0;
		}
		if (vfs_fwrite(slot + ENTITY_METHOD_ELIGIBILITY_OFFSET, 1, 1, s) <= 0) {
			return 0;
		}
	}
	return 1;
}

#if !defined(REBREW_SERVER)
typedef char slot_size_must_be_404[(sizeof(CH_QUEUE_SLOT) == 0x194) ? 1 : -1];

/* ADDRESS: GOLDTL 0x0051fd00 */
/* ADDRESS: GOLD 0x0051ad60 */
/* ADDRESS: GOLDDETL 0x00508fd0 */
/* ADDRESS: GOLDDE 0x0051ad30 */
unsigned int ch_GetQueueEntryIndex(unsigned int action)
{
	unsigned int idx;

	if (action != 0) {
		idx = (action - (unsigned int) ch_ActionQueuePool) / 0x194u;
	}
	else {
		idx = 0xffffffffu;
	}
	return idx;
}

/* ADDRESS: GOLDTL 0x0051fd30 */
/* ADDRESS: GOLD 0x0051ad90 */
/* ADDRESS: GOLDDETL 0x00509000 */
/* ADDRESS: GOLDDE 0x0051ad60 */
CH_QUEUE_SLOT* ch_GetQueueEntryByIndex(int index)
{
	if (index == -1) {
		return 0;
	}
	return &((CH_QUEUE_SLOT*) ch_ActionQueuePool)[index];
}

#endif

#if !defined(REBREW_SERVER) || defined(REBREW_SERVERDE)
/* SIZE 0x3d6 */
typedef struct {
	char pad0[0x3d5];
	unsigned char hidden;
} Model;

/* SIZE 0x219 */
typedef struct {
	char pad0[0x4c];
	char position[0x10];
	char pad5c[0x28];
	char rotation[0xc];
	char pad90[0x188];
	unsigned char state;
} Body;

/* SIZE 0x6c */
typedef struct Link {
	char pad0[0x68];
	char* name;
} Link;

/* SIZE 0x228 */
typedef struct {
	int id;
	char pad4[4];
	char name[0x20];
	char pad28[4];
	int scene_building_id;
	int scene_object_entity_id;
	Body* body;
	char position[0x10];
	char rotation[0xc];
	char pad54[0x10];
	char* title;
	char pad68[8];
	Link* home;
	Link* work;
	char pad78[0x10];
	Model* model;
	unsigned short flags;
	char pad8e[0x9e];
	int linked_entity_id;
	char character_resource_component[0x40];
	char character_resource_prefix[0x30];
	char pad1a0[8];
	char body_attachment_name[0x40];
	char looping_animation_name[0x40];
} Figure;

/* ADDRESS: GOLDTL 0x0051fd50 */
/* ADDRESS: GOLD 0x0051adb0 */
/* ADDRESS: GOLDDETL 0x00509020 */
/* ADDRESS: GOLDDE 0x0051ad80 */
int vfs_WriteFigure(Figure* figure, int linked_entity_id, void* stream)
{
	float fallback[7];

	if (vfs_fwrite(figure, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(figure->name, 0x20, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&figure->scene_building_id, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&figure->scene_object_entity_id, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&figure->flags, 2, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(figure->character_resource_prefix, 0x30, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(figure->character_resource_component, 0x40, 1, stream) <= 0) {
		return 0;
	}
	if (figure->model != 0 && figure->model->hidden == 0) {
		if (vfs_fwrite(figure->body->position, 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(figure->body->rotation, 0xc, 1, stream) <= 0) {
			return 0;
		}
	}
	else {
		fallback[0] = 0.0f;
		fallback[1] = 0.0f;
		fallback[2] = 0.0f;
		fallback[3] = 0.0f;
		fallback[4] = 0.0f;
		fallback[5] = 0.0f;
		fallback[6] = 0.0f;
		if (vfs_fwrite(fallback, 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(fallback + 3, 0xc, 1, stream) <= 0) {
			return 0;
		}
	}
	if (vfs_fwrite(&figure->body->state, 1, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&linked_entity_id, 4, 1, stream) <= 0) {
		return 0;
	}
	if (figure->title != 0) {
		if (vfs_fwrite(figure->title, 0x40, 1, stream) <= 0) {
			return 0;
		}
	}
	else {
		char empty[0x40] = "";

		if (vfs_fwrite(empty, 0x40, 1, stream) <= 0) {
			return 0;
		}
	}
	if (figure->work != 0 && figure->work != figure->home && figure->work->name != 0) {
		if (vfs_fwrite(figure->work->name, 1, 0x40, stream) != 0x40) {
			return 0;
		}
	}
	else {
		char none[0x40] = "";

		if (vfs_fwrite(none, 1, 0x40, stream) != 0x40) {
			return 0;
		}
	}
	return 1;
}
#endif

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/object_prototype.h"

int m_is_tracked(void* object);

/* Entity field that holds the figure of an entity. */
#define ENTITY_FIGURE ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x184)

/* ADDRESS: GOLDTL 0x0051ffc0 */
/* ADDRESS: GOLD 0x0051b020 */
/* ADDRESS: GOLDDETL 0x00509290 */
/* ADDRESS: GOLDDE 0x0051aff0 */
int ls_SaveFiguresAndAnimQueue(void* handle)
{
	CH_QUEUE_SLOT rec;
	int count;
	char flag;
	char* src;
	char* object;
	int i;
	int n;
	int idx;

	count = 0;
	for (i = 0; i < 0x300; i++) {
		if (*(int*) (ENTITY_FIGURE + i * 0x21c) != 0) {
			count++;
		}
	}
	if (vfs_fwrite(&count, 4, 1, handle) <= 0) {
		return 0;
	}
	for (i = ENTITY_FIGURE; i < ENTITY_FIGURE + 0x300 * 0x21c; i += 0x21c) {
		n = *(int*) i;
		if (n != 0 && !vfs_WriteFigure((Figure*) n, *(int*) (i - 0x180), handle)) {
			return 0;
		}
	}
	count = 0;
	for (i = 0; i < 0x5008; i++) {
		idx = *(unsigned short*) ((char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43);
		if (*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[idx])) == 0x1d) {
			count += 1;
		}
	}
	if (vfs_fwrite(&count, 4, 1, handle) <= 0) {
		return 0;
	}
	for (i = 0; i < 0x5008; i++) {
		src = (char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43;
		idx = *(unsigned short*) src;
		if (*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[idx])) == 0x1d) {
			n = *(int*) (src + 0x3b);
			if (vfs_WriteFigure((Figure*) n, *(int*) (src + 2), handle) == 0) {
				return 0;
			}
		}
	}
	for (i = 0; i < 0x7d0; i++) {
		src = ch_ActionQueuePool + i * 0x194;
		if (src[9] != 0) {
			*(int*) (src + 0x14) = *(int*) *(int*) (src + 0x14);
			*(int*) (src + 0x24) = ch_GetQueueEntryIndex(*(int*) (src + 0x24));
			*(int*) (src + 0x28) = ch_GetQueueEntryIndex(*(int*) (src + 0x28));
		}
		else {
			memset(src, 0, 0x194);
		}
	}
	for (i = 0; i < 0x7d0; i++) {
		flag = 0;
		memset(&rec, 0, 0x194);
		src = ch_ActionQueuePool + i * 0x194;
		idx = *(int*) (src + 0x14);
		if (idx >= 0 && idx < 0x300) {
			object = *(char**) ((char*) ch_Storage.ch_CharacterSlots + idx * 4);
			if (!m_is_tracked(object)) {
#ifdef NOASM
				{
					__declspec(dllimport) void __stdcall DebugBreak(void);

					DebugBreak();
				}
#else
				/* Debugger breakpoint on a failed pointer check; no registers used. Asm
				 * because MSVC 6 has no breakpoint intrinsic. */
				/* clang-format off */
				__asm {
					int 3 ; breakpoint trap
				}
				/* clang-format on */
#endif
			}
			if (object != 0 && *(int*) (*(char**) (object + 0x34) + SCENE_OBJECT_ENTITY_ID) != 0) {
				flag = src[9];
				memcpy(&rec, src, 0x194);
				if (vfs_fwrite(&flag, 1, 1, handle) <= 0) {
					return 0;
				}
			}
			else if (vfs_fwrite(&flag, 1, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0xc, 4, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x14, 4, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x30, 0x20, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x50, 0x20, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0xf0, 0xa0, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x190, 1, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x24, 4, 1, handle) <= 0) {
				return 0;
			}
			if (vfs_fwrite((char*) &rec + 0x28, 4, 1, handle) <= 0) {
				return 0;
			}
		}
	}
	for (i = 0; i < 0x7d0; i++) {
		src = ch_ActionQueuePool + i * 0x194;
		if (src[9] != 0) {
			*(int*) (src + 0x14) = *(int*) ((char*) ch_Storage.ch_CharacterSlots + *(int*) (src + 0x14) * 4);
			*(int*) (src + 0x24) = (int) ch_GetQueueEntryByIndex(*(int*) (src + 0x24));
			*(int*) (src + 0x28) = (int) ch_GetQueueEntryByIndex(*(int*) (src + 0x28));
		}
	}
	return 1;
}
#endif

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/season_slots.h"
#endif

/* Writes the five market tables and four town records that ls_LoadTownData
 * reads back, always with 0x55 entries per table. */
/* ADDRESS: GOLDTL 0x00520310 */
/* ADDRESS: GOLD 0x0051b370 */
/* ADDRESS: GOLDDETL 0x005095e0 */
/* ADDRESS: GOLDDE 0x0051b340 */
int ls_SaveMarketsAndSeasons(void* file)
{
	typedef struct {
		short objekt_id; /* 0x00 */
		short pad02;
		int active; /* 0x04 */
		int a08;    /* 0x08 */
		int a0c;    /* 0x0c */
		char pad10[0x10];
		int basis;        /* 0x20 */
		int price_factor; /* 0x24 */
		char pad28[4];
		int remainder;         /* 0x2c */
		int supply_stock;      /* 0x30 */
		int production_supply; /* 0x34 */
		int price;             /* 0x38 */
		short target_id;       /* 0x3c */
		char pad3e[0x42];
	} TOWN_REC; /* 0x80 */

	typedef struct {
		int header_words[4]; /* 0x00 */
		TOWN_REC rec[0x55];  /* 0x10 */
	} TOWN;                  /* 0x2a90 */

	typedef struct {
		char name[0x20]; /* 0x000 */
		char pad20[0x20];
		char map_coordinates[8]; /* 0x040 */
		char max_players;        /* 0x048 */
		char pad49[3];
		int history_start_year;     /* 0x04c */
		int history_end_year;       /* 0x050 */
		short currency_object_type; /* 0x054 */
		short pad56;
		char a58[8];      /* 0x058 */
		char country_id;  /* 0x060 */
		char language_id; /* 0x061 */
		char pad62[2];
		char population_by_year[10][8]; /* 0x064 */
		char splendor_by_year[10][8];   /* 0x0b4 */
		char a104;                      /* 0x104 */
		char a105;                      /* 0x105 */
		char pad106[2];
		int seasonal_rain_chance[4]; /* 0x108 */
		int seasonal_snow_chance[4]; /* 0x118 */
		int freeze_chance;           /* 0x128 */
		char privileges[0xb];        /* 0x12c */
		char a137;                   /* 0x137 */
		char a138[7];                /* 0x138 */
		char a13f;                   /* 0x13f */
		char a140;                   /* 0x140 */
		char a141;                   /* 0x141 */
		char a142;                   /* 0x142 */
		char pad143;
		char outlying_area_records[8][0x12]; /* 0x144 */
		int a1d4;                            /* 0x1d4 */
		int a1d8;                            /* 0x1d8 */
		char law_settings[0xd0];             /* 0x1dc */
		char pad2ac[0x40];
		char map_offset[8]; /* 0x2ec */
	} City;                 /* 0x2f4 */
	int record_count_or_table_index;
	int entry_index;
	TOWN* town;
	TOWN_REC* rec;
	City* city;

	record_count_or_table_index = 0x55;
	if (vfs_fwrite(&record_count_or_table_index, 4, 1, file) <= 0) {
		return 0;
	}
	for (record_count_or_table_index = 0; record_count_or_table_index < 5; record_count_or_table_index++) {
#if defined(REBREW_SERVER)
		town = &((TOWN*) spiel_MarketCoreArea.gm_SeasonTable)[record_count_or_table_index];
#else
		town = &((TOWN*) spiel_MarketCoreArea.gm_SeasonTable)[record_count_or_table_index];
#endif
		if (vfs_fwrite(&town->header_words[0], 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&town->header_words[1], 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&town->header_words[2], 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&town->header_words[3], 4, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 0x55; entry_index++) {
			rec = &town->rec[entry_index];
			if (vfs_fwrite(&rec->objekt_id, 2, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->active, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->a08, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->a0c, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->basis, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->price_factor, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->supply_stock, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->production_supply, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->price, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->target_id, 2, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&rec->remainder, 4, 1, file) <= 0) {
				return 0;
			}
		}
	}
	for (record_count_or_table_index = 0; record_count_or_table_index < 4; record_count_or_table_index++) {
#if defined(REBREW_SERVER)
		city = &((City*) gm_TownBaseBlock.gm_TownTable)[record_count_or_table_index];
#else
		city = &((City*) gm_TownBaseBlock.gm_TownTable)[record_count_or_table_index];
#endif
		if (vfs_fwrite(city->name, 0x20, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(city->map_coordinates, 8, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->max_players, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->history_start_year, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->history_end_year, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->currency_object_type, 2, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(city->a58, 8, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->country_id, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->language_id, 1, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 10; entry_index++) {
			if (vfs_fwrite(city->population_by_year[entry_index], 8, 1, file) <= 0) {
				return 0;
			}
		}
		for (entry_index = 0; entry_index < 10; entry_index++) {
			if (vfs_fwrite(city->splendor_by_year[entry_index], 8, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->a104, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a105, 1, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 4; entry_index++) {
			if (vfs_fwrite(&city->seasonal_rain_chance[entry_index], 4, 1, file) <= 0) {
				return 0;
			}
		}
		for (entry_index = 0; entry_index < 4; entry_index++) {
			if (vfs_fwrite(&city->seasonal_snow_chance[entry_index], 4, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->freeze_chance, 4, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 0xb; entry_index++) {
			if (vfs_fwrite(&city->privileges[entry_index], 1, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->a137, 1, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 7; entry_index++) {
			if (vfs_fwrite(&city->a138[entry_index], 1, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->a13f, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a140, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a141, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a142, 1, 1, file) <= 0) {
			return 0;
		}
		for (entry_index = 0; entry_index < 8; entry_index++) {
			if (vfs_fwrite(city->outlying_area_records[entry_index], 0x12, 1, file) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&city->a1d4, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&city->a1d8, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(city->law_settings, 0xd0, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(city->map_offset, 8, 1, file) <= 0) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00520860 */
/* ADDRESS: GOLD 0x0051b8c0 */
/* ADDRESS: GOLDDETL 0x00509b30 */
/* ADDRESS: GOLDDE 0x0051b890 */
int ls_SaveRelationMatrices(int stream)
{
	int column;
	int row;

	for (row = 0; row < 0x300; row++) {
		for (column = 0; column < 0x300; column++) {
			if (vfs_fwrite(
					&((char*) spiel_DiplomacyRecords.gm_EntityRelationMatrix)[row * 0x300 + column],
					1,
					1,
					(char*) stream
				) <= 0) {
				return 0;
			}
		}
	}
	for (row = 0; row < 0x300; row++) {
		for (column = 0; column < 0x300; column++) {
			if (vfs_fwrite(
					&((char*) spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix)[row * 0x300 + column],
					1,
					1,
					(char*) stream
				) <= 0) {
				return 0;
			}
		}
	}
	return 1;
}

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/game/crime_grid_fields.h"

extern GRAPH_SAMPLE gm_CityHistorySamples[16];

/* ADDRESS: GOLDTL 0x005208e0 */
/* ADDRESS: GOLD 0x0051b940 */
/* ADDRESS: GOLDDETL 0x00509bb0 */
/* ADDRESS: GOLDDE 0x0051b910 */
int ls_SaveCityStatsAndCrimeGrid(char* saveStream)
{
	int entryIndex;
	int gridRow;

	if (vfs_fwrite((void*) &sim_Globals.gm_CityStatsBuffer, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0x4)), 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0x8)), 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)), 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0x4), 4, 1, saveStream) <=
		0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0x8), 4, 1, saveStream) <=
		0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0xc), 4, 1, saveStream) <=
		0) {
		return 0;
	}
	if (vfs_fwrite(
			(void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0x10),
			4,
			1,
			saveStream
		) <= 0) {
		return 0;
	}
	if (vfs_fwrite(
			(void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0x14),
			4,
			1,
			saveStream
		) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0x24)), 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_CityPopulationSlope, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) &sim_Globals.gm_LastCityPopTime, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &sim_Globals.gm_LastCityPopTime + 0x4), 2, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &sim_Globals.gm_LastCityPopTime + 0x6), 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &sim_Globals.gm_LastCityPopTime + 0xa), 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_CityPopulation, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_TargetCityPopulation, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(sim_Globals.gm_DisasterState, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(sim_Globals.gm_DisasterState + 0x4, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(sim_Globals.gm_DisasterState + 0x8, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(sim_Globals.gm_DisasterState + 0xc, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(sim_Globals.gm_DisasterState + 0x10, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(sim_Globals.gm_DisasterState + 0x14, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(sim_Globals.gm_DisasterState + 0x18, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(sim_Globals.gm_DisasterState + 0x1c, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(sim_Globals.gm_DisasterState + 0x20, 4, 1, saveStream) <= 0) {
		return 0;
	}
	for (entryIndex = 0; entryIndex < 16; entryIndex++) {
		if (vfs_fwrite(&gm_CityHistorySamples[entryIndex].a, 4, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_CityHistorySamples[entryIndex].b, 4, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_CityHistorySamples[entryIndex].missing_residence_rate, 4, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_CityHistorySamples[entryIndex].d, 4, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_CityHistorySamples[entryIndex].city_population, 4, 1, saveStream) <= 0) {
			return 0;
		}
	}
	if (vfs_fwrite((void*) &sim_Globals.gm_RoundTaxStatHistory, 0x44, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &sim_Globals.gm_RoundTaxStatHistory + 0x44), 0x44, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &sim_Globals.gm_RoundTaxStatHistory + 0x88), 0x44, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &sim_Globals.gm_RoundTaxStatHistory + 0xcc), 0x44, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &sim_Globals.gm_RoundTaxStatHistory + 0x110), 0x44, 1, saveStream) <= 0) {
		return 0;
	}
	for (gridRow = 0; gridRow < 8; gridRow++) {
		for (entryIndex = 0; entryIndex < 8; entryIndex++) {
			if (vfs_fwrite(
					&((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[gridRow][entryIndex].demand,
					2,
					1,
					saveStream
				) <= 0) {
				return 0;
			}
			if (vfs_fwrite(
					&((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[gridRow][entryIndex].supply,
					2,
					1,
					saveStream
				) <= 0) {
				return 0;
			}
			if (vfs_fwrite(
					(char*) &((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[gridRow][entryIndex] +
						CRIME_GRID_PATROL_CANDIDATE_OFFSET,
					1,
					1,
					saveStream
				) <= 0) {
				return 0;
			}
			if (vfs_fwrite(
					(char*) &((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[gridRow][entryIndex] +
						CRIME_GRID_SAVED_STATE_OFFSET,
					4,
					1,
					saveStream
				) <= 0) {
				return 0;
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00520d80 */
/* ADDRESS: GOLD 0x0051bde0 */
/* ADDRESS: GOLDDETL 0x0050a050 */
/* ADDRESS: GOLDDE 0x0051bdb0 */
int ls_SaveAvatarStatesThunk(void* stream)
{
	return ls_SaveAvatarStates((int) stream);
}

#include "Develop/DieGildeAddOn/game/event_deal.h"
#include "Develop/DieGildeAddOn/game/he_action.h"

/* ADDRESS: GOLDTL 0x00520d90 */
/* ADDRESS: GOLD 0x0051bdf0 */
/* ADDRESS: GOLDDETL 0x0050a060 */
/* ADDRESS: GOLDDE 0x0051bdc0 */
int he_SaveEvents(void* stream)
{
	int record_count;
	int i;
	int actor_index;

	record_count = 0;
	for (i = 0; i < 1024; i++) {
		if (he_State.he_ActionSlots[i].kind != 0) {
			record_count++;
		}
	}
	if (vfs_fwrite(&record_count, 4, 1, stream) <= 0) {
		return 0;
	}
	i = 0xa0;
	if (vfs_fwrite(&i, 4, 1, stream) <= 0) {
		return 0;
	}
	for (i = 0; i < 1024; i++) {
		if (he_State.he_ActionSlots[i].kind != 0) {
			HE_ACTION* action = &he_State.he_ActionSlots[i];
			if (vfs_fwrite(&action->kind, 1, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->serial, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->house, 2, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->owner, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->target_entity_id, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(action->request_params, 0x30, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(action->position, 0xe, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(action->due_time, 0xe, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(action->last_update_time, 0xe, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->action_state, 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&action->flags, 1, 1, stream) <= 0) {
				return 0;
			}
			for (actor_index = 0; actor_index < 8; actor_index++) {
				if (vfs_fwrite(&action->actor_entity_ids[actor_index], 4, 1, stream) <= 0) {
					return 0;
				}
			}
			if (action->data != 0 && action->data_size != 0) {
				if (vfs_fwrite(&action->data_size, 4, 1, stream) <= 0) {
					return 0;
				}
				if (vfs_fwrite(action->data, action->data_size, 1, stream) <= 0) {
					return 0;
				}
			}
			else {
				int empty_data_size = 0;
				if (vfs_fwrite(&empty_data_size, 4, 1, stream) <= 0) {
					return 0;
				}
			}
			if (vfs_fwrite(action->request_payload, 0xa0, 1, stream) <= 0) {
				return 0;
			}
		}
	}
	record_count = 0;
	for (i = 0; i < 256; i++) {
		if (he_State.he_EventDeals[i].id != 0) {
			record_count++;
		}
	}
	if (vfs_fwrite(&record_count, 4, 1, stream) <= 0) {
		return 0;
	}
	for (i = 0; i < 256; i++) {
		if (he_State.he_EventDeals[i].id == 0) {
			continue;
		}
		if (vfs_fwrite((void*) (he_State.he_EventDeals[i].id + 4), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_State.he_EventDeals[i].state, 1, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_State.he_EventDeals[i].has_amount, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_State.he_EventDeals[i].owner, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_State.he_EventDeals[i].amount, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_State.he_EventDeals[i].pos, 0xe, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(he_State.he_EventDeals[i].name, 0x80, 1, stream) <= 0) {
			return 0;
		}
	}
	record_count = 0;
	for (i = 0; i < 256; i++) {
		if (he_ApEvents[i].health_delta != 0 || he_ApEvents[i].currency_delta != 0 || he_ApEvents[i].name[0] != 0) {
			record_count++;
		}
	}
	if (vfs_fwrite(&record_count, 4, 1, stream) <= 0) {
		return 0;
	}
	for (i = 0; i < 256; i++) {
		if (he_ApEvents[i].health_delta == 0 && he_ApEvents[i].currency_delta == 0 && he_ApEvents[i].name[0] == 0) {
			continue;
		}
		if (vfs_fwrite(&he_ApEvents[i].lifetime, 1, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_ApEvents[i].subject_slot_index, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_ApEvents[i].health_delta, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&he_ApEvents[i].currency_delta, 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(he_ApEvents[i].name, 0x40, 1, stream) <= 0) {
			return 0;
		}
	}
	return 1;
}

/* SIZE 0x114 */
typedef struct CUTSCENE_SLOT_RECORD {
	int cutscene_id;
	char pad4[4];
	char type;
	char pad9[3];
	int field0c;
	char pad10[4];
	int field14;
	char saved_game_time[0xe];
	char field26;
	char pad27[9];
	char participant_count;
	char pad31[3];
	int participant_entity_ids[16];
	char field74;
	char pad75[7];
	char field7c[0x98];
} CUTSCENE_SLOT_RECORD;

/* ADDRESS: GOLDTL 0x005212c0 */
/* ADDRESS: GOLD 0x0051c320 */
/* ADDRESS: GOLDDETL 0x0050a590 */
/* ADDRESS: GOLDDE 0x0051c2f0 */
int ls_SaveCutscenes(int saveStream)
{
	int activeCutsceneCount;
	int cutsceneIndex;
	CUTSCENE_SLOT_RECORD* cutsceneRecord;

	activeCutsceneCount = 0;
	for (cutsceneIndex = 0; cutsceneIndex < 96; cutsceneIndex++) {
		if (((CUTSCENE_SLOT_RECORD*) cut_Cutscenes)[cutsceneIndex].cutscene_id != -1) {
			activeCutsceneCount++;
		}
	}
	if (vfs_fwrite(&activeCutsceneCount, 4, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	for (cutsceneIndex = 0; cutsceneIndex < 96; cutsceneIndex++) {
		cutsceneRecord = &((CUTSCENE_SLOT_RECORD*) cut_Cutscenes)[cutsceneIndex];
		if (cutsceneRecord->cutscene_id == -1) {
			continue;
		}
		if (vfs_fwrite(&cutsceneRecord->cutscene_id, 4, 1, (char*) saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->type, 1, 1, (char*) saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->field14, 4, 1, (char*) saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->field26, 1, 1, (char*) saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->participant_count, 1, 1, (char*) saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(cutsceneRecord->participant_entity_ids, 4, 0x10, (char*) saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->field74, 1, 1, (char*) saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(cutsceneRecord->field7c, 0x98, 1, (char*) saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(cutsceneRecord->saved_game_time, 0xe, 1, (char*) saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->field0c, 4, 1, (char*) saveStream) <= 0) {
			return 0;
		}
	}
	return 1;
}

/* SIZE 0x8 */
typedef struct {
	int entity_id;
	int context_index;
} Pair;

/* SIZE 0x44 */
typedef struct {
	int enabled;
	Pair pairs[8];
} Group;

extern char hst_HistoryTextActive;

/* ADDRESS: GOLDTL 0x00521420 */
/* ADDRESS: GOLD 0x0051c480 */
/* ADDRESS: GOLDDETL 0x0050a6f0 */
/* ADDRESS: GOLDDE 0x0051c450 */
int ls_SaveHistoryState(void* file)
{
	int v;
	int i;
	int k;

	if (vfs_fwrite(&(*(unsigned char*) &hst_HistoryTextActive), 1, 1, file) <= 0) {
		return 0;
	}
	v = hst_HistoryTextCursor - hst_HistoryTextBase;
	if (vfs_fwrite(&v, 4, 1, file) <= 0) {
		return 0;
	}
	v = hst_DueEventReadOffset - hst_DueEventStartOffset;
	if (vfs_fwrite(&v, 4, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 16; i++) {
		if (vfs_fwrite(&((unsigned char*) hst_text_Storage.hst_EventHistoryFlags)[i], 1, 1, file) <= 0) {
			return 0;
		}
	}
	for (i = 0; i < 4; i++) {
		if (vfs_fwrite(&((Group*) hst_text_Storage.hst_HistoryGroups)[i].enabled, 4, 1, file) <= 0) {
			return 0;
		}
		for (k = 0; k < 8; k++) {
			if (vfs_fwrite(&((Group*) hst_text_Storage.hst_HistoryGroups)[i].pairs[k].entity_id, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&((Group*) hst_text_Storage.hst_HistoryGroups)[i].pairs[k].context_index, 4, 1, file) <= 0) {
				return 0;
			}
		}
	}
	return 1;
}

#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"

#pragma pack(push, 1)
typedef struct QUEUED_NODE_SAVE_VIEW {
	unsigned char type;
	char packet_fields[0x90];
	unsigned int previous_node_index;
	unsigned int next_node_index;
} QUEUED_NODE_SAVE_VIEW;
#pragma pack(pop)
/* SIZE 0x99 */

/* Writes the 0x99-byte command and client packet pools into a save stream,
 * turning each linked-list pointer back into its pool index. */
/* ADDRESS: GOLDTL 0x00521530 */
/* ADDRESS: GOLD 0x0051c590 */
/* ADDRESS: GOLDDETL 0x0050a800 */
/* ADDRESS: GOLDDE 0x0051c560 */
int ls_SaveNodePools(void* fp)
{
	int index;
	QUEUED_NODE_SAVE_VIEW saved_node;
	char* r;
	char* cell;

	for (r = (char*) command_FrontStore.cm_CommandQueuePool + 0x91;
		 (int) r < (int) ((char*) command_FrontStore.cm_CommandQueuePool + 0x132091);
		 r += 0x99) {
		saved_node = *(QUEUED_NODE_SAVE_VIEW*) (r - 0x91);
		index = *(unsigned int*) r ? (*(unsigned int*) r - (unsigned int) command_FrontStore.cm_CommandQueuePool) / 0x99
								   : 0xffffffff;
		saved_node.previous_node_index = index;
		index = *(unsigned int*) (r + 4)
					? (*(unsigned int*) (r + 4) - (unsigned int) command_FrontStore.cm_CommandQueuePool) / 0x99
					: 0xffffffff;
		saved_node.next_node_index = index;
		if (vfs_fwrite(&saved_node, 0x99, 1, fp) <= 0) {
			return 0;
		}
	}
	if ((unsigned int) command_FrontStore.cm_CommandQueueHead) {
		index = ((unsigned int) command_FrontStore.cm_CommandQueueHead -
				 (unsigned int) command_FrontStore.cm_CommandQueuePool) /
				0x99;
	}
	else {
		index = 0xffffffff;
	}
	if (vfs_fwrite(&index, 4, 1, fp) <= 0) {
		return 0;
	}
	if ((unsigned int) command_FrontStore.cm_CommandQueueFreeHead) {
		index = ((unsigned int) command_FrontStore.cm_CommandQueueFreeHead -
				 (unsigned int) command_FrontStore.cm_CommandQueuePool) /
				0x99;
	}
	else {
		index = 0xffffffff;
	}
	if (vfs_fwrite(&index, 4, 1, fp) <= 0) {
		return 0;
	}
	for (r = (char*) command_StatusBlock.cm_ClientPacketPool + 0x91;
		 (int) r < (int) ((char*) command_StatusBlock.cm_ClientPacketPool + 0x4c8091);
		 r += 0x99) {
		saved_node = *(QUEUED_NODE_SAVE_VIEW*) (r - 0x91);
		index = *(unsigned int*) r
					? (*(unsigned int*) r - (unsigned int) command_StatusBlock.cm_ClientPacketPool) / 0x99
					: 0xffffffff;
		saved_node.previous_node_index = index;
		index = *(unsigned int*) (r + 4)
					? (*(unsigned int*) (r + 4) - (unsigned int) command_StatusBlock.cm_ClientPacketPool) / 0x99
					: 0xffffffff;
		saved_node.next_node_index = index;
		if (vfs_fwrite(&saved_node, 0x99, 1, fp) <= 0) {
			return 0;
		}
	}
	if ((unsigned int) command_StatusBlock.cm_ClientPacketQueueHead) {
		index = ((unsigned int) command_StatusBlock.cm_ClientPacketQueueHead -
				 (unsigned int) command_StatusBlock.cm_ClientPacketPool) /
				0x99;
	}
	else {
		index = 0xffffffff;
	}
	if (vfs_fwrite(&index, 4, 1, fp) <= 0) {
		return 0;
	}
	else {
		if (vfs_fwrite(&command_StatusBlock.cm_CommandTick, 4, 1, fp) <= 0) {
			return 0;
		}
		for (cell = (char*) command_StatusBlock.cm_CommandStatusQueue;
			 (int) cell < (int) (command_StatusBlock.cm_CommandStatusQueue + 0x8000);
			 cell += 0xa) {
			if (vfs_fwrite(cell, 0xa, 1, fp) <= 0) {
				return 0;
			}
		}
		if (vfs_fwrite(&command_StatusBlock.cm_CommandSyncStart, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&command_FrontStore.cm_CommandSyncEnd, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cm_LastEntityId, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cm_LastBuildingId, 4, 1, fp) <= 0) {
			return 0;
		}
		return vfs_fwrite(&cm_LastObjectId, 4, 1, fp) > 0;
	}
}

#include "Develop/DieGildeAddOn/game/hourly_weather.h"

/* ADDRESS: GOLDTL 0x00521840 */
/* ADDRESS: GOLD 0x0051c8a0 */
/* ADDRESS: GOLDDETL 0x0050ab10 */
/* ADDRESS: GOLDDE 0x0051c870 */
int ls_SaveWeatherAndSlots(int stream)
{
	int i;

	if (vfs_fwrite(
			&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_mode,
			4,
			1,
			(char*) stream
		) <= 0) {
		return 0;
	}
	for (i = 0; i < 24; i++) {
		if (vfs_fwrite(
				&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
					 .samples.weather_effect_strength_by_hour[i],
				4,
				1,
				(char*) stream
			) <= 0) {
			return 0;
		}
		if (vfs_fwrite(
				&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
					 .samples.weather_variant_by_hour[i],
				4,
				1,
				(char*) stream
			) <= 0) {
			return 0;
		}
		if (vfs_fwrite(
				&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
					 .samples.wave_sine_samples[i],
				4,
				1,
				(char*) stream
			) <= 0) {
			return 0;
		}
		if (vfs_fwrite(
				&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
					 .samples.wave_cosine_samples[i],
				4,
				1,
				(char*) stream
			) <= 0) {
			return 0;
		}
	}
	if (ls_SaveWeatherState(stream) == 0) {
		return 0;
	}
	if (ls_SaveRenderSlots(stream) == 0) {
		return 0;
	}
	return 1;
}
#endif

int vfs_ReadData(char* buf, int size, int count, char* stream);
/* ADDRESS: GOLD 0x0051c950 */
/* ADDRESS: GOLDTL 0x005218f0 */
/* ADDRESS: GOLDDETL 0x0050abc0 */
/* ADDRESS: SERVER 0x10012440 */
/* ADDRESS: SERVERDE 0x10011170 */
/* ADDRESS: GOLDDE 0x0051c920 */
int ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx)
{
	/* vfs_ReadData wrapper: nonzero on success (unsigned > 0 carry idiom). */
	return (unsigned int) vfs_ReadData(outBuffer, elementSize, elementCount, streamCtx) > 0;
}

#if !defined(REBREW_SERVER)
int d3_LoadSceneAndTerrain(void* stream);
void d3_RebuildWorldScene(void);
void d3_ClearAllSceneContexts(void);
unsigned int ls_LoadStatsAndCrimeGrid(unsigned int stream);
void d3_RefreshBuildingPennants(void);
void d3_ResetWorldSceneState(void);
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force);

/* ADDRESS: GOLDTL 0x00521920 */
/* ADDRESS: GOLD 0x0051c980 */
/* ADDRESS: GOLDDETL 0x0050abf0 */
/* ADDRESS: GOLDDE 0x0051c950 */
int ls_LoadSavegame(char* savegamePath)
{
	void* stream;

	stream = vfs_Tfopen(savegamePath, "rb", vfs_RootDir);
	if (stream == 0) {
		return 0;
	}
	gm_KillAllSpieler();
	ch_ClearCharacters();
	gm_CityEntity = 0;
	gm_RichterKatholisch = 0;
	gm_RichterEvangelisch = 0;
	d3_ClearAllSceneContexts();
	if (ls_LoadSavegameHeader(stream, (char*) &loadsave_Storage.ls_LoadedHeaderVersion) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (loadsave_Storage.ls_LoadedHeaderVersion > 0x1005a || loadsave_Storage.ls_LoadedHeaderVersion < 0x10026) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_NextEntityId, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&he_NextEventSerial, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_ClockTimestampNow, 0xe, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_ActiveTownIndex, 1, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_CityEntity, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_NextNonHumanFamilyId, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_CurrentHumanFamilyCount, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&gm_ActiveCharacterCount, 4, 1, stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_FileVersion >= 0x10022) {
		ls_ReadVfsDataChecked(&g_6f1bcc, 4, 1, stream);
	}
	ls_ReadVfsDataChecked(&ai_NextTurnEntityIndex, 0x18, 1, stream);
	app_RuntimeRecords.gm_SyncGameTime = gm_ClockTimestampNow;
	if (((*(unsigned char*) ((char*) &loadsave_Storage.ls_LoadedHeaderVersion + 0x4)) & 2) == 0) {
		gm_DifficultyLevel = (*(int*) ((char*) &loadsave_Storage.ls_LoadedHeaderVersion + 0x98));
	}
	if (ls_FileVersion >= 0x10030) {
		ls_ReadVfsDataChecked(&cut_NextCutsceneId, 4, 1, stream);
	}
	if (ls_FileVersion >= 0x1003d) {
		ls_ReadVfsDataChecked(&cm_LastCrimeId, 4, 1, stream);
	}
	else {
		cm_LastCrimeId = 1000000;
	}
	if (ls_LoadExistingEntities(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadClientBuildingEntityState(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadDynamicEntities(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadEntities(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadTownData(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_FileVersion >= 0x10045 && amt_fio_LoadAemter(stream, ls_FileVersion) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (d3_LoadSceneAndTerrain(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (((*(unsigned char*) ((char*) &loadsave_Storage.ls_LoadedHeaderVersion + 0x4)) & 2) != 0) {
		CloseVfsStream(stream);
		gm_RichterKatholisch = 0;
		gm_RichterEvangelisch = 0;
		if (gm_RebuildLoadedReferences() == 0) {
			CloseVfsStream(stream);
			return 0;
		}
		return 1;
	}
	if (ls_FileVersion < 0x10045 && amt_fio_LoadAemter(stream, ls_FileVersion) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadCrimeRecords(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_FileVersion >= 0x10016 && ls_LoadGameMatrices(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadStatsAndCrimeGrid((unsigned int) stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_FileVersion >= 0x1002a && ls_ReloadAvatarStatesWrapper(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadActionsAndEvents(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadCutscenes(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadHistoryState(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadCommandQueue(stream) == 0) {
		CloseVfsStream(stream);
		gm_RebuildLoadedReferences();
		return 0;
	}
	if (ls_FileVersion >= 0x1002e && ls_LoadTabAndWeatherState(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (gm_RebuildLoadedReferences() == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	d3_SelectSceneContext(0, 1);
	d3_RebuildWorldScene();
	d3_RebuildSceneQuadtree();
	if (ls_LoadCharacter(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	gm_RichterKatholisch = (char*) gm_LookupEntityRecordById((unsigned int) gm_RichterKatholisch);
	gm_RichterEvangelisch = (char*) gm_LookupEntityRecordById((unsigned int) gm_RichterEvangelisch);
	if (ls_LoadMissionJobs(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10029 && ls_LoadCameraBookmarks(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10047 && ls_LoadProdSettings(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10049 && ls_LoadAlchemyDrawSlots(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10052 && ls_LoadHighOfficeTargets(stream, ls_FileVersion) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10053 && ls_LoadRoutePoints((int) stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	CloseVfsStream(stream);
	d3_RefreshBuildingPennants();
	d3_RebuildWorldScene();
	d3_ResetWorldSceneState();
	d3_UpdateSceneDetailLevel((char*) d3_CurrentFloor, 1);
	strcpy(d2_NewGameSlots.ls_CurrentSaveTitle, ((char*) &loadsave_Storage.ls_LoadedHeaderVersion + 0x9c));
	return 1;
}
#endif

#include "save_header_tail.h"

#include <stdlib.h>

#if defined(REBREW_GOLD)
unsigned short* gm_StartFilteredEntitySearch(int, int, int, ...);
#endif
#if defined(REBREW_GOLDDETL)
int d2_PackColorForPixelFormat(char a, char b, char c);
#endif
/* ADDRESS: GOLD 0x0051cf10 */
/* ADDRESS: GOLDTL 0x00521eb0 */
/* ADDRESS: GOLDDETL 0x0050b180 */
/* ADDRESS: SERVER 0x10012470 */
/* ADDRESS: SERVERDE 0x100111a0 */
/* ADDRESS: GOLDDE 0x0051cee0 */
int ls_LoadSavegameHeader(void* stream, char* dest)
{
#if defined(REBREW_SERVER)
	void* buf;
	int i;

	buf = m_alloc(0xe100, "ls:tmp");
#else
	unsigned char* buf;
	int i;
	int n;
	int x;
	int y;

	n = 0;
	buf = m_alloc(0xe100, "ls:tmp");
#endif
	if (!ls_ReadVfsDataChecked(dest, 4, 1, stream)) {
		return 0;
	}
	ls_FileVersion = *(int*) dest;
	if (!ls_ReadVfsDataChecked(dest + 4, 1, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(dest + 5, 0x20, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(dest + 0x28, 8, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(dest + 0x30, 1, 1, stream)) {
		return 0;
	}
	if (ls_FileVersion >= 0x10033) {
		if (!ls_ReadVfsDataChecked(dest + 0x31, 1, 1, stream)) {
			return 0;
		}
	}
	if (ls_FileVersion >= 0x10028) {
		if (!ls_ReadVfsDataChecked(dest + 0x32, 0xe, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x40, 0x10, 1, stream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10054) {
			if (!ls_ReadVfsDataChecked(dest + 0x50, 0x10, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(dest + 0x63, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(dest + 0x64, 4, 1, stream)) {
				return 0;
			}
		}
		if (!ls_ReadVfsDataChecked(dest + 0x60, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x61, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x62, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x68, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x6c, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(dest + 0x6d, 1, 1, stream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x1002b) {
			if (!ls_ReadVfsDataChecked(dest + 0x70, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(dest + 0x74, 4, 1, stream)) {
				return 0;
			}
		}
		else {
			*(int*) (dest + 0x70) = -1;
			*(int*) (dest + 0x74) = -1;
		}
		if (ls_FileVersion >= 0x10034) {
			for (i = 0; i < 8; i++) {
				if (!ls_ReadVfsDataChecked(dest + 0x78 + i * 4, 4, 1, stream)) {
					return 0;
				}
			}
		}
		if (!ls_ReadVfsDataChecked(buf, 0xe100, 1, stream)) {
			return 0;
		}
#if !defined(REBREW_SERVER)
		for (y = 0; y < 120; y++) {
			for (x = 0; x < 160; x++) {
				ls_SavePreviewPixels[n] =
					(unsigned short) d2_PackColorForPixelFormat(buf[n * 3], buf[n * 3 + 1], buf[n * 3 + 2]);
				n++;
			}
		}
#endif
	}
	if (buf != 0) {
		m_FreeTracked(buf);
	}
	if (ls_FileVersion < 0x10025) {
		return 0;
	}
	if (ls_FileVersion >= 0x10038) {
		if (!ls_ReadVfsDataChecked(dest + 0x98, 4, 1, stream)) {
			return 0;
		}
	}
	else {
		*(int*) (dest + 0x98) = 2;
	}
	if (ls_FileVersion >= 0x10039) {
		dest += 0x9c;
		if (!ls_ReadVfsDataChecked(dest, 0x60, 1, stream)) {
			return 0;
		}
	}
	else {
#if defined(REBREW_SERVER)
		*(struct SAVE_HEADER_LEGACY_PREFIX*) (dest + 0x9c) = *(struct SAVE_HEADER_LEGACY_PREFIX*) ls_LegacyTitle;
#else
		*(struct SAVE_HEADER_LEGACY_PREFIX*) (dest + 0x9c) = *(struct SAVE_HEADER_LEGACY_PREFIX*) "Savegame";
#endif
	}
	return 1;
}

extern char ls_SaveSessionState[];
extern char g_saved_dynasty_field[];
extern char s_gzip_mode_rb[];
extern unsigned int ls_ID2Ptr(void);

#if !defined(REBREW_SERVER)
#include "Develop/Units/d3/client_scene_loader.h"

extern char d3_FloorDetailStep;
char d3_DisposeSceneContext(int idx);
void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);

#if defined(REBREW_GOLD)
struct D3SM;
struct D3_FLOOR_HEADER_GOLD {
	int kind;
	char pad[0x1c6c];
	unsigned char lo : 2;
	unsigned char mode : 3;
};
struct D3SM* d3sm_CreateMap(int, int, int);
char d3_EnumObjectsUniverseNoUserData(char*, char*, unsigned int, void (*)(char*));
void d3_SetFloorTextureResolution(unsigned int);

/* Gold has a smaller floor layout and explicitly refreshes texture resolution. */
/* ADDRESS: GOLD 0x0051d300 */
/* ADDRESS: GOLDDE 0x0051d2d0 */
int d3_LoadSceneAndTerrain(void* stream)
{
	int save;

	d3_SelectSceneContext(1, 0);
	d3_DisposeSceneContext(0);
	d3_SelectSceneContext(0, 0);
	d3_LoadScene(0, stream, (SCENE_PROGRESS) d2_UpdateSceneLoadProgress);
	d3_SelectSceneContext(1, 0);
	d3_SelectSceneContext(0, 0);
	/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
	if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->kind == 0x80) {
		*(struct D3SM**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0) = d3sm_CreateMap(d3_CurrentFloor, 0x100, 2);
	}
	else if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->kind == 0x40) {
		*(struct D3SM**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0) = d3sm_CreateMap(d3_CurrentFloor, 0x80, 2);
	}
	else {
		*(struct D3SM**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0) = d3sm_CreateMap(d3_CurrentFloor, 0x100, 2);
	}
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor) != 0) {
		((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->mode = d3_FloorDetailStep;
		d3_SetFloorTextureResolution(0x80);
	}
	d3_EnumObjectsUniverseNoUserData(
		*(char**) &d3_ActiveScene,
		0,
		0x1c0,
		(void (*)(char*)) d3_BindBuildingSceneObjects
	);
	d3_EnumObjectsUniverseNoUserData(
		*(char**) &d3_ActiveScene,
		0,
		0xc0,
		(void (*)(char*)) d3_ClearSceneObjectActiveFlag
	);
	d3_SelectSceneContext(save, 0);
	return 1;
}
#else
/* SIZE 0x8038 */
struct D3_FLOOR_HEADER {
	int kind;
	char pad[0x8032];
	unsigned char lo : 2;
	unsigned char mode : 3;
};

void d3_EnumObjectsUniverseNoUserData(int, int, int, void*);

/* ADDRESS: GOLDTL 0x005222a0 */
/* ADDRESS: GOLDDETL 0x0050b570 */
int d3_LoadSceneAndTerrain(void* stream)
{
	int save;

	d3_SelectSceneContext(1, 0);
	d3_DisposeSceneContext(0);
	d3_SelectSceneContext(0, 0);
	d3_LoadScene(0, stream, d2_UpdateSceneLoadProgress);
	d3_SelectSceneContext(1, 0);
	d3_SelectSceneContext(0, 0);
	/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
	if (((struct D3_FLOOR_HEADER*) d3_CurrentFloor)->kind == 0x80) {
		*(char**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0) = d3sm_CreateMap((int*) d3_CurrentFloor, 0x100, 2);
	}
	else if (((struct D3_FLOOR_HEADER*) d3_CurrentFloor)->kind == 0x40) {
		*(char**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0) = d3sm_CreateMap((int*) d3_CurrentFloor, 0x80, 2);
	}
	else {
		*(char**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0) = d3sm_CreateMap((int*) d3_CurrentFloor, 0x100, 2);
	}
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER*) d3_CurrentFloor) != 0) {
		((struct D3_FLOOR_HEADER*) d3_CurrentFloor)->mode = d3_FloorDetailStep;
	}
	d3_EnumObjectsUniverseNoUserData(d3_ActiveScene, 0, 0x1c0, (void*) d3_BindBuildingSceneObjects);
	d3_EnumObjectsUniverseNoUserData(d3_ActiveScene, 0, 0xc0, (void*) d3_ClearSceneObjectActiveFlag);
	d3_SelectSceneContext(save, 0);
	return 1;
}
#endif
#endif

void gm_CleanupObjectEntities(void);
/* ADDRESS: GOLD 0x0051d400 */
/* ADDRESS: GOLDTL 0x00522390 */
/* ADDRESS: GOLDDETL 0x0050b660 */
/* ADDRESS: SERVER 0x100127d0 */
/* ADDRESS: SERVERDE 0x10011500 */
/* ADDRESS: GOLDDE 0x0051d3d0 */
int ls_LoadExistingEntities(void* stream_ctx)
{
	int count;
	int i;
	unsigned char* record_cursor;

	gm_CleanupObjectEntities();
	if (!ls_ReadVfsDataChecked(&count, 4, 1, stream_ctx)) {
		return 0;
	}
	for (i = 0; i < count; i++) {
		record_cursor = (unsigned char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43;
		if (!ls_ReadVfsDataChecked(record_cursor, 2, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 2, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 6, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 0xa, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 0xe, 4, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 0x12, 1, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(record_cursor + 0x13, 1, 1, stream_ctx)) {
			return 0;
		}
		record_cursor += 0x1c;
		if (!ls_ReadVfsDataChecked(record_cursor, 0x1f, 1, stream_ctx)) {
			return 0;
		}
	}
	gm_ActiveObjectCount = count;
	return 1;
}

#if !defined(REBREW_SERVER)
/* Visitor callback: binds a scene object to the buildings with its entity id. */
/* ADDRESS: GOLDTL 0x005224b0 */
/* ADDRESS: GOLD 0x0051d520 */
/* ADDRESS: GOLDDETL 0x0050b780 */
/* ADDRESS: GOLDDE 0x0051d4f0 */
char d3_BindBuildingSceneObjects(char* e)
{
	int i;
	char* r;

	for (i = 0; i < 0x100; i++) {
		r = ((char*) spiel_BuildingStateData.lpGebaeudeINST) + i * 0xa9;
		if (*r != 0 && *(int*) (e + SCENE_OBJECT_ENTITY_ID) == ((BUILDING_RECORD*) r)->entity_id.s32) {
			d3_BindEntitySceneObject(e, r, 2);
		}
	}
	return 1;
}

/* Visitor callback: clears the active flag of a scene object. */
/* ADDRESS: GOLDTL 0x005224f0 */
/* ADDRESS: GOLD 0x0051d560 */
/* ADDRESS: GOLDDETL 0x0050b7c0 */
/* ADDRESS: GOLDDE 0x0051d530 */
char d3_ClearSceneObjectActiveFlag(unsigned char* obj)
{
#if defined(REBREW_GOLD)
	obj[0x213] &= ~4;
#else
	obj[0x217] &= ~1;
#endif
	return 1;
}

int ahm_AllocAhmInfo(void* stream, int entity);

/* Client building-table reader. */
/* ADDRESS: GOLDTL 0x00522510 */
/* ADDRESS: GOLD 0x0051d580 */
/* ADDRESS: GOLDDETL 0x0050b7e0 */
/* ADDRESS: GOLDDE 0x0051d550 */
int ls_LoadClientBuildingEntityState(void* stream)
{
	int entityCount;
	int entityIndex;
	char* entityRecord;
	int load_result;
	int* stateField;
	int legacyData;
	register int invalid_value;

	gm_ResetAllEntities();

	if (!ls_ReadVfsDataChecked(&entityCount, 4, 1, stream)) {
		return 0;
	}

	entityIndex = 0;
	if (0 < entityCount) {
		invalid_value = -1;
		while (entityIndex < entityCount) {
			entityRecord = (char*) (spiel_BuildingStateData.lpGebaeudeINST + entityIndex * 0xa9);

			if (!ls_ReadVfsDataChecked(entityRecord, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x01, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x05, 0x20, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x25, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x27, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x29, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x2b, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x2f, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x34, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x35, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x39, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x3d, 4, 1, stream)) {
				return 0;
			}

			stateField = (int*) (entityRecord + 0x41);
			if (!ls_ReadVfsDataChecked(stateField, 4, 1, stream)) {
				return 0;
			}
			if (*stateField > 4) {
				*stateField = 2;
			}

			if (!ls_ReadVfsDataChecked(entityRecord + 0x45, 4, 1, stream)) {
				return 0;
			}

			if (ls_FileVersion >= 0x10028) {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x49, 4, 1, stream)) {
					return 0;
				}
			}

			if (ls_FileVersion < 0x10032) {
				if (!ls_ReadVfsDataChecked(&legacyData, 4, 1, stream)) {
					return 0;
				}
			}

			if (ls_FileVersion >= 0x10057) {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x4d, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(entityRecord + 0x51, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(entityRecord + 0x55, 4, 1, stream)) {
					return 0;
				}
			}

			if (!ls_ReadVfsDataChecked(entityRecord + 0x5a, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x5c, 1, 1, stream)) {
				return 0;
			}

			if (entityRecord[0] == 0x1e) {
				((BUILDING_RECORD*) entityRecord)->plant_map.s32 = (int) m_alloc(0x600, "f3g:PlantMap");
				for (load_result = 0; load_result < 0x40; load_result++) {
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18),
							4,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 4),
							4,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 8),
							1,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 9),
							1,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0xa),
							2,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0x10),
							4,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0xc),
							1,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0xd),
							1,
							1,
							stream
						)) {
						return 0;
					}
					*(int*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0x14) = 0;
				}
			}
			else if (entityRecord[0] == 0x48 || entityRecord[0] == 0x49 || entityRecord[0] == 0x4a) {
				if (ls_FileVersion >= 0x10047) {
					load_result = ls_LoadGraveyardData(stream, (unsigned char*) entityRecord);
				}
				else {
					if (!ls_ReadVfsDataChecked(entityRecord + 0x65, 0x30, 1, stream)) {
						return 0;
					}
					((BUILDING_RECORD*) entityRecord)->f_65.s32 = gv_AllocGraveyardField((unsigned char*) entityRecord);
					goto label_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else if (entityRecord[0] == 0x4b || entityRecord[0] == 0x4c || entityRecord[0] == 0x4d) {
				if (ls_FileVersion >= 0x10049) {
					load_result = ahm_AllocAhmInfo(stream, (int) entityRecord);
				}
				else {
					int* ahm_info;
					if (!ls_ReadVfsDataChecked(entityRecord + 0x65, 0x30, 1, stream)) {
						return 0;
					}
					ahm_info = m_alloc(0x3c, "AHM_INFO");
					((BUILDING_RECORD*) entityRecord)->f_65.s32 = (int) ahm_info;
					*ahm_info = invalid_value;
					goto label_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x65, 0x30, 1, stream)) {
					return 0;
				}
			}

		label_tail:
			if (ls_FileVersion >= 0x10043) {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x99, 0x10, 1, stream)) {
					return 0;
				}
			}
			else {
				memset(entityRecord + 0x99, 0, 0x10);
				((BUILDING_RECORD*) entityRecord)->f_99 |= 1;
				((BUILDING_RECORD*) entityRecord)->f_a5 = invalid_value;
			}

			((BUILDING_RECORD*) entityRecord)->f_30 = 0x1388;
			((BUILDING_RECORD*) entityRecord)->smoke_script_id = invalid_value;
			entityIndex++;
		}
	}

	if (!ls_ReadVfsDataChecked(&g_aux_entity_count, 4, 1, stream)) {
		return 0;
	}

	gm_AuxEntityBuffer = realloc((void*) gm_AuxEntityBuffer, g_aux_entity_count * 0x60);
	for (load_result = 0; load_result < g_aux_entity_count; load_result++) {
		if (!ls_ReadVfsDataChecked((void*) ((char*) gm_AuxEntityBuffer + load_result * 0x60), 0x40, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((void*) ((char*) gm_AuxEntityBuffer + load_result * 0x60 + 0x40), 0x10, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((void*) ((char*) gm_AuxEntityBuffer + load_result * 0x60 + 0x50), 0x10, 1, stream)) {
			return 0;
		}
	}

	return 1;
}
#endif

/* Loads each building entity's type, owner, upgrade level, and production state from a save file. */

/* Loads town name, treasury, population, building counts, and political state (offices, elections) from a save file. */
#include <string.h>

int ahm_AllocAhmInfo(void* stream, int slot);
/* The box-buffer pointer is declared by bk_box.h. */

/* Loads production slots, worker assignments, and field states of graveyard buildings from a save
 * file.
 *
 * Shape notes (whole-image linked residue 5404 -> 4740 over the byte-offset form):
 * - The outer loop, the 0x1e arm and the aux loop are counted index loops (`ptr + i * 0xa9`; `base
 *   + i * 0x18 + N` with `i < 0x40`; `buf + i * 0x60 + N`). Strength reduction then gives the
 *   reference's `xor ebx,ebx` / `lea [ebx+edx+N]` induction, its `mov ecx,ebx;
 *   add ecx,edx` first site, `lea esi,[edx+ecx]`, and `xor esi,esi` inside the aux guard.
 *   Byte-offset loops (`i += 0x18`) put the load on the left of every address sum and lose 2 bytes
 *   at the first site.
 * - The state block is `memset` + `|= 1` (archived docs/msvc6-c-shapes.md section 71). Its extra
 *   candidates give the -1 sentinel `ebp` (`or ebp,-1` once, three `mov [..],ebp`), so the field
 *   reads no longer need `volatile`; with plain loads the scheduler also hoists each load above the
 *   pushes, as in the reference.
 * - The state block addresses `esi + 0x99` directly (no `state_ptr` local). That lets c2 prove
 *   `[eax]` and `[esi+0xa5]` disjoint without /Ow, which places the 0xa5 store inside the `|= 1`
 *   read-modify-write.
 * - Byte-exact at the link under the default `/O2 /Gd` (measured, whole-image .text 4740 -> 4735).
 *   Under `/O2 /Gd /Ow` the 0x4b-0x4d arm emits `add esp,8` before `mov [ebx],eax` (the stores stop
 *   aliasing), 5 bytes. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVER 0x100128f0 */
/* ADDRESS: SERVERDE 0x10011620 */
unsigned int ls_LoadBuildingEntityState(void* stream_ctx)
{
	int entity_count;
	int current_index;
	char* esi;
	int load_result;
	int* ebx;
	int dummy;
	register int neg1;

	gm_ResetAllEntities();

	if (!ls_ReadVfsDataChecked(&entity_count, 4, 1, stream_ctx)) {
		return 0;
	}

	current_index = 0;
	if (0 < entity_count) {
		neg1 = -1;
		while (current_index < entity_count) {
			esi = (char*) (spiel_BuildingStateData.lpGebaeudeINST + current_index * 0xa9);

			if (!ls_ReadVfsDataChecked(esi, 1, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x01, 4, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x05, 0x20, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x25, 2, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x27, 2, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x29, 2, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x2b, 4, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x2f, 1, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x34, 1, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x35, 4, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x39, 4, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x3d, 4, 1, stream_ctx)) {
				return 0;
			}

			ebx = (int*) (esi + 0x41);
			if (!ls_ReadVfsDataChecked(ebx, 4, 1, stream_ctx)) {
				return 0;
			}
			if (*ebx > 4) {
				*ebx = 2;
			}

			if (!ls_ReadVfsDataChecked(esi + 0x45, 4, 1, stream_ctx)) {
				return 0;
			}

			if (ls_FileVersion >= 0x10028) {
				if (!ls_ReadVfsDataChecked(esi + 0x49, 4, 1, stream_ctx)) {
					return 0;
				}
			}

			if (ls_FileVersion < 0x10032) {
				if (!ls_ReadVfsDataChecked(&dummy, 4, 1, stream_ctx)) {
					return 0;
				}
			}

			if (ls_FileVersion >= 0x10057) {
				if (!ls_ReadVfsDataChecked(esi + 0x4d, 4, 1, stream_ctx)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(esi + 0x51, 4, 1, stream_ctx)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(esi + 0x55, 4, 1, stream_ctx)) {
					return 0;
				}
			}

			if (!ls_ReadVfsDataChecked(esi + 0x5a, 2, 1, stream_ctx)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(esi + 0x5c, 1, 1, stream_ctx)) {
				return 0;
			}

			if (esi[0] == 0x1e) {
				*(int*) (esi + 0x71) = (int) m_alloc(0x600, "f3g:PlantMap");
				for (load_result = 0; load_result < 0x40; load_result++) {
					if (!ls_ReadVfsDataChecked((void*) (*(int*) (esi + 0x71) + load_result * 0x18), 4, 1, stream_ctx)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 4),
							4,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 8),
							1,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 9),
							1,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0xa),
							2,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0x10),
							4,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0xc),
							1,
							1,
							stream_ctx
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0xd),
							1,
							1,
							stream_ctx
						)) {
						return 0;
					}
					*(int*) (*(int*) (esi + 0x71) + load_result * 0x18 + 0x14) = 0;
				}
			}
			else if (esi[0] == 0x48 || esi[0] == 0x49 || esi[0] == 0x4a) {
				if (ls_FileVersion >= 0x10047) {
					load_result = ls_LoadGraveyardData(stream_ctx, (unsigned char*) esi);
				}
				else {
					if (!ls_ReadVfsDataChecked(esi + 0x65, 0x30, 1, stream_ctx)) {
						return 0;
					}
					*(int*) (esi + 0x65) = gv_AllocGraveyardField((unsigned char*) esi);
					goto load_versioned_entity_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else if (esi[0] == 0x4b || esi[0] == 0x4c || esi[0] == 0x4d) {
				if (ls_FileVersion >= 0x10049) {
					load_result = ahm_AllocAhmInfo(stream_ctx, (int) esi);
				}
				else {
					int* ahm_info;
					if (!ls_ReadVfsDataChecked(esi + 0x65, 0x30, 1, stream_ctx)) {
						return 0;
					}
					ahm_info = (int*) m_alloc(0x3c, "AHM_INFO");
					*(int*) (esi + 0x65) = (int) ahm_info;
					*ahm_info = neg1;
					goto load_versioned_entity_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else {
				if (!ls_ReadVfsDataChecked(esi + 0x65, 0x30, 1, stream_ctx)) {
					return 0;
				}
			}

		load_versioned_entity_tail:
			if (ls_FileVersion >= 0x10043) {
				if (!ls_ReadVfsDataChecked(esi + 0x99, 0x10, 1, stream_ctx)) {
					return 0;
				}
			}
			else {
				memset(esi + 0x99, 0, 0x10);
				*(int*) (esi + 0x99) |= 1;
				*(int*) (esi + 0xa5) = neg1;
			}

			*(int*) (esi + 0x30) = 0x1388;
			*(int*) (esi + 0x95) = neg1;
			current_index++;
		}
	}

	if (!ls_ReadVfsDataChecked(&g_aux_entity_count, 4, 1, stream_ctx)) {
		return 0;
	}

	gm_AuxEntityBuffer = realloc((void*) gm_AuxEntityBuffer, g_aux_entity_count * 0x60);
	for (load_result = 0; load_result < g_aux_entity_count; load_result++) {
		if (!ls_ReadVfsDataChecked((void*) ((char*) gm_AuxEntityBuffer + load_result * 0x60), 0x40, 1, stream_ctx)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(
				(void*) ((char*) gm_AuxEntityBuffer + load_result * 0x60 + 0x40),
				0x10,
				1,
				stream_ctx
			)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(
				(void*) ((char*) gm_AuxEntityBuffer + load_result * 0x60 + 0x50),
				0x10,
				1,
				stream_ctx
			)) {
			return 0;
		}
	}

	return 1;
}
#endif

/* The load cursor starts after the first 16-bit field in each dynamic entity record. */
#define LS_DYNAMIC_ENTITY_DATA ((char*) spiel_ActorSlots.g_entity_base + 2)

/* Reads the 16 dynamic entity records using the save version's field layout. */

/* ADDRESS: GOLD 0x0051db30 */
/* ADDRESS: GOLDTL 0x00522ac0 */
/* ADDRESS: GOLDDETL 0x0050bd90 */
/* ADDRESS: SERVER 0x10012eb0 */
/* ADDRESS: SERVERDE 0x10011bd0 */
/* ADDRESS: GOLDDE 0x0051db00 */
int ls_LoadDynamicEntities(void* file)
{
	int i;
	int count;
	int i2;

	for (i = 0; i < 16; i++) {

		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac - 2], 2, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac], 0x10, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x12], 4, 1, file)) {
			return 0;
		}
		if (ls_FileVersion >= 0x1002c) {
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x26], 4, 1, file)) {
				return 0;
			}
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x1a], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x1e], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x2a], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x2e], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x32], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x36], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x3e], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x42], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x46], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x4a], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x4e], 4, 1, file)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10014) {
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x52], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x56], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x5a], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x3a], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x62], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x66], 4, 1, file)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x6a], 4, 1, file)) {
				return 0;
			}
		}
		if (ls_FileVersion >= 0x10056) {
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x5e], 4, 1, file)) {
				return 0;
			}
		}
		else {
			*(int*) (&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x5e]) = 0x3f800000;
		}
		if (ls_FileVersion >= 0x10015) {
			count = (ls_FileVersion < 0x10046) ? 0x0e : 0x11;
			for (i2 = 0; i2 < count; i2++) {
				if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x72 + i2], 1, 1, file)) {
					return 0;
				}
			}
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x86], 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x8a], 0x10, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x9a], 0x0c, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0xa6], 4, 1, file)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10018) {
			if (!ls_ReadVfsDataChecked(&LS_DYNAMIC_ENTITY_DATA[i * 0xac + 0x6e], 4, 1, file)) {
				return 0;
			}
		}
	}

	return 1;
}

/* ADDRESS: GOLD 0x0051dea0 */
/* ADDRESS: GOLDTL 0x00522e30 */
/* ADDRESS: GOLDDETL 0x0050c100 */
/* ADDRESS: SERVER 0x10013230 */
/* ADDRESS: SERVERDE 0x10011f40 */
/* ADDRESS: GOLDDE 0x0051de70 */
int ls_LoadEntities(void* stream_ctx)
{
	int entity_id;
	int entity_count;
	char* entity_slot;
	int* slot_ext_ptr;
	int entity_index;

#if defined(REBREW_SERVER)
	if (ls_ReadVfsDataChecked(&entity_id, 2, 1, stream_ctx) == 0) {
		return 0;
	}
#else
	if (ls_ReadVfsDataChecked(&gm_LocalPlayerSlot, 2, 1, stream_ctx) == 0) {
		return 0;
	}
#endif
	if (ls_ReadVfsDataChecked(&entity_count, 4, 1, stream_ctx) == 0) {
		return 0;
	}
	gm_ActiveCharacterCount = entity_count;
	if (ls_ReadVfsDataChecked(&gm_RichterKatholisch, 4, 1, stream_ctx) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_RichterEvangelisch, 4, 1, stream_ctx) == 0) {
		return 0;
	}

	if (ls_FileVersion >= 0x10017) {
		int* equipped_item_cursor = (int*) &gm_DuelistEquippedItems;
		while ((int) equipped_item_cursor < (int) &gm_DuelistEquippedItems + 0x20) {
			if (ls_ReadVfsDataChecked(equipped_item_cursor, 4, 1, stream_ctx) == 0) {
				return 0;
			}
			equipped_item_cursor = equipped_item_cursor + 1;
		}
	}

	for (entity_index = 0; entity_index < entity_count; entity_index = entity_index + 1) {
		if (ls_ReadVfsDataChecked(&entity_id, 2, 1, stream_ctx) == 0) {
			return 0;
		}
		entity_slot = (char*) ((int) spiel_ActorSlots.gm_EntitySlotTable + ((int) (unsigned short) entity_id) * 0x21c);
		*(short*) entity_slot = entity_id;

		if (ls_FileVersion >= 0x1003e) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x20c, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}
		else {
			*(int*) (entity_slot + 0x20c) = -1;
		}

		if (ls_ReadVfsDataChecked(entity_slot + 2, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 4, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 8, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 9, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0xa, 2, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0xc, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0xd, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x10, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x14, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x18, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x20, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x24, 4, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x1003b) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x28, 2, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x2c, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x30, 0x10, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x10031) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x40, 0x10, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x50, 2, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x54, 4, 1, stream_ctx) == 0) {
			return 0;
		}
#if !defined(REBREW_SERVER)
		*(int*) (entity_slot + 0x54) += 0x59a;
#endif
		if (ls_ReadVfsDataChecked(entity_slot + 0x58, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x5c, 0x20, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x10024) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x7c, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x80, 5, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x88, 0xa8, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x164, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x165, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x166, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x167, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x168, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x169, 1, 1, stream_ctx) == 0) {
			return 0;
		}

		*(int*) (entity_slot + 0x16c) = 0;
		if (ls_ReadVfsDataChecked(entity_slot + 0x16c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		*(int*) (entity_slot + 0x170) = 0;
		if (ls_ReadVfsDataChecked(entity_slot + 0x170, 4, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x10020) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x174, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}
		else {
			if (ls_ReadVfsDataChecked(entity_slot + 0x174, 2, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		*(int*) (entity_slot + 0x17c) = 0;
		if (ls_ReadVfsDataChecked(entity_slot + 0x17c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x180, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x18c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
#if !defined(REBREW_SERVER)
		*(int*) (entity_slot + 0x18c) += 0x639;
#endif

		slot_ext_ptr = (int*) (entity_slot + 0x190);
		if (ls_ReadVfsDataChecked(slot_ext_ptr, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_FileVersion < 0x1003e) {
			*slot_ext_ptr = 4;
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x194, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x198, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x19c, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1a0, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1a4, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1a8, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1ac, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1b0, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1b1, 1, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1b4, 0x10, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1c8, 4, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x10049) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x1cc, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}
		else {
			*(int*) (entity_slot + 0x1cc) = 0;
		}

		if (ls_ReadVfsDataChecked(entity_slot + 0x1d0, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1d4, 0x10, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1e4, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1e8, 4, 1, stream_ctx) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(entity_slot + 0x1ec, 4, 1, stream_ctx) == 0) {
			return 0;
		}

		if (ls_FileVersion >= 0x1002a) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x1f0, 4, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_FileVersion >= 0x10021) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x1c5, 1, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		{
			int field_184_value;
			if (ls_ReadVfsDataChecked(&field_184_value, 4, 1, stream_ctx) == 0) {
				return 0;
			}
			*(int*) (entity_slot + 0x184) = field_184_value;
		}

		if (ls_FileVersion >= 0x10021) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x1f4, 0x18, 1, stream_ctx) == 0) {
				return 0;
			}
		}

		if (ls_FileVersion >= 0x10036) {
			if (ls_ReadVfsDataChecked(entity_slot + 0x210, 4, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x214, 1, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x215, 1, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x216, 1, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + 0x217, 1, 1, stream_ctx) == 0) {
				return 0;
			}
			if (ls_ReadVfsDataChecked(entity_slot + ENTITY_METHOD_ELIGIBILITY_OFFSET, 1, 1, stream_ctx) == 0) {
				return 0;
			}
		}
	}

	(void) entity_index;
	return 1;
}

#if !defined(REBREW_SERVER)
Figure* ch_AllocateCharacterSlot(int);

/* ADDRESS: GOLDTL 0x00523710 */
/* ADDRESS: GOLD 0x0051e780 */
/* ADDRESS: GOLDDETL 0x0050c9e0 */
/* ADDRESS: GOLDDE 0x0051e750 */
Figure* ls_ReadCharacterRecord(void* stream)
{
	int slot_index_or_linked_entity_id;
	char has_flag_20;
	Figure* figure;

	if (ls_ReadVfsDataChecked(&slot_index_or_linked_entity_id, 4, 1, stream) == 0) {
		return 0;
	}
	figure = ch_AllocateCharacterSlot(slot_index_or_linked_entity_id);
	if (ls_ReadVfsDataChecked(figure->name, 0x20, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&figure->scene_building_id, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&figure->scene_object_entity_id, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&figure->flags, 2, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->character_resource_prefix, 0x30, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->character_resource_component, 0x40, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->position, 0x10, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->rotation, 0xc, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&has_flag_20, 1, 1, stream) == 0) {
		return 0;
	}
	if (has_flag_20 == 1) {
		figure->flags |= 0x20;
	}
	if (ls_ReadVfsDataChecked(&slot_index_or_linked_entity_id, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_FileVersion >= 0x10013 && ls_ReadVfsDataChecked(figure->body_attachment_name, 0x40, 1, stream) == 0) {
		return 0;
	}
	if (ls_FileVersion >= 0x1005a && ls_ReadVfsDataChecked(figure->looping_animation_name, 0x40, 1, stream) == 0) {
		return 0;
	}
	figure->linked_entity_id = slot_index_or_linked_entity_id;
	figure->flags &= 0xdffb;
	return figure;
}

#include "Develop/Units/d3/d3_object_view.h"
#if defined(REBREW_GOLD)
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#else
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#endif
#include "Develop/DieGildeAddOn/game/object_instance.h"

int sprintf(char* buf, const char* fmt, ...);
unsigned short* gm_QueryEntities(int, int, ...);
int gm_SelectEntityHeadSet(int);
int vfs_ResolvePath(char*, void*, void*, char*);
int ch_CreateMesh(void*, char*, void*);
void ch_StartLoopingAnimation(void*, void*);
void d3_SetObjectAngle(void*, void*);
char* d3_CreateSceneModelObject(int, void*, void*, char*);
char SelectTextureSet(void*, void*, unsigned char, char);
int ch_AttachTransport(void*, void*);
void ch_SetVisible(void*, int);
int init_EnsureObjektSceneContext(char*);
int init_AllocateGebaeudeSceneSlot(char*);

/* Reads the saved figure records, turns the saved action and stock ids back
 * into pointers and builds the meshes again. */
/* ADDRESS: GOLDTL 0x005238c0 */
/* ADDRESS: GOLD 0x0051e930 */
/* ADDRESS: GOLDDETL 0x0050cb90 */
/* ADDRESS: GOLDDE 0x0051e900 */
int ls_LoadCharacter(void* stream)
{
	char name[128];
	char path[260];
	char text[260];
	char* e;
	char* rec;
	char* p;
	unsigned short* found;
	OBJECT_INSTANCE* alloc;
	unsigned int** list;
	unsigned int* u;
	int count;
	int total;
	int i;
	int n;
	int v;
	int tex;
	unsigned char t;

	found = 0;
	alloc = 0;
	count = 0;
	total = d3_CurrentContextIndex;
	if (!ls_ReadVfsDataChecked(&count, 4, 1, stream)) {
		return 0;
	}
	i = 0;
	if (count > 0) {
		do {
			e = (char*) ls_ReadCharacterRecord(stream);
			*(char**) (e + 0x12c) = (char*) gm_LookupEntityRecordById(*(unsigned int*) (e + 0x12c));
			i++;
		} while (i < count);
	}
	if (!ls_ReadVfsDataChecked(&count, 4, 1, stream)) {
		return 0;
	}
	i = 0;
	if (count > 0) {
		do {
			e = (char*) ls_ReadCharacterRecord(stream);
			*(unsigned short**) (e + 0x12c) = gm_QueryEntities(0, 2, 7, 1, *(unsigned int*) (e + 0x12c));
			i++;
		} while (i < count);
	}
	list = (unsigned int**) ch_Storage.ch_CharacterSlots;
	do {
		rec = (char*) *list;
		if (rec != 0) {
			alloc = 0;
			found = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (rec + 0x2c));
			if (found != 0) {
				alloc = (OBJECT_INSTANCE*)
					gm_QueryEntities(*(unsigned int*) ((char*) found + 0x5d), 2, 6, 1, *(unsigned int*) (rec + 0x30));
				if (alloc != 0 && alloc->type.s16 != 0xfd) {
					v = init_EnsureObjektSceneContext((char*) alloc);
				}
				else {
					v = init_AllocateGebaeudeSceneSlot((char*) found);
				}
			}
			else {
				v = 0;
			}
			d3_SelectSceneContext(v, 1);
			sprintf(name, "%s_%s", rec + 0x170, rec + 0x130);
			if (strstr(name, "hozfaeller") != 0) {
				sprintf(name, "holzfaeller_%s", rec + 0x130);
			}
			sprintf(path, "*%s.bgf", name);
			strupr(path);
			if (vfs_ResolvePath(path, vfs_RootDir, vfs_RootDir, text) == 0) {
				p = *(char**) (rec + 0x12c);
				*(p + 0x1f4) = 0;
				strcpy(rec + 0x170, (char*) (gm_SelectEntityHeadSet(*(unsigned short*) p) + 4));
				p = strrchr(rec + 0x170, '_');
				if (p != 0) {
					strcpy(rec + 0x130, p + 1);
					*p = 0;
				}
				sprintf(name, "%s_%s", rec + 0x170, rec + 0x130);
			}
			ch_CreateMesh(rec, name, rec + 0x38);
			if (found != 0) {
				*(unsigned int*) (rec + 0x2c) = *(unsigned int*) ((char*) found + 1);
			}
			if (alloc != 0) {
				*(unsigned int*) (rec + 0x30) = alloc->entity_id.u32;
			}
			if (*(int*) (rec + 0x34) != 0) {
				if (rec[0x1a8] != 0) {
					ch_SetBodyAttachment(rec, 2, rec + 0x1a8);
				}
				if (rec[0x1e8] != 0) {
					p = strrchr(rec + 0x1e8, '_');
					if (p != 0) {
						*p = 0;
					}
					ch_StartLoopingAnimation(rec, rec + 0x1e8);
				}
				u = *(unsigned int**) (rec + 0x12c);
				if (u != 0 && (unsigned int) u >= (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) &&
					(unsigned int) u < (int) spiel_ActorSlots.g_entity_base) {
					d3_SetObjectAngle(*(char**) (rec + 0x34), rec + 0x48);
					sprintf(*(char**) (rec + 0x34), "sp_%i", u[1]);
					*(unsigned int*) (*(char**) (rec + 0x34) + SCENE_OBJECT_ENTITY_ID) = (unsigned int) u;
					*(unsigned int*) (*(char**) (rec + 0x34) + 0x48) = (unsigned int) *(unsigned short*) u | 0x3000000;
					*(unsigned int*) ((char*) u + 0x184) = (unsigned int) rec;
					if (*(char**) ((char*) u + 0x17c) != 0) {
						*((char*) u + 0x180) = **(char**) ((char*) u + 0x17c);
					}
					ch_UpdateHeldObjectAttachment((char*) u);
				}
				else if (*(unsigned int**) (rec + 0x12c) != 0) {
					d3_BindEntitySceneObject(*(char**) (rec + 0x34), (unsigned char*) u, 1);
					sprintf(*(char**) (rec + 0x34), "sp_%i", *(unsigned int*) ((char*) u + 2));
					*(unsigned int*) ((char*) u + 0x3b) = (unsigned int) rec;
					if (*(unsigned short*) u == 0x134) {
						found =
							(unsigned short*) d3_CreateSceneModelObject(0, rec + 0x38, rec + 0x48, "ob_KARREN_klein");
					}
					else if (*(unsigned short*) u == 0x135) {
						found =
							(unsigned short*) d3_CreateSceneModelObject(0, rec + 0x38, rec + 0x48, "ob_KARREN_mittel");
					}
					else if (*(unsigned short*) u == 0x136) {
						found =
							(unsigned short*) d3_CreateSceneModelObject(0, rec + 0x38, rec + 0x48, "ob_KARREN_GROSS");
					}
					else {
						found = 0;
					}
					if (found != 0) {
						e = (char*) gm_ResolveEntityOwnerBuilding((short*) u);
						if (e != 0 && *(int*) (e + 0x54) != 0 &&
							(*(unsigned char*) (e + 2) == 5 || *(unsigned char*) (e + 2) == 6 ||
							 *(unsigned char*) (e + 2) == 7)) {
							*(unsigned char*) &tex = *(unsigned char*) (e + 0x54) + 0x67;
						}
						else {
							*(unsigned char*) &tex = 0;
						}
						SelectTextureSet(found, *(void**) ((char*) found + 0x1cc), tex, 1);
						ch_AttachTransport(rec, found);
#if defined(REBREW_GOLD)
						((SCENE_OBJECT_VIEW*) found)->pick_mask = 1;
#else
						((SCENE_OBJECT_VIEW*) found)->pick_mask.s32 = 1;
#endif
						d3_BindEntitySceneObject((char*) found, (unsigned char*) u, 1);
					}
				}
				if ((*(unsigned char*) (rec + 0x8c) & 0x20) != 0) {
					ch_SetVisible(rec, 0);
				}
			}
		}
		list++;
	} while ((int) list < (int) (ch_Storage.ch_CharacterSlots + 0x300));
	d3_SelectSceneContext(total, 1);
	{
		*(unsigned int*) ch_ActionQueuePool = 0;
		n = 0;
		if (ls_FileVersion < 0x10044) {
			count = 0x300;
		}
		else if (ls_FileVersion < 0x10058) {
			count = 0x500;
		}
		else {
			count = 0x7d0;
		}
		i = 0;
		do {
			u = (unsigned int*) (ch_ActionQueuePool + i);
			memset(u, 0, 0x194);
			if (!ls_ReadVfsDataChecked(&t, 1, 1, stream)) {
				return 0;
			}
			*((char*) u + 9) = t;
			if (!ls_ReadVfsDataChecked((char*) u + 0xc, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x14, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x30, 0x20, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x50, 0x20, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0xf0, 0xa0, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x190, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x24, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((char*) u + 0x28, 4, 1, stream)) {
				return 0;
			}
			n++;
			i += 0x194;
		} while (n < count);
	}
	i = 0;
	do {
		u = (unsigned int*) (ch_ActionQueuePool + i * 0x194);
		if (*((unsigned char*) u + 9) != 0) {
			v = ((unsigned int*) ch_Storage.ch_CharacterSlots)[u[5]];
			u[5] = v;
			if (v != 0) {
				v = (int) ch_GetQueueEntryByIndex(u[9]);
				u[9] = v;
				u[10] = (int) ch_GetQueueEntryByIndex(u[10]);
				*u = ((unsigned int*) ch_Storage.ch_ActionDefinitions)[*((unsigned char*) u + 9) * 19];
				u[3] = 0;
				if (v == 0) {
					if (u[5] != 0) {
						if (*(int*) ((char*) u[5] + 0x128) != 0) {
							ch_ClearActionQueue((void*) u[5]);
						}
						*(unsigned int*) ((char*) u[5] + 0x128) = (unsigned int) u;
					}
					else {
						sprintf(
							text,
							"ls_LoadCharacter(): invalid stockptr for action-type:%i (character perhaps created by "
							"script!)",
							*((unsigned char*) u + 9)
						);
						*((char*) u + 9) = 0;
					}
				}
				if (*((unsigned char*) u + 9) == 0x33) {
					e = (char*) gm_StartFilteredEntitySearch(1, 1, u[0xd]);
					if (e != 0) {
						alloc = (OBJECT_INSTANCE*) gm_QueryEntities(*(unsigned int*) (e + 0x5d), 2, 6, 1, u[0xe]);
						if (alloc != 0 && alloc->type.s16 != 0xfd) {
							v = init_EnsureObjektSceneContext((char*) alloc);
						}
						else {
							v = init_AllocateGebaeudeSceneSlot(e);
						}
					}
					else {
						v = 0;
					}
					u[0xc] = v;
					u[0x5c] = v;
				}
				else if (*((unsigned char*) u + 9) == 0x2d) {
					u[0x55] = 0xffffffff;
					u[0x3d] = 0;
				}
			}
			else {
				memset(u, 0, 0x194);
				i++;
				continue;
			}
		}
		if (u[9] == 0xffffffff || u[10] == 0xffffffff) {
			sprintf(
				path,
				"ls_LoadCharacter(): invalid next or prev-action pointer for action-type:%i",
				*((unsigned char*) u + 9)
			);
			u[9] = 0;
			u[10] = 0;
			n = 0;
			do {
				if (*(unsigned int*) (ch_ActionQueuePool + n * 0x194 + 0x28) == (unsigned int) u) {
					*(unsigned int*) (ch_ActionQueuePool + n * 0x194 + 0x28) = 0;
				}
				if (*(unsigned int*) (ch_ActionQueuePool + n * 0x194 + 0x24) == (unsigned int) u) {
					*(unsigned int*) (ch_ActionQueuePool + n * 0x194 + 0x24) = 0;
				}
				n++;
			} while (n < 2000);
			memset(u, 0, 0x194);
		}
		i++;
	} while (i < 2000);
	return 1;
}
#endif

/* ls_LoadTownData: two-phase save load.  Phase 1 walks the per-player
 * building-slot table (0x1009b768, stride 0x2a90): 4 header dwords, then
 * `count` (default 0x3e) records of 0x80 bytes.  Phase 2 walks the town
 * records (0x100a8c88, stride 0x2f4) with name/timestamps/flags/population/
 * resource pairs/political state.
 *
 * Byte-match note: RELOC, 1361/1361.  The
 * count-read is MSVC6-split: `&count` lands in the dead file-arg slot
 * (lea [esp+0x18]) while the phase-1 loop bound reloads the 0x3e copy at
 * [esp+0x10]; the read value is dead, exactly as in the reference build.
 * Phase 1 needs the derived-sub-pointer forms (`hdr = ptr - 8`,
 * `r = inner - 8`) so MSVC6 folds them back into single-base lea [ebx-8]/
 * [edi-8] addressing instead of normalizing extra induction bases; the
 * outer loop variable must be an `int` (signed `jl` bound compare).
 * Phase 2 needs a `while` loop (the `for` form miscompiles: stride 0x5e8
 * instead of 0x2f4, skipping records) with an `int` loop variable (signed
 * `jl` bound compare, as in the reference) and the reads anchored on the
 * derived `q = ptr2 - 8`; ptr2 then stays memory-resident (arg-slot
 * induction, `mov ebx,[esp+0x18]` reload at the head) matching the
 * reference.
 *
 * Phase 2 uses TWO bases, matching the reference: the head reads (through
 * ptr2+0x21) stay on `q = ptr2 - 8`, and everything from the second
 * 10x8 loop onward moves to `b = ptr2 - 0x48`, which the reference holds
 * in ebp for the rest of the record (`lea edi,[ebp+0xb4]`,
 * `lea eax,[ebp+0x104]`, `add ebp,0x2ec` for the final version-gated
 * read).  Anchoring that tail on `q` instead cost 25 matches and 19 bytes.
 *
 * Every phase-2 read from the second 10x8 loop onward used to sit 0x10 too
 * high (b+0xc4 where the reference reads b+0xb4, through b+0x2fc against
 * b+0x2ec).  That was a real read-offset bug, not just a byte mismatch: the
 * reference's record layout is contiguous, the first 10x8 loop ending at
 * b+0xb4 exactly where the second begins (`lea edi,[ebp+0xb4]` at
 * 0x10013dfb, `add ebp,0x2ec` at 0x10014025).  Corrected, 727 -> 729.
 *
 * What closed the remaining edi<->ebx role swap (729 -> RELOC): `inner` and
 * `i` were function-scope locals shared by the phase-1 and phase-2 loops.
 * That shared residency pinned phase 2's record base into ebx instead of the
 * reference's edi, shifting every instruction from 174 on.  Declaring a
 * separate `inner`/`i` pair inside each of the two loop bodies freed the
 * register and the tail fell out with the reference's roles: 729 -> 1290.
 * The seven phase-2 sub-loops then needed the reference's statement order,
 * counter zeroed before the pointer is set up and incremented before the
 * pointer advances, which the `do { } while (i < N)` form emits: 1290 ->
 * 1357.  The last four bytes were the first 10x8 loop's latch, fixed by
 * moving its `inner += 8` into the `for` third clause so the increment pairs
 * with the counter: 1357 -> 1361/1361, RELOC.
 *
 * All 46 `~~` operands resolved: the only call target is 0x10012440
 * (ls_ReadVfsDataChecked, db/server.dll_functions.csv) and the only global
 * is 0x1002d4ec (g_file_version, rebrew_globals.h:18). */

#if defined(REBREW_SERVER) /* the clients link their own twin of this function */
/* ADDRESS: SERVER 0x10013b10 */
/* ADDRESS: SERVERDE 0x10012810 */
int ls_LoadTownData(void* file)
{
	int count;
	int building_slot_cursor;
	int town_record_cursor;
	void* stream_context;
#if defined(REBREW_SERVERDE)
	char* record_cursor;
	int record_index;
#endif

	stream_context = (void*) file;
	count = 0x3e;
	if (ls_FileVersion >= 0x10048) {
		if (!ls_ReadVfsDataChecked(&count, 4, 1, stream_context)) {
			return 0;
		}
	}

	for (building_slot_cursor = (int) spiel_MarketCoreArea.gm_SeasonTable + 8;
		 building_slot_cursor < (int) spiel_MarketCoreArea.gm_SeasonTable + 0xd4d8;
		 building_slot_cursor += 0x2a90) {
#if !defined(REBREW_SERVERDE)
		char* record_cursor;
		int record_index;
#endif
		char* building_slot_header = (char*) (building_slot_cursor - 8);
		if (!ls_ReadVfsDataChecked(building_slot_header, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(building_slot_header + 4, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(building_slot_header + 8, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(building_slot_header + 0xc, 4, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		if (count > 0) {
			record_cursor = (char*) (building_slot_cursor + 0x10);
			do {
				char* building_record = record_cursor - 8;
				if (!ls_ReadVfsDataChecked(building_record, 2, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 4, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 8, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0xc, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x20, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x24, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x30, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x34, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x38, 4, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x3c, 2, 1, stream_context)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(building_record + 0x2c, 4, 1, stream_context)) {
					return 0;
				}
				record_index++;
				record_cursor += 0x80;
			} while (record_index < count);
		}
	}

	town_record_cursor = (int) gm_TownBaseBlock.gm_TownTable + 0x48;
	while (town_record_cursor < (int) gm_TownBaseBlock.gm_TownTable + 0xc18) {
#if defined(REBREW_SERVERDE)
		char* town_record_prefix = (char*) (town_record_cursor - 8);
		char* town_record_base = (char*) (town_record_cursor - 0x48);
#else
		char* town_record_prefix = (char*) (town_record_cursor - 8);
		char* town_record_base = (char*) (town_record_cursor - 0x48);
		char* record_cursor;
		int record_index;
#endif

		if (!ls_ReadVfsDataChecked(town_record_prefix - 0x40, 0x20, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix, 8, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 8, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0xc, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x10, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x14, 2, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x18, 8, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x20, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_prefix + 0x21, 1, 1, stream_context)) {
			return 0;
		}

#if defined(REBREW_SERVERDE)
		record_index = 0;
		record_cursor = (char*) (town_record_cursor + 0x1c);
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 8, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 8;
		} while (record_index < 10);
#else
		record_cursor = (char*) (town_record_cursor + 0x1c);
		for (record_index = 0; record_index < 10; record_index++, record_cursor += 8) {
			if (!ls_ReadVfsDataChecked(record_cursor, 8, 1, stream_context)) {
				return 0;
			}
		}
#endif

		record_index = 0;
		record_cursor = town_record_base + 0xb4;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 8, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 8;
		} while (record_index < 10);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x104, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x105, 1, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		record_cursor = town_record_base + 0x108;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 4, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 4;
		} while (record_index < 4);

		record_index = 0;
		record_cursor = town_record_base + 0x118;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 4, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 4;
		} while (record_index < 4);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x128, 4, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		record_cursor = town_record_base + 0x12c;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 1, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor++;
		} while (record_index < 0xb);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x137, 1, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		record_cursor = town_record_base + 0x138;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 1, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor++;
		} while (record_index < 7);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x13f, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x140, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x141, 1, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x142, 1, 1, stream_context)) {
			return 0;
		}

		record_index = 0;
		record_cursor = town_record_base + 0x144;
		do {
			if (!ls_ReadVfsDataChecked(record_cursor, 0x12, 1, stream_context)) {
				return 0;
			}
			record_index++;
			record_cursor += 0x12;
		} while (record_index < 8);

		if (!ls_ReadVfsDataChecked(town_record_base + 0x1d4, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x1d8, 4, 1, stream_context)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record_base + 0x1dc, 0xd0, 1, stream_context)) {
			return 0;
		}

		if (ls_FileVersion >= 0x10037) {
			if (!ls_ReadVfsDataChecked(town_record_base + 0x2ec, 8, 1, stream_context)) {
				return 0;
			}
		}

		town_record_cursor += 0x2f4;
	}

	return 1;
}
#else
int txt_FindEntryIndex(const char* name);

/* ADDRESS: GOLDTL 0x00524040 */
/* ADDRESS: GOLD 0x0051f0b0 */
/* ADDRESS: GOLDDETL 0x0050d310 */
/* ADDRESS: GOLDDE 0x0051f080 */
int ls_LoadTownData(void* stream)
{
	char town_info_text_key[256];
	int season_entry_count;
	int town_header_cursor;
	int season_cursor_or_text_index;

	season_entry_count = 0x3e;
	if (ls_FileVersion >= 0x10048) {
		if (!ls_ReadVfsDataChecked(&season_entry_count, 4, 1, stream)) {
			return 0;
		}
	}

	for (season_cursor_or_text_index = (int) spiel_MarketCoreArea.gm_SeasonTable + 8;
		 season_cursor_or_text_index < (int) spiel_MarketCoreArea.gm_SeasonTable + 0xd4d8;
		 season_cursor_or_text_index += 0x2a90) {
		char* record_field_cursor;
		int i;
		char* season_header;

		season_header = (char*) (season_cursor_or_text_index - 8);
		if (!ls_ReadVfsDataChecked(season_header, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(season_header + 4, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(season_header + 8, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(season_header + 0xc, 4, 1, stream)) {
			return 0;
		}

		i = 0;
		if (season_entry_count > 0) {
			record_field_cursor = (char*) (season_cursor_or_text_index + 0x10);
			do {
				char* season_entry;

				season_entry = record_field_cursor - 8;
				if (!ls_ReadVfsDataChecked(season_entry, 2, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 4, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 8, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0xc, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x20, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x24, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x30, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x34, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x38, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x3c, 2, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x2c, 4, 1, stream)) {
					return 0;
				}
				i++;
				record_field_cursor += 0x80;
			} while (i < season_entry_count);
		}
	}

	town_header_cursor = (int) (gm_TownBaseBlock.gm_TownTable + 0x48);
	while (town_header_cursor < (int) (gm_TownBaseBlock.gm_TownTable + 0xc18)) {
		char* town_position_fields;
		char* town_record;
		char* record_field_cursor;
		int i;

		town_position_fields = (char*) (town_header_cursor - 8);
		town_record = (char*) (town_header_cursor - 0x48);
		if (!ls_ReadVfsDataChecked(town_position_fields - 0x40, 0x20, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields, 8, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 8, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0xc, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x10, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x14, 2, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x18, 8, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x20, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x21, 1, 1, stream)) {
			return 0;
		}

		i = 0;
		record_field_cursor = (char*) (town_header_cursor + 0x1c);
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 8, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 8;
		} while (i < 10);

		i = 0;
		record_field_cursor = town_record + 0xb4;
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 8, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 8;
		} while (i < 10);

		if (!ls_ReadVfsDataChecked(town_record + 0x104, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x105, 1, 1, stream)) {
			return 0;
		}

		i = 0;
		record_field_cursor = town_record + 0x108;
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 4, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 4;
		} while (i < 4);

		i = 0;
		record_field_cursor = town_record + 0x118;
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 4, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 4;
		} while (i < 4);

		if (!ls_ReadVfsDataChecked(town_record + 0x128, 4, 1, stream)) {
			return 0;
		}

		for (i = 0; i < 0xb; i++) {
			if (!ls_ReadVfsDataChecked(town_record + 0x12c + i, 1, 1, stream)) {
				return 0;
			}
		}

		if (!ls_ReadVfsDataChecked(town_record + 0x137, 1, 1, stream)) {
			return 0;
		}

		for (i = 0; i < 7; i++) {
			if (!ls_ReadVfsDataChecked(town_record + 0x138 + i, 1, 1, stream)) {
				return 0;
			}
		}

		if (!ls_ReadVfsDataChecked(town_record + 0x13f, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x140, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x141, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x142, 1, 1, stream)) {
			return 0;
		}

		i = 0;
		record_field_cursor = town_record + 0x144;
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 0x12, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 0x12;
		} while (i < 8);

		if (!ls_ReadVfsDataChecked(town_record + 0x1d4, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x1d8, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x1dc, 0xd0, 1, stream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10037) {
			if (!ls_ReadVfsDataChecked(town_record + 0x2ec, 8, 1, stream)) {
				return 0;
			}
		}
		town_header_cursor += 0x2f4;
	}

	sprintf(town_info_text_key, "_STADTAUSWAHL_%s_INFO+0", gm_TownBaseBlock.gm_TownTable);
	strupr(town_info_text_key);
	season_cursor_or_text_index = txt_FindEntryIndex(town_info_text_key);
	if (season_cursor_or_text_index != -1) {
		int delta;
		char* s;
		char c;

		delta = (int) (gm_TownBaseBlock.gm_TownTable + 0x20);
		s = txt_TextTable.txt_TextEntries[season_cursor_or_text_index];
		delta = delta - (int) s;
		do {
			c = *s;
			*(char*) ((int) s + delta) = c;
			s++;
		} while (c != 0);
		return 1;
	}
	{
		char* s;
		char* d;

		s = gm_TownBaseBlock.gm_TownTable;
		d = s + 0x20;
		strcpy(d, s);
	}
	return 1;
}
#endif

/* Reads the two 768x768 relation matrices of a savegame (256 or 512 rows in
 * older versions). The server never calls it, so /OPT:REF discards it there. */
/* ADDRESS: GOLDTL 0x00524610 */
/* ADDRESS: GOLD 0x0051f680 */
/* ADDRESS: GOLDDETL 0x0050d8e0 */
/* ADDRESS: GOLDDE 0x0051f650 */
int ls_LoadGameMatrices(void* stream_ctx)
{
	int n;
	int i;
	int j;

	if (ls_FileVersion < 0x1003a) {
		n = 0x100;
	}
	else {
		n = ls_FileVersion < 0x10042 ? 0x200 : 0x300;
	}
	for (j = 0; j < n; j++) {
		for (i = 0; i < n; i++) {
			if (ls_ReadVfsDataChecked(
					&((char*) spiel_DiplomacyRecords.gm_EntityRelationMatrix)[j * 0x300 + i],
					1,
					1,
					stream_ctx
				) == 0) {
				return 0;
			}
		}
	}
	if (ls_FileVersion >= 0x10036) {
		for (j = 0; j < n; j++) {
			for (i = 0; i < n; i++) {
				if (ls_ReadVfsDataChecked(
						&((char*) spiel_DiplomacyDeltaStore.gm_RelationDeltaMatrix)[j * 0x300 + i],
						1,
						1,
						stream_ctx
					) == 0) {
					return 0;
				}
			}
		}
	}
	return 1;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x005246e0 */
/* ADDRESS: GOLD 0x0051f750 */
/* ADDRESS: GOLDDETL 0x0050d9b0 */
/* ADDRESS: GOLDDE 0x0051f720 */
unsigned int ls_LoadStatsAndCrimeGrid(unsigned int stream)
{
	int entryIndex;
	int gridColumn;
	int value;

	value = 0;
	if (!ls_ReadVfsDataChecked((void*) &sim_Globals.gm_CityStatsBuffer, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0x4)), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0x8)), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(
			(void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0x4),
			4,
			1,
			(void*) stream
		)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(
			(void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0x8),
			4,
			1,
			(void*) stream
		)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(
			(void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0xc),
			4,
			1,
			(void*) stream
		)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(
			(void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0x10),
			4,
			1,
			(void*) stream
		)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(
			(void*) ((int) &(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc)) + 0x14),
			4,
			1,
			(void*) stream
		)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0x24)), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_CityPopulationSlope, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) &sim_Globals.gm_LastCityPopTime, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &sim_Globals.gm_LastCityPopTime + 0x4), 2, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &sim_Globals.gm_LastCityPopTime + 0x6), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &sim_Globals.gm_LastCityPopTime + 0xa), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_CityPopulation, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_TargetCityPopulation, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(sim_Globals.gm_DisasterState, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(sim_Globals.gm_DisasterState + 0x4, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(sim_Globals.gm_DisasterState + 0x8, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(sim_Globals.gm_DisasterState + 0xc, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(sim_Globals.gm_DisasterState + 0x10, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(sim_Globals.gm_DisasterState + 0x14, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(sim_Globals.gm_DisasterState + 0x18, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(sim_Globals.gm_DisasterState + 0x1c, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(sim_Globals.gm_DisasterState + 0x20, 4, 1, (void*) stream)) {
		return 0;
	}
	for (entryIndex = 0; entryIndex < 16; entryIndex++) {
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[entryIndex].a, 4, 1, (void*) stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[entryIndex].b, 4, 1, (void*) stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[entryIndex].missing_residence_rate, 4, 1, (void*) stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[entryIndex].d, 4, 1, (void*) stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[entryIndex].city_population, 4, 1, (void*) stream)) {
			return 0;
		}
	}
	if (!ls_ReadVfsDataChecked((void*) &sim_Globals.gm_RoundTaxStatHistory, 0x44, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &sim_Globals.gm_RoundTaxStatHistory + 0x44), 0x44, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &sim_Globals.gm_RoundTaxStatHistory + 0x88), 0x44, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &sim_Globals.gm_RoundTaxStatHistory + 0xcc), 0x44, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &sim_Globals.gm_RoundTaxStatHistory + 0x110), 0x44, 1, (void*) stream)) {
		return 0;
	}
	for (entryIndex = 0; entryIndex < 8; entryIndex++) {
		for (gridColumn = 0; gridColumn < 8; gridColumn++) {
			if (!ls_ReadVfsDataChecked(
					&((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[entryIndex][gridColumn].demand,
					2,
					1,
					(void*) stream
				)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(
					&((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[entryIndex][gridColumn].supply,
					2,
					1,
					(void*) stream
				)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(
					(char*) &((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[entryIndex][gridColumn] +
						CRIME_GRID_PATROL_CANDIDATE_OFFSET,
					1,
					1,
					(void*) stream
				)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(
					(char*) &((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[entryIndex][gridColumn] +
						CRIME_GRID_SAVED_STATE_OFFSET,
					4,
					1,
					(void*) stream
				)) {
				return 0;
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00524b40 */
/* ADDRESS: GOLD 0x0051fbb0 */
/* ADDRESS: GOLDDETL 0x0050de10 */
/* ADDRESS: GOLDDE 0x0051fb80 */
int ls_ReloadAvatarStatesWrapper(void* stream)
{
	return ls_LoadAvatarStates(stream);
}

/* ADDRESS: GOLDTL 0x00524b50 */
/* ADDRESS: GOLD 0x0051fbc0 */
/* ADDRESS: GOLDDETL 0x0050de20 */
/* ADDRESS: GOLDDE 0x0051fb90 */
int ls_LoadActionsAndEvents(void* S)
{
	HE_ACTION* action;
	Deal* deal;
	int* p;
	int cnt;
	int c2;
	int i;
	int j;

	he_FreeAllActions();
	if (!ls_ReadVfsDataChecked(&cnt, 4, 1, S)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&c2, 4, 1, S)) {
		return 0;
	}
	he_LastEventSlot = 0;
	he_MaxActiveEventIndex = 0;
	for (he_State.he_ActiveActionCount = 0; he_State.he_ActiveActionCount < cnt; he_State.he_ActiveActionCount++) {
		action = &he_State.he_ActionSlots[he_State.he_ActiveActionCount];
		if (!ls_ReadVfsDataChecked(&action->kind, 1, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->serial, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->house, 2, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->owner, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->target_entity_id, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(action->request_params, 0x30, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(action->position, 0x0e, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(action->due_time, 0x0e, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(action->last_update_time, 0x0e, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->action_state, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&action->flags, 1, 1, S)) {
			return 0;
		}
		if (ls_FileVersion >= 0x1002f) {
			for (j = 0; j < 8; j++) {
				if (!ls_ReadVfsDataChecked(&action->actor_entity_ids[j], 4, 1, S)) {
					return 0;
				}
			}
		}
		action->data = 0;
		action->data_size = 0;
		if (!ls_ReadVfsDataChecked(&action->data_size, 4, 1, S)) {
			return 0;
		}
		if (action->data_size != 0) {
			action->data = m_alloc(0x400, "messagebox");
			if (!ls_ReadVfsDataChecked(action->data, action->data_size, 1, S)) {
				return 0;
			}
		}
		if (action->kind == 12) {
			if (!ls_ReadVfsDataChecked(action->request_payload, c2, 1, S)) {
				return 0;
			}
			*(void**) (action->request_payload + 0x10) = m_alloc(0x58, "f3_alwin_t:d");
		}
		else if (action->kind == 13) {
			if (!ls_ReadVfsDataChecked(action->request_payload, c2, 1, S)) {
				return 0;
			}
			*(int*) (action->request_payload + 0x10) = -1;
			if (action->action_state == 6) {
				action->request_payload[0x24] = 0;
			}
		}
		else {
			if (!ls_ReadVfsDataChecked(action->request_payload, c2, 1, S)) {
				return 0;
			}
		}
		if (action->flags & 8) {
			he_State.he_ActiveActions[he_MaxActiveEventIndex++] = (unsigned char*) action;
		}
	}
	he_LastEventSlot = he_State.he_ActiveActionCount;
	if (!ls_ReadVfsDataChecked(&cnt, 4, 1, S)) {
		return 0;
	}
	for (i = 0; i < cnt; i++) {
		he_State.he_EventDeals[i].id = 0;
		if (!ls_ReadVfsDataChecked(&he_State.he_EventDeals[i].id, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&he_State.he_EventDeals[i].state, 1, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&he_State.he_EventDeals[i].has_amount, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&he_State.he_EventDeals[i].owner, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&he_State.he_EventDeals[i].amount, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&he_State.he_EventDeals[i].pos, 0x0e, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(he_State.he_EventDeals[i].name, 0x80, 1, S)) {
			return 0;
		}
	}
	if (!ls_ReadVfsDataChecked(&cnt, 4, 1, S)) {
		return 0;
	}
	for (j = 0; j < cnt; j++) {
		if (!ls_ReadVfsDataChecked(&he_ApEvents[j].lifetime, 1, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&he_ApEvents[j].subject_slot_index, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&he_ApEvents[j].health_delta, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&he_ApEvents[j].currency_delta, 4, 1, S)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(he_ApEvents[j].name, 0x40, 1, S)) {
			return 0;
		}
	}
	return 1;
}

void gm_AddTime(void*, int, int, int);

/* Reads the 0x114-byte records of cut_Cutscenes from a save stream. Records
 * written by version 0x1003f and later carry a time; older ones get the current
 * game time. */
/* ADDRESS: GOLDTL 0x00524fc0 */
/* ADDRESS: GOLD 0x00520030 */
/* ADDRESS: GOLDDETL 0x0050e290 */
/* ADDRESS: GOLDDE 0x00520000 */
int ls_LoadCutscenes(void* saveStream)
{
	char legacyStateBuffer[0x1000];
	CUTSCENE_SLOT_RECORD* cutsceneRecord;
	int savedCutsceneCount;
	int cutsceneIndex;
	int participantIndex;

	if (!ls_ReadVfsDataChecked(&savedCutsceneCount, 4, 1, saveStream)) {
		return 0;
	}
	cutsceneIndex = 0;
	if (savedCutsceneCount <= 0) {
		return 1;
	}
	cutsceneRecord = (CUTSCENE_SLOT_RECORD*) cut_Cutscenes;
	for (; cutsceneIndex < savedCutsceneCount; cutsceneIndex++, cutsceneRecord++) {
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->cutscene_id, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->type, 1, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->field14, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->field26, 1, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->participant_count, 1, 1, saveStream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10059) {
			if (!ls_ReadVfsDataChecked(&cutsceneRecord->participant_entity_ids[0], 4, 0x10, saveStream)) {
				return 0;
			}
		}
		else {
			if (!ls_ReadVfsDataChecked(legacyStateBuffer, 0x40, 0x10, saveStream)) {
				return 0;
			}
			for (participantIndex = 0; participantIndex < 16; participantIndex++) {
				cutsceneRecord->participant_entity_ids[participantIndex] = ((int*) legacyStateBuffer)[participantIndex];
			}
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->field74, 1, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->field7c[0], 0x98, 1, saveStream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x1003f) {
			if (!ls_ReadVfsDataChecked(&cutsceneRecord->saved_game_time[0], 0xe, 1, saveStream)) {
				return 0;
			}
		}
		else {
			*(pos14_7f4c00*) (&cutsceneRecord->saved_game_time[0]) = gm_ClockTimestampNow;
			gm_AddTime(&cutsceneRecord->saved_game_time[0], cutsceneIndex + 1, 0, 0);
		}
		if (ls_FileVersion >= 0x10040) {
			if (!ls_ReadVfsDataChecked(&cutsceneRecord->field0c, 4, 1, saveStream)) {
				return 0;
			}
		}
		else {
			cutsceneRecord->field0c = -1;
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x005251c0 */
/* ADDRESS: GOLD 0x00520230 */
/* ADDRESS: GOLDDETL 0x0050e490 */
/* ADDRESS: GOLDDE 0x00520200 */
int ls_LoadHistoryState(void* file)
{
	int savedRelativeOffset;
	int entryIndex;
	int pairIndex;

	if (!ls_ReadVfsDataChecked(&(*(unsigned char*) &hst_HistoryTextActive), 1, 1, file)) {
		return 0;
	}
	hst_LoadHistoryText();
	if (!ls_ReadVfsDataChecked(&savedRelativeOffset, 4, 1, file)) {
		return 0;
	}
	hst_HistoryTextCursor = hst_HistoryTextBase + savedRelativeOffset;
	if (!ls_ReadVfsDataChecked(&savedRelativeOffset, 4, 1, file)) {
		return 0;
	}
	hst_DueEventReadOffset = hst_DueEventStartOffset + savedRelativeOffset;
	for (entryIndex = 0; entryIndex < 16; entryIndex++) {
		if (!ls_ReadVfsDataChecked(
				&((unsigned char*) hst_text_Storage.hst_EventHistoryFlags)[entryIndex],
				1,
				1,
				file
			)) {
			return 0;
		}
	}
	for (entryIndex = 0; entryIndex < 4; entryIndex++) {
		if (!ls_ReadVfsDataChecked(&((Group*) hst_text_Storage.hst_HistoryGroups)[entryIndex].enabled, 4, 1, file)) {
			return 0;
		}
		for (pairIndex = 0; pairIndex < 8; pairIndex++) {
			if (!ls_ReadVfsDataChecked(
					&((Group*) hst_text_Storage.hst_HistoryGroups)[entryIndex].pairs[pairIndex].entity_id,
					4,
					1,
					file
				)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(
					&((Group*) hst_text_Storage.hst_HistoryGroups)[entryIndex].pairs[pairIndex].context_index,
					4,
					1,
					file
				)) {
				return 0;
			}
		}
	}
	return 1;
}

#pragma pack(push, 1)
typedef struct CMD_QUEUE_NODE_99 {
	unsigned char type;
	char packet_fields[0x90];
	struct CMD_QUEUE_NODE_99* prev;
	struct CMD_QUEUE_NODE_99* next;
} CMD_QUEUE_NODE_99;
#pragma pack(pop)
/* SIZE 0x99 */

/* Loads cm_CommandQueuePool and cm_ClientPacketPool from a save stream and
 * turns the stored link indices back into addresses. */
/* ADDRESS: GOLDTL 0x005252d0 */
/* ADDRESS: GOLD 0x00520340 */
/* ADDRESS: GOLDDETL 0x0050e5a0 */
/* ADDRESS: GOLDDE 0x00520310 */
int ls_LoadCommandQueue(void* queueStream)
{
	char* record_cursor;
	int stored_index_or_count;
	int entry_index;

	for (record_cursor = (char*) command_FrontStore.cm_CommandQueuePool + 0x91;
		 (int) record_cursor < (int) command_FrontStore.cm_CommandQueuePool + 0x132091;
		 record_cursor += 0x99) {
		if (!ls_ReadVfsDataChecked(record_cursor - 0x91, 0x99, 1, queueStream)) {
			goto read_failed;
		}
		if (*(int*) record_cursor == -1) {
			*(int*) record_cursor = 0;
		}
		else {
			*(int*) record_cursor =
				(int) &((CMD_QUEUE_NODE_99*) command_FrontStore.cm_CommandQueuePool)[*(int*) record_cursor];
		}
		if (*(int*) (record_cursor + 4) == -1) {
			*(int*) (record_cursor + 4) = 0;
		}
		else {
			*(int*) (record_cursor + 4) =
				(int) &((CMD_QUEUE_NODE_99*) command_FrontStore.cm_CommandQueuePool)[*(int*) (record_cursor + 4)];
		}
	}
	if (!ls_ReadVfsDataChecked(&stored_index_or_count, 4, 1, queueStream)) {
	read_failed:
		return 0;
	}
	if (stored_index_or_count == -1) {
		command_FrontStore.cm_CommandQueueHead = 0;
	}
	else {
		command_FrontStore.cm_CommandQueueHead =
			(char*) &((CMD_QUEUE_NODE_99*) command_FrontStore.cm_CommandQueuePool)[stored_index_or_count];
	}
	entry_index = 0;
	if (!ls_ReadVfsDataChecked(&stored_index_or_count, 4, 1, queueStream)) {
		return 0;
	}
	if (stored_index_or_count == -1) {
		command_FrontStore.cm_CommandQueueFreeHead = 0;
	}
	else {
		command_FrontStore.cm_CommandQueueFreeHead =
			(char*) &((CMD_QUEUE_NODE_99*) command_FrontStore.cm_CommandQueuePool)[stored_index_or_count];
	}
	stored_index_or_count = (ls_FileVersion >= 0x1003c) ? 0x8000 : 0x2000;
	for (record_cursor = (char*) command_StatusBlock.cm_CommandStatusQueue + 2;
		 (int) record_cursor < (int) command_StatusBlock.cm_CommandStatusQueue + 0x50002;
		 record_cursor += 0xa) {
		*(int*) (record_cursor + 4) = 0;
		*(int*) record_cursor = -1;
		*(record_cursor - 2) = 1;
	}
	if (stored_index_or_count > 0) {
		for (; entry_index < stored_index_or_count; entry_index++) {
			if (!ls_ReadVfsDataChecked(&command_StatusBlock.cm_ClientPacketPool[entry_index], 0x99, 1, queueStream)) {
				return 0;
			}
			if ((int) command_StatusBlock.cm_ClientPacketPool[entry_index].prev == -1) {
				command_StatusBlock.cm_ClientPacketPool[entry_index].prev = 0;
			}
			else {
				command_StatusBlock.cm_ClientPacketPool[entry_index].prev =
					&command_StatusBlock
						 .cm_ClientPacketPool[(int) command_StatusBlock.cm_ClientPacketPool[entry_index].prev];
			}
			if ((int) command_StatusBlock.cm_ClientPacketPool[entry_index].next == -1) {
				command_StatusBlock.cm_ClientPacketPool[entry_index].next = 0;
			}
			else {
				command_StatusBlock.cm_ClientPacketPool[entry_index].next =
					&command_StatusBlock
						 .cm_ClientPacketPool[(int) command_StatusBlock.cm_ClientPacketPool[entry_index].next];
			}
		}
	}
	entry_index = 0;
	if (!ls_ReadVfsDataChecked(&stored_index_or_count, 4, 1, queueStream)) {
		return 0;
	}
	if (stored_index_or_count == -1) {
		command_StatusBlock.cm_ClientPacketQueueHead = 0;
	}
	else {
		command_StatusBlock.cm_ClientPacketQueueHead = &command_StatusBlock.cm_ClientPacketPool[stored_index_or_count];
	}
	if (!ls_ReadVfsDataChecked(&command_StatusBlock.cm_CommandTick, 4, 1, queueStream)) {
		return 0;
	}
	stored_index_or_count = (ls_FileVersion >= 0x1003c) ? 0x8000 : 0x2000;
	if (entry_index < stored_index_or_count) {
		for (record_cursor = (char*) command_StatusBlock.cm_CommandStatusQueue; entry_index < stored_index_or_count;
			 entry_index++, record_cursor += 0xa) {
			if (!ls_ReadVfsDataChecked(record_cursor, 0xa, 1, queueStream)) {
				return 0;
			}
		}
		entry_index = 0;
	}
	if (!ls_ReadVfsDataChecked(&command_StatusBlock.cm_CommandSyncStart, 4, 1, queueStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&command_FrontStore.cm_CommandSyncEnd, 4, 1, queueStream)) {
		return 0;
	}
	cm_LastEntityId = entry_index;
	if (!ls_ReadVfsDataChecked(&cm_LastEntityId, 4, 1, queueStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&cm_LastBuildingId, 4, 1, queueStream)) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&cm_LastObjectId, 4, 1, queueStream)) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x005255b0 */
/* ADDRESS: GOLD 0x00520620 */
/* ADDRESS: GOLDDETL 0x0050e880 */
/* ADDRESS: GOLDDE 0x005205f0 */
int ls_LoadTabAndWeatherState(void* stream)
{
	int hourIndex;

	if (ls_ReadVfsDataChecked(
			&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_mode,
			4,
			1,
			stream
		) == 0) {
		return 0;
	}
	for (hourIndex = 0; hourIndex < 24; hourIndex++) {
		if (ls_ReadVfsDataChecked(
				&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
					 .samples.weather_effect_strength_by_hour[hourIndex],
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
					 .samples.weather_variant_by_hour[hourIndex],
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
					 .samples.wave_sine_samples[hourIndex],
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4))
					 .samples.wave_cosine_samples[hourIndex],
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
	}
	if (ls_FileVersion >= 0x10050 && ls_LoadWeatherState(stream) != 0 &&
		ls_LoadRenderSlots(stream, ls_FileVersion) != 0) {
		return 1;
	}
	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* RELOC, 491/491. The entity loop indexes from the record base (rec = entity_cursor - */
/* 0x170, positive offsets) so msvc6 keeps the address CSE out of the */
/* null-check; with entity_cursor-relative negative offsets it hoists `lea [esi-4]` above */
/* the `je` and shifts every following byte (187/491). */
/* The list walks need both the target'record_cursor copy-propagation and its eax/ecx */
/* roles, and those are two separate decisions. Guarding on node'record_cursor successor */
/* then walking a second cursor (nxt) that is seeded from node and written */
/* back at the end gives `mov ecx,eax` + `mov eax,[ecx+0x3f]`; walking node */
/* itself gives the same shape with the registers swapped (461/491), and the */
/* original do/while over nxt copy-propagates into `mov eax,[eax+0x3f]` */
/* (488/491). Probed in .scratch/pv3/w3-w6.c. */

/* ADDRESS: SERVER 0x10014070 */
/* ADDRESS: SERVERDE 0x10012d60 */
unsigned int ls_ID2Ptr(void)
{
	int dynamic_entity;
	int existing_entity;
	int static_entity;
	unsigned char* entity_cursor;
	int* id_cursor;
	int i;
	char* record_cursor;
	unsigned int idx;
	void* node;
	void* nxt;
	unsigned char* rec;

	gm_CityEntity = (void*) gm_LookupEntityRecordById((unsigned int) gm_CityEntity);
	if (gm_CityEntity == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x1016,
			"ls_ID2Ptr(): Stadtspieler Id not found",
			1
		);
#endif
		return 0;
	}
	gm_MarketEntity = (char*) gm_StartFilteredEntitySearch(1, 5, 0xa);
	if (ls_FileVersion >= 0x10017) {
		for (id_cursor = (int*) &gm_DuelistEquippedItems;
			 (int) id_cursor < (int) ((char*) &gm_DuelistEquippedItems + 0x20);
			 id_cursor++) {
			*id_cursor = gm_LookupEntityRecordById(*id_cursor);
		}
	}
	for (entity_cursor = (unsigned char*) spiel_ActorSlots.gm_EntitySlotTable + 0x170;
		 (int) entity_cursor < (int) spiel_ActorSlots.gm_EntitySlotTable + 0x65570;
		 entity_cursor += 0x21c) {
		rec = entity_cursor - 0x170;
		if (*(unsigned short*) rec == 0xffff) {
			continue;
		}
		if (*(int*) (rec + 0x16c) == -1) {
			*(int*) (rec + 0x16c) = 0;
		}
		else {
			gm_ResolveEntityById((void**) (rec + 0x16c), 0, 0, *(int*) (rec + 0x16c));
		}
		if (*(int*) (rec + 0x170) == -1) {
			*(int*) (rec + 0x170) = 0;
		}
		else {
			gm_ResolveEntityById((void**) (rec + 0x170), 0, 0, *(int*) (rec + 0x170));
		}
	}
	for (i = 0; i < gm_ActiveObjectCount; i++) {
		record_cursor = (char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43;
		idx = *(unsigned short*) record_cursor;
		if (*(char*) (lpObjektePROT + idx * 64 + idx) == 0x1d) {
			*(int*) (record_cursor + 0x24) = 0;
		}
		if (*(int*) (record_cursor + 6) != -1) {
			if (!gm_ResolveEntityById(
					(void**) &dynamic_entity,
					(void**) &existing_entity,
					(void**) &static_entity,
					*(int*) (record_cursor + 6)
				)) {
#if !defined(REBREW_SERVERDE)
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
					0x1050,
					"ls_ID2Ptr(): Houston, wir haben ein Problem...",
					1
				);
#endif
			}
			else if (dynamic_entity != 0) {
				node = *(void**) (dynamic_entity + 0x5d);
				if (node == 0) {
					*(void**) (dynamic_entity + 0x5d) = record_cursor;
				}
				else {
					if (*(void**) ((char*) node + 0x3f) != 0) {
						nxt = node;
						do {
							nxt = *(void**) ((char*) nxt + 0x3f);
						} while (*(void**) ((char*) nxt + 0x3f) != 0);
						node = nxt;
					}
					*(void**) ((char*) node + 0x3f) = record_cursor;
				}
			}
			else if (existing_entity != 0) {
				node = *(void**) (existing_entity + 0x14);
				if (node == 0) {
					*(void**) (existing_entity + 0x14) = record_cursor;
				}
				else {
					if (*(void**) ((char*) node + 0x3f) != 0) {
						nxt = node;
						do {
							nxt = *(void**) ((char*) nxt + 0x3f);
						} while (*(void**) ((char*) nxt + 0x3f) != 0);
						node = nxt;
					}
					*(void**) ((char*) node + 0x3f) = record_cursor;
				}
			}
			else {
				node = *(void**) (static_entity + 0x178);
				if (node == 0) {
					*(void**) (static_entity + 0x178) = record_cursor;
				}
				else {
					if (*(void**) ((char*) node + 0x3f) != 0) {
						nxt = node;
						do {
							nxt = *(void**) ((char*) nxt + 0x3f);
						} while (*(void**) ((char*) nxt + 0x3f) != 0);
						node = nxt;
					}
					*(void**) ((char*) node + 0x3f) = record_cursor;
				}
			}
		}
	}
	gm_EntitySetField();
	return 1;
}
#else
typedef struct {
	unsigned short id;
	char pad2[0x16a];
	int f16c;
	int f170;
	char pad174[8];
	int f17c;
	char pad180[4];
	int f184;
	char pad188[0x21c - 0x188];
} Ent525670;

int he_StartHandlungSearch(int, int, int);
void d3_UpdateBuildStageMeshes(char*);

/* Relink the world state after loading a savegame: the ids stored in the entity, object, action,
 * deal and command tables become pointers again, the objects are chained to their parents, and the
 * actions with scene state run their handler once. */
/* ADDRESS: GOLDTL 0x00525670 */
/* ADDRESS: GOLD 0x005206e0 */
/* ADDRESS: GOLDDETL 0x0050e940 */
/* ADDRESS: GOLDDE 0x005206b0 */
unsigned int gm_RebuildLoadedReferences(void)
{
	int i;
	int dynamic_entity;
	int existing_instance;
	int savedContext;
	int saved_state;
	int record;
	Ent525670* e;
	OBJECT_INSTANCE* object;
	OBJECT_INSTANCE* child;
	HE_ACTION* action;

	gm_CityEntity = (char*) gm_LookupEntityRecordById((unsigned int) gm_CityEntity);
	if (!gm_CityEntity) {
		return 0;
	}
	gm_MarketEntity = (char*) gm_StartFilteredEntitySearch(1, 5, 10);
	if (ls_FileVersion >= 0x10017) {
		for (i = 0; i < 8; i++) {
			gm_DuelistEquippedItems[i] = (char*) gm_LookupEntityRecordById((unsigned int) gm_DuelistEquippedItems[i]);
		}
	}
	for (i = 0; i < 0x300; i++) {
		e = &((Ent525670*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
		if (e->id != 0xffff) {
			if (e->f16c == -1) {
				e->f16c = 0;
			}
			else {
				gm_ResolveEntityById((void**) &e->f16c, 0, 0, e->f16c);
			}
			if (e->f170 == -1) {
				e->f170 = 0;
			}
			else {
				gm_ResolveEntityById((void**) &e->f170, 0, 0, e->f170);
			}
			if (e->f17c == -1) {
				e->f17c = 0;
			}
			else {
				e->f17c = he_StartHandlungSearch(1, 1, e->f17c);
			}
			e->f184 = 0;
		}
	}
	for (i = 0; i < gm_ActiveObjectCount; i++) {
		object = (OBJECT_INSTANCE*) ((char*) gm_QueryBaseRegistry.lpObjekteINST + i * 0x43);
		if (*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[object->type.u16] == 0x1d) {
			*(int*) ((char*) object + 0x24) = 0;
		}
		if (object->parent_entity_id.s32 != -1) {
			int static_entity;

			if (gm_ResolveEntityById(
					(void**) &dynamic_entity,
					(void**) &existing_instance,
					(void**) &static_entity,
					object->parent_entity_id.s32
				)) {
				if (dynamic_entity) {
					if (!((BUILDING_RECORD*) dynamic_entity)->object_list_head.s32) {
						((BUILDING_RECORD*) dynamic_entity)->object_list_head.s32 = (int) object;
					}
					else {
						child = (OBJECT_INSTANCE*) ((BUILDING_RECORD*) dynamic_entity)->object_list_head.s32;
						while (child->next) {
							child = (OBJECT_INSTANCE*) child->next;
						}
						child->next = (char*) object;
					}
				}
				else if (existing_instance) {
					if (!((OBJECT_INSTANCE*) existing_instance)->children) {
						((OBJECT_INSTANCE*) existing_instance)->children = (int) object;
					}
					else {
						child = (OBJECT_INSTANCE*) ((OBJECT_INSTANCE*) existing_instance)->children;
						while (child->next) {
							child = (OBJECT_INSTANCE*) child->next;
						}
						child->next = (char*) object;
					}
				}
				else {
					if (!*(int*) (static_entity + 0x178)) {
						*(int*) (static_entity + 0x178) = (int) object;
					}
					else {
						child = (OBJECT_INSTANCE*) *(int*) (static_entity + 0x178);
						while (child->next) {
							child = (OBJECT_INSTANCE*) child->next;
						}
						child->next = (char*) object;
					}
				}
			}
		}
	}
	savedContext = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	for (i = 0; i < 0x400; i++) {
		action = &he_State.he_ActionSlots[i];
		if (action->kind) {
			if (action->kind == 0x29 || action->kind == 0x2d || action->kind == 0x2f || action->kind == 0x11 ||
				action->kind == 0x25 || action->kind == 5 || action->kind == 10 || action->kind == 0x26 ||
				(action->flags & 8)) {
				saved_state = action->action_state;
				if (saved_state) {
					action->action_state = 0;
					gm_InWorldHud = 2;
					if (action->kind == 0x11) {
						*((unsigned char*) action + 0xf0) &= 0xef;
					}
					(*(volatile void (**)(char*))(action->kind * 4 + he_State.he_EventDispatchHandlers))(
						(char*) action
					);
					gm_InWorldHud = 0;
					action->action_state = saved_state;
				}
			}
			if (action->kind == 0xc) {
			}
			else if (action->kind == 0xd) {
				int building;

				gm_ResolveEntityById((void**) &building, 0, 0, *(int*) ((char*) action + 0xb8));
				if (building) {
					d3_UpdateBuildStageMeshes((char*) action);
				}
			}
			else if (action->kind == 0xf) {
				record = gm_FindRecordById(action->target_entity_id);
				if (record) {
					*(int*) (record + 0x24) = (int) action;
				}
			}
			else if (action->kind == 0x78) {
				*(int*) ((char*) action + 0xc8) = 0;
				*(int*) ((char*) action + 0xcc) = 0;
			}
			else if (action->kind == 0x76) {
				*(int*) ((char*) action + 0xb0) = 0;
			}
			else if (action->kind == 0x14) {
				gm_CountBuildingWorkers((char*) action);
				*((char*) action + 0xac) = *((char*) action + 0x14) + *((char*) action + 0x18);
			}
		}
	}
	d3_SelectSceneContext(savedContext, 0);
	for (i = 0; i < 0x100; i++) {
		if (he_State.he_EventDeals[i].id != 0) {
			he_State.he_EventDeals[i].id = he_StartHandlungSearch(1, 1, he_State.he_EventDeals[i].id);
		}
	}
	for (i = 0; i < 0x8000; i++) {
		if (command_StatusBlock.cm_CommandStatusQueue[i].result != 0) {
			if (*((char*) &command_StatusBlock.cm_CommandStatusQueue[i] + 1) == 1) {
				command_StatusBlock.cm_CommandStatusQueue[i].result =
					gm_LookupEntityRecordById(command_StatusBlock.cm_CommandStatusQueue[i].result);
			}
			if (*((char*) &command_StatusBlock.cm_CommandStatusQueue[i] + 1) == 3) {
				command_StatusBlock.cm_CommandStatusQueue[i].result =
					gm_FindRecordById(command_StatusBlock.cm_CommandStatusQueue[i].result);
			}
			if (*((char*) &command_StatusBlock.cm_CommandStatusQueue[i] + 1) == 2) {
				command_StatusBlock.cm_CommandStatusQueue[i].result =
					gm_SearchTable67(command_StatusBlock.cm_CommandStatusQueue[i].result);
			}
			if (*((char*) &command_StatusBlock.cm_CommandStatusQueue[i] + 1) == 9) {
				command_StatusBlock.cm_CommandStatusQueue[i].result =
					cut_FindCutsceneById(command_StatusBlock.cm_CommandStatusQueue[i].result);
			}
		}
	}
	gm_ResetWarehouseStock();
	return 1;
}
#endif

#if defined(REBREW_SERVER)
/* Canonical definitions live in Units/m_alloc/m_alloc2.c. */
/* Canonical definition lives in game/spiel_c/gm_NextEntityQueryMatch.c. */

/* ADDRESS: SERVER 0x10014260 */
/* ADDRESS: SERVERDE 0x10012f20 */
int srv_RecvGame(void)
{
	void* file_handle;
	int load_status;
	char* entity_state_ptr;

	file_handle = vfs_OpenStream(
		(unsigned char*) srv_DownloadState.buffer,
		srv_DownloadState.total_size,
		s_gzip_mode_rb
	); /* shortcut: integer buffer view; type after download-state ownership review. */
	if (file_handle == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x11fe,
			"ls_RecvGame(): Can\'t open File",
			1
		);
#endif
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	ls_LoadSavegameHeader(file_handle, (char*) g_save_info);
	if (((g_save_info[1] & 2) == 0) || (0x1005a < g_save_info[0]) || (g_save_info[0] < 0x10013)) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x120a,
			"srv_RecvGame(): Can\'t load Counter",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	*(int*) &gm_CityEntity = 0;
	if (ls_ReadVfsDataChecked((void*) &gm_NextEntityId, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &cm_NextActionChainId, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &(*(int*) (&gm_ClockTimestampNow)), 0xe, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_ActiveTownIndex, 1, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_CityEntity, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_NextNonHumanFamilyId, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_CurrentHumanFamilyCount, 4, 1, file_handle) == 0 ||
		ls_ReadVfsDataChecked((void*) &gm_ActiveCharacterCount, 4, 1, file_handle) == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x121e,
			"srv_RecvGame(): Can\'t load Counter",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	ls_ReadVfsDataChecked((void*) &g_saved_dynasty_field, 4, 1, file_handle);
	ls_ReadVfsDataChecked((void*) &ls_SaveSessionState, 0x18, 1, file_handle);
	if (ls_FileVersion >= 0x10030) {
		ls_ReadVfsDataChecked((void*) &cut_ServerNextCutsceneId, 4, 1, file_handle);
	}
	if (ls_FileVersion >= 0x1003d) {
		ls_ReadVfsDataChecked((void*) &cm_NextCrimeId, 4, 1, file_handle);
	}
	else {
		cm_NextCrimeId = 1000000;
	}
	load_status = ls_LoadExistingEntities(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x1234,
			"srv_RecvGame(): Can\'t load Objects",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	load_status = ls_LoadBuildingEntityState(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x123d,
			"LoadGame(): Can\'t load Buildings",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	load_status = ls_LoadDynamicEntities(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x1246,
			"srv_RecvGame(): Can\'t load Dynasties",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	load_status = ls_LoadEntities(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x124f,
			"srv_RecvGame(): Can\'t load Players",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	entity_state_ptr = (char*) spiel_ActorSlots.gm_EntitySlotTable + 2;
	do {
		if (*(unsigned short*) (entity_state_ptr - 2) != 0xffff && *entity_state_ptr == '\x06') {
			*entity_state_ptr = '\x05';
		}
		entity_state_ptr = entity_state_ptr + 0x21c;
	} while ((int) entity_state_ptr < (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 2 + 0x65400));
	load_status = ls_LoadTownData(file_handle);
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x125b,
			"srv_RecvGame(): Can\'t load Towns",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10045) {
		load_status = amt_fio_LoadAemter(file_handle, ls_FileVersion);
		if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
				0x1266,
				"srv_RecvGame(): Can\'t load Aemter",
				1
			);
#endif
			CloseVfsStream(file_handle);
			return 0;
		}
	}
	load_status = ls_ID2Ptr();
	if (load_status == 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\loadsave\\loadsave.c",
			0x126f,
			"srv_RecvGame(): Can\'t convert IDs to Pointers",
			1
		);
#endif
		CloseVfsStream(file_handle);
		m_FreeTracked((void*) g_recv_game_buffer);
		g_recv_game_buffer = 0;
		return 0;
	}
	CloseVfsStream(file_handle);
	return 1;
}
#else
#include <windows.h>

void vfs_fseek(void*, int, int);
int cm_SendLoadChunk(char*);
void main_PumpWindowMessages(void);
void cm_StepCommandQueue(void);

#define SAVE_TRANSFER_CHUNK_BYTES 128

/* ADDRESS: GOLDTL 0x005259f0 */
/* ADDRESS: GOLD 0x00520a60 */
/* ADDRESS: GOLDDETL 0x0050ecc0 */
/* ADDRESS: GOLDDE 0x00520a30 */
int ls_SendGame(char* save_path)
{
	int chunks_queued;
	void* save_stream;
	int save_size;
	int transfer_size;
	char* save_buffer;
	char* chunk_cursor;
	int bytes_queued;

	chunks_queued = 0;
	save_stream = vfs_Tfopen(save_path, "rbn", vfs_RootDir);
	if (save_stream == 0) {
		return 0;
	}
	vfs_fseek(save_stream, 0, 2);
	save_size = vfs_TellStream(save_stream);
	transfer_size = (save_size / SAVE_TRANSFER_CHUNK_BYTES + 1) * SAVE_TRANSFER_CHUNK_BYTES;
	vfs_fseek(save_stream, 0, 0);
	save_buffer = m_alloc(transfer_size, "ls_SendGame");
	if (save_buffer == 0) {
		CloseVfsStream(save_stream);
		return 0;
	}
	if (vfs_ReadData(save_buffer, save_size, 1, save_stream) == -1) {
		m_FreeTracked(save_buffer);
		CloseVfsStream(save_stream);
		return 0;
	}
	cm_RequestSendGameHeader(transfer_size);
	chunk_cursor = save_buffer;
	bytes_queued = 0;
	while (bytes_queued < transfer_size) {
		if (cm_SendLoadChunk(chunk_cursor) != -1) {
			chunk_cursor += SAVE_TRANSFER_CHUNK_BYTES;
			bytes_queued += SAVE_TRANSFER_CHUNK_BYTES;
			if (chunks_queued++ % 16 == 0) {
				Sleep(15);
			}
		}
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	while (command_StatusBlock.cm_ClientPacketQueueHead != 0) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	m_FreeTracked(save_buffer);
	CloseVfsStream(save_stream);
	return 1;
}

#include "Develop/DieGildeAddOn/game/entity_record.h"

/* Client counterpart of srv_RecvGame: waits until the downloaded savegame
 * (cm_LoadBuf, cm_LoadBufSize bytes) is complete, then loads it from memory. */
/* ADDRESS: GOLDTL 0x00525b40 */
/* ADDRESS: GOLD 0x00520bb0 */
/* ADDRESS: GOLDDETL 0x0050ee10 */
/* ADDRESS: GOLDDE 0x00520b80 */
int ls_WaitAndLoadNetSave(void)
{
	int hdr[0x3f];

	void* f;
	int i;

	while (command_StatusBlock.cm_LoadBuf == 0 ||
		   command_StatusBlock.cm_LoadBufOffset < command_FrontStore.cm_LoadBufSize) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	f = vfs_OpenStream((unsigned char*) command_StatusBlock.cm_LoadBuf, command_FrontStore.cm_LoadBufSize, "rb");
	if (f == 0) {
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	gm_CityEntity = 0;
	ls_LoadSavegameHeader(f, (char*) hdr);
	if (!(hdr[1] & 2) || hdr[0] > 0x1005a) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_NextEntityId, 4, 1, f) == 0 ||
		ls_ReadVfsDataChecked(&he_NextEventSerial, 4, 1, f) == 0 ||
		ls_ReadVfsDataChecked(&gm_ClockTimestampNow, 0xe, 1, f) == 0 ||
		ls_ReadVfsDataChecked(&gm_ActiveTownIndex, 1, 1, f) == 0 ||
		ls_ReadVfsDataChecked(&gm_CityEntity, 4, 1, f) == 0 ||
		ls_ReadVfsDataChecked(&gm_NextNonHumanFamilyId, 4, 1, f) == 0 ||
		ls_ReadVfsDataChecked(&gm_CurrentHumanFamilyCount, 4, 1, f) == 0 ||
		ls_ReadVfsDataChecked(&gm_ActiveCharacterCount, 4, 1, f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	app_RuntimeRecords.gm_SyncGameTime = gm_ClockTimestampNow;
	ls_ReadVfsDataChecked(&g_6f1bcc, 4, 1, f);
	ls_ReadVfsDataChecked(&ai_NextTurnEntityIndex, 0x18, 1, f);
	if (ls_FileVersion >= 0x10030) {
		ls_ReadVfsDataChecked(&cut_NextCutsceneId, 4, 1, f);
	}
	if (ls_FileVersion >= 0x1003d) {
		ls_ReadVfsDataChecked(&cm_LastCrimeId, 4, 1, f);
	}
	else {
		cm_LastCrimeId = 1000000;
	}
	if (ls_LoadExistingEntities(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_LoadClientBuildingEntityState(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_LoadDynamicEntities(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_LoadEntities(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state == 6) {
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state = 5;
		}
	}
	if (ls_LoadTownData(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (ls_FileVersion >= 0x10045 && amt_fio_LoadAemter(f, ls_FileVersion) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (!(hdr[1] & 4) && d3_LoadSceneAndTerrain(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	if (gm_RebuildLoadedReferences() == 0) {
		CloseVfsStream(f);
		m_FreeTracked(command_StatusBlock.cm_LoadBuf);
		command_StatusBlock.cm_LoadBuf = 0;
		return 0;
	}
	CloseVfsStream(f);
	m_FreeTracked(command_StatusBlock.cm_LoadBuf);
	command_StatusBlock.cm_LoadBuf = 0;
	return 1;
}
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00525e80 */
void main_ReturnFromDebugBreak(void){__asm int 3}
#endif

#if !defined(REBREW_SERVER)
LOADSAVE_STORAGE loadsave_Storage;
#endif
