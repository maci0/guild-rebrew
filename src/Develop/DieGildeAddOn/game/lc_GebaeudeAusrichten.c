/* clang-format off */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "Develop/Units/d3/d3_object.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#define CAM_VIS_OFF 0x211
#define SELBOX_TINT_OFF 0x212
#define NODE_FLAG_BIT 0x02
#else
#define CAM_VIS_OFF 0x214
#define SELBOX_TINT_OFF 0x215
#define NODE_FLAG_BIT 0x80
#endif
/* clang-format on */
extern char str_sgebaeude_s_ogr[19];
extern char str_lc_GebaeudeAusrichten_Could_not_find_any_3D_Obje[85];
extern char str_s_sp_BAU_WIMPEL_ogr[21];
extern char str_sonstiges_sp_WIMPEL_baf[24];
extern char str_space_lit[2];
extern char str_lc_GebaeudeAusrichten_Could_not_load_3D_Object_G[64];
#pragma intrinsic(sqrt)

/* Key4 view: d3_ChangeObjectTransparency takes the 4-byte colour key by value. */
typedef struct {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} Bits8_5988b0;

typedef struct {
	unsigned char id;
	unsigned char b;
	Bits8_5988b0 f;
	unsigned char d;
} Key4_5988b0;

/* lpGebaeudePROT row (0x24d bytes); the price at +0x243 is an unaligned int. */
typedef struct {
	unsigned char category;
	char name[0x242];
	unsigned char preis[4];
	unsigned char rest[6];
} GebRow_5988b0;

extern unsigned char* lpGebaeudePROT;
extern int d3_ActiveScene;
extern int str_gb_prefix;
extern int vfs_RootDir;
extern int d3_ActiveCamera;
extern char* d2_CityScrollMapObjects;
extern unsigned short gm_LocalPlayerSlot;
extern char gm_EntitySlotTable[];
extern char io_LastKeyScancode;
extern short io_ActiveCursorX;
extern int io_LeftButtonClicked;
extern int io_LeftButtonPressed;
extern int io_RightButtonReleased;
extern int g_14ab2e0;
extern int g_14ab2e4;
extern int g_14ab2d0;
extern int d2_HudCityMapButtonId;
extern int d2_HudCompassButtonId;
extern char str_empty;
extern char d3_GroupsPath[256];

int gm_RandomMod(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
void io_FormatTextBuffer(char*, int, ...);
int d2_ShowModalMessageBox(char*, int);
char* _strupr(char*);
int lc_GetBauplatzPrefix(int, char*);
int d3_CollectUnusedSceneObjects(char*, void**);
void* d3_FindNearestSceneObject(float*, void**);
void d3_ComputeObjectYawToTarget(float*, char*);
void d3_TransformPoint(char*, float*, float*);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
int vfs_ResolvePath(char*, int, int, char*);
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);
void d3_ApplyObjectAnimation(char*, char*, int);
void d3_InflateObjectTree(char*);
void d3_ChangeObjectTransparency(char*, char*, Key4_5988b0);
void d2_ShowStatusBanner(char*);
void ReportMessage(char*);
void io_ClearInputButtonFlags(char);
void UpdateSceneLighting(unsigned char);
int gm_CalcBuildingCost(int, int);
char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
char d3_GridPointToWorld(char*, int, int, float*);
void* d2_RunCityScrollMapDialog(int, char*, int, void*, int);
int main_RunFrameLoop(int, int);
#if defined(REBREW_GOLD)
char d3_UpdateObjectLighting(char*);
#endif

