/* clang-format off */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "Develop/Units/d3/d3_object.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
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

/* Frame view: native slots from the disassembly (frame 0x4110). */
typedef struct {
	int iRot;
	float fPruef;
	Key4_5988b0 key;
	char* pPrev;
	int iAnzahl;
	float fAbstand;
#if defined(REBREW_GOLD)
	union {
		char* pKandidat;
		int iSpalte;
	} u28;
	float fPos[3];
	float fUnbenutzt;
	int iTreffer;
	int iErgebnis;
	float fObjektPos[3];
	int iKennung;
	int iFlag48;
	int iTypOffset;
	int iFlag44;
	float fVec[3];
	char* pKontext;
	float fAusrichtung[3];
	float fMax[4];
	float fMin[4];
#else
	int iKennung;
	float fPos[3];
	float fUnbenutzt;
	int iTypOffset;
	int iTreffer;
	int iErgebnis;
	float fObjektPos[3];
	int iFlag44;
	int iFlag48;
	char* pKontext;
	float fVec[3];
	int iKennung2;
	float fAusrichtung[3];
	float fMin[4];
	float fMax[4];
#endif
	char cName[0x100];
	char cOgrName[0x40];
	char cPfad[0x100];
	float fMatrix[16];
	char cBafPfad[0x104];
	char* pObjekte[256];
	char* pListe[256];
	char cTmp[0x100];
	char cText[0x400];
	char cGruppen[128][0x60];
} LC_GEBAEUDE_FRAME;

/* Object flag bytes cleared before the transparency change. */
#if defined(REBREW_GOLD)
#define OBJEKT_FLAGS_FAHNE 0x211
#define OBJEKT_FLAGS_VORSCHAU 0x212
#define OBJEKT_FLAG 0x02
#else
#define OBJEKT_FLAGS_FAHNE 0x214
#define OBJEKT_FLAGS_VORSCHAU 0x215
#define OBJEKT_FLAG 0x80
#endif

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
extern char* txt_TextEntries[];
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
char d3_DestroyObject(char*);
void d3_ChangeObjectTransparency(char*, char*, Key4_5988b0);
void d2_ShowStatusBanner(char*);
void ReportMessage(char*);
#if defined(REBREW_GOLD)
void io_ClearInputAxes(unsigned char flags);
void d3_UpdateObjectLighting(char* object);
#define io_ClearInputButtonFlags io_ClearInputAxes
#else
void io_ClearInputButtonFlags(char);
#endif
void UpdateSceneLighting(unsigned char);
int gm_CalcBuildingCost(int, int);
char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
char d3_GridPointToWorld(char*, int, int, float*);
void* d2_RunCityScrollMapDialog(int, char*, int, void*, int);
int main_RunFrameLoop(int, int);

