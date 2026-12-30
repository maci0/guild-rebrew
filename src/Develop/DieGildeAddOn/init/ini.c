/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Units/units_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

extern char main_GfxPath[260];
int sprintf(char*, const char*, ...);
int txt_FindEntryIndex(char*);

/* ADDRESS: GOLDDETL 0x00501c10 */
/* ADDRESS: GOLDDE 0x00513970 */
int init_GetProfileElements(char* text, int* values, int capacity)
{
	char element[256];
	int last_element;
	int count;
	char* delimiter;

	count = 0;
	last_element = 0;
	delimiter = strchr(text, ',');
	while (count < capacity) {
		memset(element, 0, sizeof(element));
		strncpy(element, text, delimiter - text);
		values[count] = atoi(element);
		count++;
		if (last_element) {
			break;
		}
		text = delimiter + 1;
		delimiter = strchr(text, ',');
		if (delimiter == 0) {
			delimiter = strchr(text, 0);
			last_element = 1;
		}
	}
	return count;
}

typedef struct {
	int jahr;
	int wert;
} TOWN_HISTORY_POINT;

/* Town profile fields used directly by the INI loader. */
typedef struct {
	char name[0x40];
	int kartenposition[2];
	unsigned char max_spieler;
	unsigned char glaube;
	unsigned char unbekannt_04a[2];
	int historie_start;
	int historie_ende;
	unsigned short waehrung;
	unsigned char unbekannt_056[0x0a];
	unsigned char land;
	unsigned char sprache;
	unsigned char unbekannt_062[2];
	TOWN_HISTORY_POINT einwohner[10];
	TOWN_HISTORY_POINT prunk[10];
	unsigned char unbekannt_104[4];
	int regenwahrscheinlichkeit[4];
	int schneewahrscheinlichkeit[4];
	int zufrierenwahrscheinlichkeit;
	unsigned char privilegien[11];
	unsigned char profildaten_137[0x2ac - 0x137];
	unsigned short importwaren[16];
	unsigned short exportwaren[16];
	int kartenoffset[2];
} TOWN_PROFILE_VIEW;

typedef char TOWN_PROFILE_VIEW_size_check[(sizeof(TOWN_PROFILE_VIEW) == 0x2f4) ? 1 : -1];