extern char str_sgebaeude_s_c_ogr[];
#define ADDR_67F0C0 ((int) str_sgebaeude_s_c_ogr)
/* ADDRESS: GOLD 0x0058ffe0 */
/* ADDRESS: GOLDDE 0x0058ff00 */
/* ADDRESS: GOLDTL 0x005988b0 */
/* ADDRESS: GOLDDETL 0x0057e060 */
int lc_GebaeudeAusrichten(int gebaeudetyp, char* name_aus)
{
	int iRot;
	float fPruef;
	char* pPrev;
	int iKennung;
	int iAnzahl;
	float fAbstand;
	float fPos[4];
	int iTreffer;
	int iErgebnis;
	float fObjektPos[3];
	int iFlag48;
	int iFlag44;
#if !defined(REBREW_GOLD)
	int iKennung2;
#endif
	float fVec[3];
	char* pKontext;
	float fAusrichtung[3];
	float fMin[4];
	float fMax[4];
	char cName[0x100];
	char cPfad[0x100];
	char cOgrName[0x40];
	float fMatrix[16];
	char cBafPfad[0x104];
	char* pListe[256];
	char* pObjekte[256];
	char cTmp[0x100];
	char cText[0x400];
	char cGruppen[128][0x60];
	float dx;
	float dy;
	float dz;
	float fDistanz;
	char* pNaechster;
	char* pCandidate;
	char* pTemp;
	char* pAktuell;
	GebRow_5988b0* pRow;
	BUILDING_RECORD* pSuch;
	int i;
	int iFrei;
#if defined(REBREW_GOLD)
	char cTreffer;
#endif
	unsigned char cTyp;
	unsigned char cFlag;

	pAktuell = 0;
#if defined(REBREW_GOLD)
	pKontext = *(char**) (d3_ActiveScene + 0xb0);
	iErgebnis = 0;
	iRot = 0;
	iAnzahl = 0;
	iFlag48 = 1;
	pCandidate = 0;
	pPrev = 0;
	fAbstand = 1.0e9f;
	cTyp = ((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp].category;
	iFlag44 = 1;
#else
	iFlag48 = 1;
	pKontext = *(char**) (d3_ActiveScene + 0xb0);
	iFlag44 = 1;
	pCandidate = 0;
	iErgebnis = 0;
	iRot = 0;
	iAnzahl = 0;
	pPrev = 0;
	cTyp = ((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp].category;
	fAbstand = 1.0e9f;
#endif
	if (cTyp == 2) {
		pSuch = gm_StartFilteredEntitySearch(2, 4, gm_LocalPlayerSlot, 5, 2);
		while (pSuch != 0) {
			if (pSuch->type.u8 == gebaeudetyp) {
				char cFrage[0x400];

				io_FormatTextBuffer(cFrage, 0x17f2, gebaeudetyp * 14 + 0x48e);
				if (d2_ShowModalMessageBox(cFrage, 1) == 0) {
					goto ret0_5988b0;
				}
				break;
			}
			pSuch = gm_FindNextFilteredEntity();
		}
	}
	memset(pListe, 0, sizeof(pListe));
	memset(pObjekte, 0, sizeof(pObjekte));
	*(int*) cName = str_gb_prefix;
	strcat(cName, ((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp].name);
	_strupr(cName + 2);
	for (fPruef = 0.0f; fPruef < 128.0f; fPruef += 1.0f) {
		if (fPruef != 0.0f) {
			sprintf(cPfad, (char*) ADDR_67F0C0, d3_GroupsPath, cName, (char) (fPruef + 65.0f - 1.0f));
		}
		else {
			sprintf(cPfad, str_sgebaeude_s_ogr, d3_GroupsPath, cName);
		}
		if (vfs_ResolvePath(cPfad, vfs_RootDir, vfs_RootDir, cTmp) != 0) {
			strcpy(cGruppen[iAnzahl++], cPfad);
		}
		else {
			if (fPruef != 0.0f) {
				break;
			}
		}
	}
	if (iAnzahl == 0) {
		sprintf(cName, str_lc_GebaeudeAusrichten_Could_not_find_any_3D_Obje, cPfad);
		ReportMessage(cName);
		return 0;
	}
	iKennung = (unsigned short) gm_RandomMod(iAnzahl);
	if (((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp].category == 0x21) {
		iKennung = (*(unsigned char*) (gm_EntitySlotTable + 9 + gm_LocalPlayerSlot * 0x21c) != 1);
	}
	if (lc_GetBauplatzPrefix(gebaeudetyp, cOgrName) == 0) {
		goto ret0_5988b0;
	}
	iTreffer = d3_CollectUnusedSceneObjects(cOgrName, (void**) pListe);
	fObjektPos[0] = 0.0f;
	fObjektPos[1] = 0.0f;
	fObjektPos[2] = 0.0f;
	d2_CityScrollMapObjects = (char*) pListe;
	i = 0;
	if (iTreffer > 0) {
		do {
			pNaechster = pListe[i];
			if (pNaechster != 0) {
				Key4_5988b0 key;

				d3_TransformPoint(pNaechster, (float*) (pNaechster + 0x4c), fPos);
				sprintf(cBafPfad, str_s_sp_BAU_WIMPEL_ogr, d3_GroupsPath);
				pObjekte[i] = (char*) d3_LoadObjectFile(cBafPfad, 0, 0);
				d3_InflateObjectTree(pObjekte[i]);
				d3_SetNodePosition(pObjekte[i], fPos);
				*(unsigned char*) (pObjekte[i] + CAM_VIS_OFF) &= ~NODE_FLAG_BIT;
				*(int*) &key = 0;
				key.f.b1 = 0;
				key.f.b0 = 1;
				key.id = 0x80;
				d3_ChangeObjectTransparency(pObjekte[i], *(char**) (pObjekte[i] + 0x1cc), key);
				d3_SetSubtreeColor(pObjekte[i], 0xc0, 0xa0, 0x80);
				dx = fPos[0] - *(float*) (d3_ActiveCamera + 0x4c);
				dy = fPos[1] - *(float*) (d3_ActiveCamera + 0x50);
				dz = fPos[2] - *(float*) (d3_ActiveCamera + 0x54);
				fDistanz = sqrt(dx * dx + dy * dy + dz * dz);
				if (fDistanz < fAbstand) {
					fAbstand = fDistanz;
					pCandidate = pObjekte[i];
					pPrev = pCandidate;
				}
				d3_ApplyObjectAnimation(pObjekte[i], str_sonstiges_sp_WIMPEL_baf, 1);
			}
			i++;
		} while (i < iTreffer);
		if (pCandidate != 0) {
			UpdateSceneLighting(1);
			io_ClearInputButtonFlags(2);
			io_LastKeyScancode = 0x32;
			for (;;) {
				if (iFlag48 != 0) {
					fPruef = 0.0f;
					if (pAktuell != 0) {
						fPos[0] = *(float*) (pAktuell + 0x4c);
						fPos[1] = *(float*) (pAktuell + 0x50);
						fPos[2] = *(float*) (pAktuell + 0x54);
						fObjektPos[0] = *(float*) (pAktuell + 0x84);
						fObjektPos[1] = *(float*) (pAktuell + 0x88);
						fObjektPos[2] = *(float*) (pAktuell + 0x8c);
						d3_DestroyObject((D3_OBJECT*) pAktuell);
					}
					strcpy(cPfad, cGruppen[(unsigned short) gm_RandomMod(iAnzahl)]);
					pAktuell = ((void* (*)(char*, int, int) ) d3_LoadObjectFile)(cPfad, 0, 0);
					if (pAktuell == 0) {
						goto laden_fehlgeschlagen;
					}
					*(unsigned char*) (pAktuell + CAM_VIS_OFF) &= ~NODE_FLAG_BIT;
					d3_SetNodePosition(pAktuell, fPos);
					d3_AlignObjectToTerrain(pAktuell, 1, 0);
					pNaechster = d3_FindNearestSceneObject(fPos, (void**) pListe);
					pPrev = pNaechster;
					if (pNaechster != 0) {
						d3_ComputeObjectYawToTarget(fObjektPos, pNaechster);
						d3_SetObjectRotation(pAktuell, fObjektPos);
						d3_AlignObjectToTerrain(pAktuell, 1, 0);
						d2_ShowStatusBanner(str_space_lit);
						if (iRot != 1) {
							d3_SetSubtreeColor(pAktuell, 0x40, 0xc0, 0x40);
							iRot = 1;
						}
					}
					else {
						d2_ShowStatusBanner((char*) g_14ab2e4);
						if (iRot != 2) {
							d3_SetSubtreeColor(pAktuell, 0xc0, 0x40, 0x40);
							iRot = 2;
						}
					}
					*(int*) (pAktuell + 0x84) = 0;
					*(int*) (pAktuell + 0x88) = 0;
					*(int*) (pAktuell + 0x8c) = 0;
					*(int*) (pAktuell + 0x4c) = 0;
					*(int*) (pAktuell + 0x50) = 0;
					*(int*) (pAktuell + 0x54) = 0;
					d3_ComputeObjectWorldBounds(fMin, fMax, pAktuell);
					*(float*) (pAktuell + 0x4c) = fPos[0];
					*(float*) (pAktuell + 0x50) = fPos[1];
					*(float*) (pAktuell + 0x54) = fPos[2];
					*(float*) (pAktuell + 0x84) = fObjektPos[0];
					*(float*) (pAktuell + 0x88) = fObjektPos[1];
					*(float*) (pAktuell + 0x8c) = fObjektPos[2];
					iFlag48 = 0;
				}
				if (io_LastKeyScancode != 0x32) {
					if (io_LeftButtonPressed == 0) {
						goto platzieren;
					}
					if (d2_CurrentElementId != d2_HudCityMapButtonId && d2_CurrentElementId != d2_HudCompassButtonId) {
						goto platzieren;
					}
				}
				pTemp = d2_RunCityScrollMapDialog(8, 0, g_14ab2d0, 0, 0);
				if (pTemp != 0) {
					d3_AnimateCameraToObject(pTemp);
					d3_TransformPoint(pTemp, (float*) (pTemp + 0x4c), fPos);
					d3_SetObjectGroundPosition(pAktuell, fPos);
				}
				else {
					if (iFlag44 != 0) {
						d2_DialogCloseRequested = 1;
					}
				}
				iFlag44 = 0;
			platzieren:
				pNaechster = d3_FindNearestSceneObject((float*) (pAktuell + 0x4c), (void**) pListe);
				if (pNaechster != 0) {
					if (pNaechster != pPrev) {
						pPrev = pNaechster;
						d3_TransformPoint(pNaechster, (float*) (pNaechster + 0x4c), fPos);
						d3_SetNodePosition(pAktuell, fPos);
						d3_ComputeObjectYawToTarget(fAusrichtung, pNaechster);
						d3_SetObjectRotation(pAktuell, fAusrichtung);
					}
					iFrei = 1;
					d2_ShowStatusBanner(str_space_lit);
					if (iRot != 1) {
						d3_SetSubtreeColor(pAktuell, 0x40, 0xc0, 0x40);
						iRot = 1;
					}
				}
				else {
					pPrev = 0;
					iFrei = 0;
					d2_ShowStatusBanner((char*) g_14ab2e4);
					if (iRot != 2) {
						d3_SetSubtreeColor(pAktuell, 0xc0, 0x40, 0x40);
						iRot = 2;
					}
				}
				if (io_RightButtonReleased != 0) {
					d2_DialogCloseRequested = 1;
				}
				if (pAktuell != 0) {
					if (fPruef < 90.0f) {
						Key4_5988b0 key;

						cFlag = *(unsigned char*) (pAktuell + SELBOX_TINT_OFF) & ~NODE_FLAG_BIT;
						memset(&key, 0, sizeof(key));
						*((unsigned char*) &key + 2) = 1;
						*(unsigned char*) &key = 0xdd;
						*(unsigned char*) (pAktuell + SELBOX_TINT_OFF) = cFlag;
						d3_ChangeObjectTransparency(pAktuell, *(char**) (pAktuell + 0x1cc), key);
						*(unsigned char*) (pAktuell + SELBOX_TINT_OFF) |= NODE_FLAG_BIT;
						if (iFrei != 0) {
							if (iRot != 1) {
								d3_SetSubtreeColor(pAktuell, 0x40, 0xc0, 0x40);
								iRot = 1;
							}
						}
						else {
							if (iRot != 2) {
								d3_SetSubtreeColor(pAktuell, 0xc0, 0x40, 0x40);
								iRot = 2;
							}
						}
						fPruef = 90.0f;
					}
				}
				if (d3_UpdateCameraController() == 0) {
#if defined(REBREW_GOLD)
					int iKennung2;
#endif
					int iGitterZ;

#if defined(REBREW_GOLD)
					cTreffer =
						d3sm_RaycastScreenPoint((int) pKontext, io_ActiveCursorX, io_ActiveCursorY, &iKennung2, &iGitterZ);
					if (cTreffer != 0) {
						cTreffer = d3_GridPointToWorld(pKontext, iKennung2, iGitterZ, fPos);
					}
					if (cTreffer != 0) {
						d3_SetNodePosition(pAktuell, fPos);
						d3_AlignObjectToTerrain(pAktuell, 1, 0);
					}
					d3_UpdateObjectLighting(pAktuell);
#else
					if (d3sm_RaycastScreenPoint(
							(int) pKontext,
							io_ActiveCursorX,
							io_ActiveCursorY,
							&iKennung2,
							&iGitterZ
						) != 0 &&
						d3_GridPointToWorld(pKontext, iKennung2, iGitterZ, fPos) != 0) {
						d3_SetNodePosition(pAktuell, fPos);
						d3_AlignObjectToTerrain(pAktuell, 1, 0);
					}
#endif
					fVec[0] = *(float*) (pAktuell + 0x84);
					fVec[1] = *(float*) (pAktuell + 0x88);
					fVec[2] = *(float*) (pAktuell + 0x8c);
					fVec[1] = fVec[1] + 3.1415927f;
					d3_BuildEulerRotationMatrix(fVec, fMatrix);
				}
				if (io_LeftButtonClicked != 0 && iFrei != 0) {
					pRow = &((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp];
					i = gm_CalcBuildingCost((int) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c), gebaeudetyp);
					io_FormatTextBuffer(cText, 0x17ef, i, gebaeudetyp * 14 + 0x48e, *(int*) pRow->preis);
					if (d2_ShowModalMessageBox(cText, 1) != 0) {
						d2_DialogCloseRequested = 1;
						iErgebnis = (int) pPrev;
					}
					else {
						d2_DialogCloseRequested = 1;
						iErgebnis = 0;
					}
				}
				if (main_RunFrameLoop((int) lc_GebaeudeAusrichten, 0x657c7) == 0) {
					goto ende_5988b0;
				}
			}

		laden_fehlgeschlagen:
			sprintf(cName, str_lc_GebaeudeAusrichten_Could_not_load_3D_Object_G, cPfad);
			ReportMessage(cName);
			i = 0;
			do {
				if (pObjekte[i] != 0) {
					d3_DestroyObject((D3_OBJECT*) pObjekte[i]);
				}
				i++;
			} while (i < iTreffer);
			return 0;

		ende_5988b0:
			if (iErgebnis == 0) {
				d3_DestroyObject((D3_OBJECT*) pAktuell);
				*name_aus = str_empty;
				pAktuell = 0;
			}
			else {
				strcpy(name_aus, cGruppen[iKennung]);
			}
			i = 0;
			do {
				if (pObjekte[i] != 0) {
					d3_DestroyObject((D3_OBJECT*) pObjekte[i]);
				}
				i++;
			} while (i < iTreffer);
			if (pAktuell != 0) {
				d3_DestroyObject((D3_OBJECT*) pAktuell);
			}
			return iErgebnis;
		}
	}
	d2_ShowModalMessageBox((char*) g_14ab2e0, 0);
ret0_5988b0:
	return 0;
}