extern char str_sgebaeude_s_c_ogr[];
#define ADDR_67F0C0 ((int) str_sgebaeude_s_c_ogr)
/* ADDRESS: GOLDTL 0x005988b0 */
/* ADDRESS: GOLDDETL 0x0057e060 */
/* ADDRESS: GOLD 0x0058ffe0 */
/* ADDRESS: GOLDDE 0x0058ff00 */
int lc_GebaeudeAusrichten(int gebaeudetyp, char* name_aus)
{
	LC_GEBAEUDE_FRAME f;
	float dx;
	float dy;
	float dz;
	float fDistanz;
	char* pNaechster;
#if defined(REBREW_GOLD)
#define pCandidate f.u28.pKandidat
#define iRasterSpalte f.u28.iSpalte
#else
	char* pCandidate;
#define iRasterSpalte f.iKennung2
#endif
	char* pTemp;
	char* pGruppe;
	char* pAktuell;
	BUILDING_RECORD* pSuch;
	int i;
	int iCount;
	int iIndex;
	unsigned char cTyp;
	unsigned char cFlag;

	f.iFlag48 = 1;
	f.iFlag44 = 1;
	f.iErgebnis = 0;
	f.pKontext = *(char**) (d3_ActiveScene + 0xb0);
	f.iRot = 0;
	f.iAnzahl = 0;
	f.pPrev = 0;
	f.fAbstand = 1.0e9f;
	f.iTypOffset = gebaeudetyp * 0x24d;
	cTyp = lpGebaeudePROT[f.iTypOffset];
	if (cTyp == 2) {
		pSuch = gm_StartFilteredEntitySearch(2, 4, gm_LocalPlayerSlot, 5, 2);
		while (pSuch != 0) {
			if (pSuch->type.u8 == gebaeudetyp) {
				io_FormatTextBuffer((char*) f.pObjekte, 0x17f2, gebaeudetyp * 14 + 0x48e);
				if (d2_ShowModalMessageBox((char*) f.pObjekte, 1) == 0) {
					goto ret0_5988b0;
				}
				break;
			}
			pSuch = gm_FindNextFilteredEntity();
		}
	}
	memset(f.pListe, 0, sizeof(f.pListe));
	memset(f.pObjekte, 0, sizeof(f.pObjekte));
	*(int*) f.cName = str_gb_prefix;
	strcat(f.cName, (char*) (lpGebaeudePROT + f.iTypOffset + 1));
	_strupr(f.cName + 2);
	pGruppe = (char*) f.cGruppen;
	for (f.fPruef = 0.0f; f.fPruef < 128.0f; f.fPruef += 1.0f) {
		if (f.fPruef != 0.0f) {
			sprintf(f.cPfad, (char*) ADDR_67F0C0, d3_GroupsPath, f.cName, (char) (f.fPruef + 65.0f - 1.0f));
		}
		else {
			sprintf(f.cPfad, str_sgebaeude_s_ogr, d3_GroupsPath, f.cName);
		}
		if (vfs_ResolvePath(f.cPfad, vfs_RootDir, vfs_RootDir, f.cTmp) != 0) {
			f.iAnzahl++;
			strcpy(pGruppe, f.cPfad);
			pGruppe += 0x60;
		}
		else {
			if (f.fPruef != 0.0f) {
				break;
			}
		}
	}
	if (f.iAnzahl == 0) {
		sprintf(f.cName, str_lc_GebaeudeAusrichten_Could_not_find_any_3D_Obje, f.cPfad);
		ReportMessage(f.cName);
		return 0;
	}
	f.iKennung = (unsigned short) gm_RandomMod(f.iAnzahl);
	if (*(unsigned char*) (lpGebaeudePROT + f.iTypOffset) == 0x21) {
		f.iKennung = (*(unsigned char*) (gm_EntitySlotTable + 9 + gm_LocalPlayerSlot * 0x21c) != 1);
	}
	if (lc_GetBauplatzPrefix(gebaeudetyp, f.cOgrName) == 0) {
		goto ret0_5988b0;
	}
	f.iTreffer = d3_CollectUnusedSceneObjects(f.cOgrName, (void**) f.pListe);
	d2_CityScrollMapObjects = (char*) f.pListe;
	f.fObjektPos[0] = 0.0f;
	f.fObjektPos[1] = 0.0f;
	f.fObjektPos[2] = 0.0f;
	if (f.iTreffer <= 0) {
		goto no_obj_5988b0;
	}
	i = 0;
	pCandidate = 0;
	iCount = f.iTreffer;
	{
		do {
			pAktuell = f.pListe[i];
			if (pAktuell != 0) {
				d3_TransformPoint(pAktuell, (float*) (pAktuell + 0x4c), f.fPos);
				sprintf(f.cBafPfad, str_s_sp_BAU_WIMPEL_ogr, d3_GroupsPath);
				pTemp = ((void* (*)(char*, int, int) ) d3_LoadObjectFile)(f.cBafPfad, 0, 0);
				f.pObjekte[i] = pTemp;
				d3_InflateObjectTree(pTemp);
				d3_SetNodePosition(pTemp, f.fPos);
				cFlag = *(unsigned char*) (pTemp + OBJEKT_FLAGS_FAHNE) & (0xff ^ OBJEKT_FLAG);
				memset(&f.key, 0, sizeof(f.key));
				*((unsigned char*) &f.key + 2) = 1;
				*(unsigned char*) &f.key = 0x80;
				*(unsigned char*) (pTemp + OBJEKT_FLAGS_FAHNE) = cFlag;
				d3_ChangeObjectTransparency(pTemp, *(char**) (pTemp + 0x1cc), f.key);
				d3_SetSubtreeColor(pTemp, 0xc0, 0xa0, 0x80);
				dx = f.fPos[0] - *(float*) (d3_ActiveCamera + 0x4c);
				dy = f.fPos[1] - *(float*) (d3_ActiveCamera + 0x50);
				dz = f.fPos[2] - *(float*) (d3_ActiveCamera + 0x54);
				fDistanz = sqrt(dx * dx + dy * dy + dz * dz);
				if (fDistanz < f.fAbstand) {
					f.fAbstand = fDistanz;
					pCandidate = pTemp;
					f.pPrev = pCandidate;
				}
				d3_ApplyObjectAnimation(pTemp, str_sonstiges_sp_WIMPEL_baf, 1);
			}
			i++;
		} while (i < iCount);
	}
	if (pCandidate == 0) {
		goto no_obj_5988b0;
	}
	UpdateSceneLighting(1);
	io_ClearInputButtonFlags(2);
	io_LastKeyScancode = 0x32;
	pAktuell = 0;
	for (;;) {
		if (f.iFlag48 != 0) {
			f.fPruef = 0.0f;
			if (pAktuell != 0) {
				f.fPos[0] = *(float*) (pAktuell + 0x4c);
				f.fPos[1] = *(float*) (pAktuell + 0x50);
				f.fPos[2] = *(float*) (pAktuell + 0x54);
				f.fObjektPos[0] = *(float*) (pAktuell + 0x84);
				f.fObjektPos[1] = *(float*) (pAktuell + 0x88);
				f.fObjektPos[2] = *(float*) (pAktuell + 0x8c);
				d3_DestroyObject(pAktuell);
			}
			iIndex = (unsigned short) gm_RandomMod(f.iAnzahl);
			strcpy(f.cPfad, f.cGruppen[iIndex]);
			pAktuell = ((void* (*)(char*, int, int) ) d3_LoadObjectFile)(f.cPfad, 0, 0);
			if (pAktuell == 0) {
				goto laden_fehlgeschlagen;
			}
			*(unsigned char*) (pAktuell + OBJEKT_FLAGS_FAHNE) &= (0xff ^ OBJEKT_FLAG);
			d3_SetNodePosition(pAktuell, f.fPos);
			d3_AlignObjectToTerrain(pAktuell, 1, 0);
			pNaechster = d3_FindNearestSceneObject(f.fPos, (void**) f.pListe);
			f.pPrev = pNaechster;
			if (pNaechster != 0) {
				d3_ComputeObjectYawToTarget(f.fObjektPos, pNaechster);
				d3_SetObjectRotation(pAktuell, f.fObjektPos);
				d3_AlignObjectToTerrain(pAktuell, 1, 0);
				d2_ShowStatusBanner(str_space_lit);
				if (f.iRot != 1) {
					d3_SetSubtreeColor(pAktuell, 0x40, 0xc0, 0x40);
					f.iRot = 1;
				}
			}
			else {
				d2_ShowStatusBanner(txt_TextEntries[0x17f1]);
				if (f.iRot != 2) {
					d3_SetSubtreeColor(pAktuell, 0xc0, 0x40, 0x40);
					f.iRot = 2;
				}
			}
			*(int*) (pAktuell + 0x84) = 0;
			*(int*) (pAktuell + 0x88) = 0;
			*(int*) (pAktuell + 0x8c) = 0;
			*(int*) (pAktuell + 0x4c) = 0;
			*(int*) (pAktuell + 0x50) = 0;
			*(int*) (pAktuell + 0x54) = 0;
			d3_ComputeObjectWorldBounds(f.fMin, f.fMax, pAktuell);
			*(float*) (pAktuell + 0x4c) = f.fPos[0];
			*(float*) (pAktuell + 0x50) = f.fPos[1];
			*(float*) (pAktuell + 0x54) = f.fPos[2];
			*(float*) (pAktuell + 0x84) = f.fObjektPos[0];
			*(float*) (pAktuell + 0x88) = f.fObjektPos[1];
			*(float*) (pAktuell + 0x8c) = f.fObjektPos[2];
			f.iFlag48 = 0;
		}
		if (io_LastKeyScancode != 0x32) {
			if (io_LeftButtonPressed == 0) {
				goto platzieren;
			}
			if (d2_CurrentElementId != d2_HudCityMapButtonId && d2_CurrentElementId != d2_HudCompassButtonId) {
				goto platzieren;
			}
		}
		pTemp = d2_RunCityScrollMapDialog(8, 0, (int) txt_TextEntries[0x17ec], 0, 0);
		if (pTemp != 0) {
			d3_AnimateCameraToObject(pTemp);
			d3_TransformPoint(pTemp, (float*) (pTemp + 0x4c), f.fPos);
			d3_SetObjectGroundPosition(pAktuell, f.fPos);
		}
		else {
			if (f.iFlag44 != 0) {
				d2_DialogCloseRequested = 1;
			}
		}
		f.iFlag44 = 0;
	platzieren:
		pNaechster = d3_FindNearestSceneObject((float*) (pAktuell + 0x4c), (void**) f.pListe);
		if (pNaechster != 0) {
			if (pNaechster != f.pPrev) {
				d3_TransformPoint(pNaechster, (float*) (pNaechster + 0x4c), f.fPos);
				f.pPrev = pNaechster;
				d3_SetNodePosition(pAktuell, f.fPos);
				d3_ComputeObjectYawToTarget(f.fAusrichtung, pNaechster);
				d3_SetObjectRotation(pAktuell, f.fAusrichtung);
			}
			d2_ShowStatusBanner(str_space_lit);
			if (f.iRot != 1) {
				d3_SetSubtreeColor(pAktuell, 0x40, 0xc0, 0x40);
				f.iRot = 1;
			}
		}
		else {
			f.pPrev = 0;
			d2_ShowStatusBanner(txt_TextEntries[0x17f1]);
			if (f.iRot != 2) {
				d3_SetSubtreeColor(pAktuell, 0xc0, 0x40, 0x40);
				f.iRot = 2;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (pAktuell != 0) {
			if (f.fPruef < 90.0f) {
				cFlag = *(unsigned char*) (pAktuell + OBJEKT_FLAGS_VORSCHAU) & (0xff ^ OBJEKT_FLAG);
				memset(&f.key, 0, sizeof(f.key));
				*((unsigned char*) &f.key + 2) = 1;
				*(unsigned char*) &f.key = 0xdd;
				*(unsigned char*) (pAktuell + OBJEKT_FLAGS_VORSCHAU) = cFlag;
				d3_ChangeObjectTransparency(pAktuell, *(char**) (pAktuell + 0x1cc), f.key);
				*(unsigned char*) (pAktuell + OBJEKT_FLAGS_VORSCHAU) |= OBJEKT_FLAG;
				if (pNaechster != 0) {
					if (f.iRot != 1) {
						d3_SetSubtreeColor(pAktuell, 0x40, 0xc0, 0x40);
						f.iRot = 1;
					}
				}
				else {
					if (f.iRot != 2) {
						d3_SetSubtreeColor(pAktuell, 0xc0, 0x40, 0x40);
						f.iRot = 2;
					}
				}
				f.fPruef = 90.0f;
			}
		}
		if (d3_UpdateCameraController() == 0) {
			if (d3sm_RaycastScreenPoint(
					(int) f.pKontext,
					io_ActiveCursorX,
					io_ActiveCursorY,
					&iRasterSpalte,
					(int*) &f.fAbstand
				) != 0 &&
				d3_GridPointToWorld(f.pKontext, iRasterSpalte, *(int*) &f.fAbstand, f.fPos) != 0) {
				d3_SetNodePosition(pAktuell, f.fPos);
				d3_AlignObjectToTerrain(pAktuell, 1, 0);
			}
#if defined(REBREW_GOLD)
			d3_UpdateObjectLighting(pAktuell);
#endif
			f.fVec[0] = *(float*) (pAktuell + 0x84);
			f.fVec[1] = *(float*) (pAktuell + 0x88);
			f.fVec[2] = *(float*) (pAktuell + 0x8c);
			f.fVec[1] = f.fVec[1] + 3.1415927f;
			d3_BuildEulerRotationMatrix(f.fVec, f.fMatrix);
		}
		if (io_LeftButtonClicked != 0 && pNaechster != 0) {
			i = gm_CalcBuildingCost((int) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c), gebaeudetyp);
			io_FormatTextBuffer(
				f.cText,
				0x17ef,
				i,
				gebaeudetyp * 14 + 0x48e,
				*(int*) (lpGebaeudePROT + f.iTypOffset + 0x243)
			);
			if (!(d2_ShowModalMessageBox(f.cText, 1) == 0)) {
				f.iErgebnis = (int) f.pPrev;
				d2_DialogCloseRequested = 1;
			}
			else {
				f.iErgebnis = 0;
				d2_DialogCloseRequested = 1;
			}
		}
		if (main_RunFrameLoop((int) lc_GebaeudeAusrichten, 0x657c7) == 0) {
			goto ende_5988b0;
		}
		pNaechster = 0;
	}

laden_fehlgeschlagen:
	sprintf(f.cName, str_lc_GebaeudeAusrichten_Could_not_load_3D_Object_G, f.cPfad);
	ReportMessage(f.cName);
	iCount = f.iTreffer;
	i = 0;
	do {
		if (f.pObjekte[i] != 0) {
			d3_DestroyObject(f.pObjekte[i]);
		}
		i++;
	} while (i < iCount);
	return 0;

ende_5988b0:
	if (f.iErgebnis == 0) {
		d3_DestroyObject(pAktuell);
		*name_aus = str_empty;
		pAktuell = 0;
	}
	else {
		strcpy(name_aus, f.cGruppen[f.iKennung]);
	}
	iCount = f.iTreffer;
	i = 0;
	do {
		if (f.pObjekte[i] != 0) {
			d3_DestroyObject(f.pObjekte[i]);
		}
		i++;
	} while (i < iCount);
	if (pAktuell != 0) {
		d3_DestroyObject(pAktuell);
	}
	return f.iErgebnis;

no_obj_5988b0:
	d2_ShowModalMessageBox(txt_TextEntries[0x17f0], 0);
ret0_5988b0:
	return 0;
}
