/* SIZE 0x30 */
typedef struct {
	char pad[0x24];
	int elementzahl;
	char pad2[0x30 - 0x28];
} EVT_VAR_INFO;

/* SIZE 0x124 */
typedef struct {
	char pad[0x108];
	EVT_VAR_INFO* variablen;
	int funktionsadresse;
	int anzahl_funktionen;
	int anzahl_variablen;
	int skript_text_zeiger;
	int skript_text_basis;
	int skript_text_laenge;
} EVT_SCRIPT_SIZE_INFO;

int evt_CalcScriptMemSize(EVT_SCRIPT_SIZE_INFO* s)
{
	int size_bytes;
	int i;

	size_bytes = s->anzahl_funktionen * 0x14c + s->anzahl_variablen * 0x30 + s->skript_text_laenge + 0xc98;
	for (i = 0; i < s->anzahl_variablen; i++) {
		size_bytes += s->variablen[i].elementzahl * 4;
	}
	return size_bytes;
}