/* ADDRESS: GOLDTL 0x00517250 */
/* ADDRESS: GOLDDETL 0x00501cc0 */
/* ADDRESS: GOLDDE 0x00513a20 */
int init_ReadStadtFromProfile(char* name, int stadt_index)
{
	char staedte[8][0x40];
	int werte[0x40];
	char datei[0x104];
	char buf[0x100];
	int i;
	int count;
	int element_index;
	char* token;
	TOWN_PROFILE_VIEW* stadt;
	char* umland;

	if (stadt_index == 0) {
		memset(&gm_TownBaseBlock.gm_TownTable, 0, 4 * sizeof(TOWN_PROFILE_VIEW));
	}
	stadt = &((TOWN_PROFILE_VIEW*) gm_TownBaseBlock.gm_TownTable)[stadt_index];
	sprintf(datei, "%s%s/%s.ini", main_GfxPath, main_CitiesDataPath, name);
	GetPrivateProfileStringA("A - ALLGEMEIN", "Stadtname", "Unknown", buf, 0x100, datei);
	strcpy(stadt->name, buf);
	GetPrivateProfileStringA("A - ALLGEMEIN", "KartenPosition", "0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, stadt->kartenposition, 2);
	GetPrivateProfileStringA("A - ALLGEMEIN", "Glaube", "0", buf, 0x100, datei);
	stadt->glaube = (unsigned char) atoi(buf);
	GetPrivateProfileStringA("A - ALLGEMEIN", "HistorieStart", "1400", buf, 0x100, datei);
	stadt->historie_start = atoi(buf);
	GetPrivateProfileStringA("A - ALLGEMEIN", "HistorieEnde", "1400", buf, 0x100, datei);
	stadt->historie_ende = atoi(buf);
	GetPrivateProfileStringA("A - ALLGEMEIN", "Waehrung", "ob_GOLDGULDEN", buf, 0x100, datei);
	stadt->waehrung = gm_GetObjektByName((buf + 3));
	GetPrivateProfileStringA("A - ALLGEMEIN", "Land", "0", buf, 0x100, datei);
	stadt->land = (unsigned char) atoi(buf);
	GetPrivateProfileStringA("A - ALLGEMEIN", "Sprache", "0", buf, 0x100, datei);
	stadt->sprache = (unsigned char) atoi(buf);
	GetPrivateProfileStringA("A - ALLGEMEIN", "KartenOffset", "0, 0", buf, 0x100, datei);
	init_GetProfileElements(buf, stadt->kartenoffset, 2);
	if (stadt_index == 0) {
		count = 0;
		GetPrivateProfileStringA("A - ALLGEMEIN", "NachbarStadt", "", buf, 0x100, datei);
		token = strtok(buf, ",");
		while (token != 0) {
			if (count >= 8) {
				break;
			}
			while (*token == ' ') {
				token++;
			}
			strcpy(staedte[count], token);
			token = strtok(0, ",");
			count++;
		}
		for (i = 0; i < count; i++) {
			init_ReadStadtFromProfile(staedte[i], i + 1);
		}
	}
	GetPrivateProfileStringA("A - ALLGEMEIN", "MaxPlayer", "4", buf, 0x100, datei);
	stadt->max_spieler = (unsigned char) atoi(buf);
	for (i = 0; i < 0xa; i++) {
		sprintf(staedte[0], "Einwohner_%i", i);
		GetPrivateProfileStringA("A - EINWOHNER", staedte[0], "1400,0", buf, 0x100, datei);
		init_GetProfileElements(buf, werte, 2);
		stadt->einwohner[i].jahr = werte[0];
		stadt->einwohner[i].wert = werte[1];
	}
	for (i = 0; i < 0xa; i++) {
		sprintf(staedte[0], "Prunk_%i", i);
		GetPrivateProfileStringA("A - PRUNK", staedte[0], "1400,0", buf, 0x100, datei);
		init_GetProfileElements(buf, werte, 2);
		stadt->prunk[i].jahr = werte[0];
		stadt->prunk[i].wert = werte[1];
	}
	GetPrivateProfileStringA("B - WETTER", "Regenwahrscheinlichkeit", "0,0,0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, stadt->regenwahrscheinlichkeit, 4);
	GetPrivateProfileStringA("B - WETTER", "Schneewahrscheinlichkeit", "0,0,0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, stadt->schneewahrscheinlichkeit, 4);
	GetPrivateProfileStringA("B - WETTER", "Zufrierenwahrscheinlichkeit", "0", buf, 0x100, datei);
	stadt->zufrierenwahrscheinlichkeit = atoi(buf);
	GetPrivateProfileStringA("C - PRIVILEGIEN", "Privilegien", "0,0,0,0,0,0,0,0,0,0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, werte, 0xb);
	for (i = 0; i < 0xb; i++) {
		stadt->privilegien[i] = (unsigned char) werte[i];
	}
	for (i = 0; i < 8; i++) {
		umland = (char*) stadt + 0x145 + i * 0x12;
		element_index = 0;
		sprintf(staedte[0], "Umland%i", i);
		GetPrivateProfileStringA("E - UMLAND", staedte[0], "", buf, 0x100, datei);
		token = strtok(buf, ",");
		while (token != 0) {
			if (element_index >= 0xa) {
				break;
			}
			while (*token == ' ') {
				token++;
			}
			if (element_index == 0) {
				umland[-1] = (unsigned char) gm_FindGebaeudePrototypeByName((token + 3));
			}
			else if (element_index == 1) {
				umland[0] = (unsigned char) atoi(token);
			}
			else {
				*(unsigned short*) ((char*) stadt + 0x142 + i * 0x12 + element_index * 2) =
					gm_GetObjektByName((token + 3));
			}
			token = strtok(0, ",");
			element_index++;
		}
	}
	GetPrivateProfileStringA("F - GESETZE", "Verfassungsgesetze", "0,0,0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, (int*) ((char*) stadt + 0x1dc), 0xc);
	GetPrivateProfileStringA("F - GESETZE", "Finanzgesetze", "0,0,0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, (int*) ((char*) stadt + 0x20c), 0xc);
	GetPrivateProfileStringA("F - GESETZE", "Strafgesetze", "0,0,0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, (int*) ((char*) stadt + 0x22c), 0xc);
	GetPrivateProfileStringA("F - GESETZE", "Gildengesetze", "0,0,0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, (int*) ((char*) stadt + 0x25c), 0xc);
	GetPrivateProfileStringA("F - GESETZE", "Kirchengesetze", "0,0,0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, (int*) ((char*) stadt + 0x274), 0xc);
	GetPrivateProfileStringA("F - GESETZE", "DiebeRaeubergesetze", "0,0,0,0", buf, 0x100, datei);
	init_GetProfileElements(buf, (int*) ((char*) stadt + 0x290), 0xc);
	{
		char sep[2] = ",";

		element_index = 0;
		GetPrivateProfileStringA("KONTOR", "Import", "", buf, 0x100, datei);
		token = strtok(buf, sep);
		while (token != 0) {
			if (element_index >= 0x10) {
				break;
			}
			while (isspace(*token)) {
				token++;
			}
			stadt->importwaren[element_index] = gm_GetObjektByName((token + 3));
			token = strtok(0, sep);
			element_index++;
		}
	}
	{
		char sep[2] = ",";

		element_index = 0;
		GetPrivateProfileStringA("KONTOR", "Export", "", buf, 0x100, datei);
		token = strtok(buf, sep);
		while (token != 0) {
			if (element_index >= 0x10) {
				break;
			}
			while (isspace(*token)) {
				token++;
			}
			stadt->exportwaren[element_index] = gm_GetObjektByName((token + 3));
			token = strtok(0, sep);
			element_index++;
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00502580 */
/* ADDRESS: GOLDDE 0x005142e0 */
int txt_GetCitySelectInfo(char* key, char* out)
{
	char buf[256];
	int r;

	sprintf(buf, "_STADTAUSWAHL_%s_INFO+0", key);
	strupr(buf);
	r = txt_FindEntryIndex(buf);
	if (r != -1) {
		strcpy(out, txt_TextTable.txt_TextEntries[r]);
		return 1;
	}
	strcpy(out, key);
	return 1;
}
