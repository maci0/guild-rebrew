#include "strings.h"

const char* const strings[S_COUNT][2] = {
	/* S_SUBTITLE */ {"The Guild · Gold Edition", "Die Gilde · Gold-Edition"},
	/* S_TAB_PLAY */ {"Play", "Spielen"},
	/* S_TAB_FIXES */ {"Fixes", "Korrekturen"},
	/* S_TAB_SETTINGS */ {"Settings", "Optionen"},
	/* S_TAB_GAMES */ {"Games", "Spiele"},
	/* S_INITIAL */ {"B", "K"},
	/* S_PREAMBLE */
	{"e it known to all who read this charter: its bearer may practise any trade in this town, under the rules named "
	 "in "
	 "the seal.",
	 "und und zu wissen sei allen, die dies lesen: Der Träger dieses Briefes darf in dieser Stadt jedes Gewerbe "
	 "treiben, "
	 "nach den Regeln, die das Siegel nennt."},
	/* S_LANGUAGE */ {"Language", "Sprache"},
	/* S_EDITION */ {"Edition", "Ausgabe"},
	/* S_TL */ {"T&L", "T&L"},
	/* S_TL_TEXT */
	{"Direct3D 8, lit by the graphics card. The better choice today.",
	 "Direct3D 8. Licht per Grafikkarte, heute die bessere Wahl."},
	/* S_CLASSIC */ {"Classic", "Klassisch"},
	/* S_CLASSIC_TEXT */
	{"DirectDraw. Try this one if the other shows errors.", "DirectDraw. Für den Fall, dass die andere Fehler zeigt."},
	/* S_SCREEN */ {"Screen", "Bild"},
	/* S_FULL */ {"Full screen", "Vollbild"},
	/* S_WINDOW */ {"Window", "Fenster"},
	/* S_SIZE */ {"Size", "Größe"},
	/* S_RULES */ {"Seal", "Siegel"},
	/* S_RULES_TEXT */
	{"Match this code with other players to use the same rules.", "Gleicher Code, gleiche Regeln im Netzwerkspiel."},
	/* S_RULES_NONE */ {"The rules of 2002, unchanged.", "Die Regeln von 2002, unverändert."},
	/* S_PLAY */ {"Play", "Spielen"},
	/* S_READY_ONE */ {"Ready, with one fix.", "Bereit, mit einer Korrektur."},
	/* S_READY */ {"Ready, with %d fixes.", "Bereit, mit %d Korrekturen."},
	/* S_READY_NONE */ {"Ready, without fixes.", "Bereit, ohne Korrekturen."},
	/* S_MISSING */ {"The %s game was not found.", "Das Spiel auf %s wurde nicht gefunden."},
	/* S_MISSING_LINK */ {"Show me where it is", "Ordner angeben"},
	/* S_NO_EDITION */ {"This copy lacks the chosen edition.", "Dieser Kopie fehlt die gewählte Ausgabe."},
	/* S_UNKNOWN */
	{"Ready. This version is unknown, so it starts without fixes.",
	 "Bereit. Diese Version ist unbekannt und startet ohne Korrekturen."},
	/* S_WRAPPED */
	{"Ready. Steam seals this copy, so it starts without fixes.",
	 "Bereit. Steam versiegelt diese Kopie, sie startet ohne Korrekturen."},
	/* S_STARTING */ {"The town wakes up …", "Die Stadt erwacht …"},
	/* S_RUNNING */ {"The game is running.", "Das Spiel läuft."},
	/* S_FIXES_ON */ {"%d of %d are on", "%d von %d sind an"},
	/* S_RECOMMENDED */ {"Recommended", "Empfohlen"},
	/* S_ALL */ {"All", "Alle"},
	/* S_NONE */ {"None", "Keine"},
	/* S_COMFORT */ {"For this computer", "Für diesen Computer"},
	/* S_COMFORT_TEXT */
	{"Stability and display. They do not touch the rules.", "Stabilität und Anzeige. Die Regeln bleiben gleich."},
	/* S_RULE */ {"House rules", "Hausregeln"},
	/* S_RULE_TEXT */
	{"They change how the game plays, and the arms on the seal.",
	 "Sie ändern den Spielverlauf und das Wappen im Siegel."},
	/* S_NOT_HERE */ {"not in this edition", "nicht in dieser Ausgabe"},
	/* S_SOUND */ {"Sound", "Klang"},
	/* S_MASTER */ {"Overall", "Gesamt"},
	/* S_MUSIC */ {"Music", "Musik"},
	/* S_EFFECTS */ {"Effects", "Effekte"},
	/* S_SPEECH */ {"Speech", "Sprache"},
	/* S_HABITS */ {"Game", "Spiel"},
	/* S_INTRO */ {"Show the intro film", "Vorspann zeigen"},
	/* S_TOOLTIPS */ {"Explain things at the mouse pointer", "Erklärungen am Mauszeiger"},
	/* S_INVERT */ {"Invert the mouse", "Maus umkehren"},
	/* S_NETWORK */ {"Network", "Netzwerk"},
	/* S_NAME */ {"First name", "Vorname"},
	/* S_FAMILY */ {"Family name", "Familienname"},
	/* S_JOIN */ {"Join this game at the start:", "Beim Start diesem Spiel beitreten:"},
	/* S_ADDRESS */ {"Address", "Adresse"},
	/* S_PORT */ {"Port", "Port"},
	/* S_LAUNCHER */ {"Launcher", "Starter"},
	/* S_MOTION */ {"Keep the town alive", "Die Stadt bewegt sich"},
	/* S_SOUNDS */ {"Sounds", "Klänge"},
	/* S_NEEDS_GAME */
	{"These are kept in the game folder. Add a game first.",
	 "Das steht im Spielordner. Bitte zuerst ein Spiel angeben."},
	/* S_GAMES_TEXT */
	{"The launcher starts your own copies. It never changes their programs.",
	 "Der Starter nutzt Ihre eigenen Kopien. Deren Programme ändert er nie."},
	/* S_GAMES_EMPTY */ {"No game found yet", "Noch kein Spiel gefunden"},
	/* S_GAMES_HOW */
	{"Install Europa 1400: The Guild Gold Edition, from GOG, Steam or the disc. Then search again, or choose its "
	 "folder.",
	 "Installieren Sie Europa 1400: Die Gilde Gold-Edition von GOG, Steam oder der CD. Suchen Sie dann erneut, oder "
	 "geben "
	 "Sie den Ordner an."},
	/* S_ADD */ {"Add a folder", "Ordner angeben"},
	/* S_SEARCH */ {"Search again", "Erneut suchen"},
	/* S_SEARCHING */ {"Searching …", "Suche läuft …"},
	/* S_OPEN */ {"Open folder", "Ordner öffnen"},
	/* S_FORGET */ {"Forget", "Vergessen"},
	/* S_BOTH */ {"T&L and Classic", "T&L und Klassisch"},
	/* S_KNOWN */ {"version 2.06, fixes available", "Version 2.06, Korrekturen verfügbar"},
	/* S_STRANGE */ {"unknown version, no fixes", "unbekannt, keine Korrekturen"},
	/* S_STEAM */ {"sealed by Steam, no fixes", "versiegelt, keine Korrekturen"},
	/* S_REPAIR */
	{"Invalid folder paths in game.ini will be repaired at the start.",
	 "Ungültige Ordner in game.ini werden beim Start berichtigt."},
	/* S_IN_USE */ {"selected", "gewählt"},
	/* S_NOT_A_GAME */ {"There is no Gold Edition in that folder.", "In diesem Ordner liegt keine Gold-Edition."},
	/* S_ADDED */ {"Game added.", "Spiel hinzugefügt."},
	/* S_E_START */ {"Windows could not start the game.", "Windows konnte das Spiel nicht starten."},
	/* S_E_BYTES */
	{"The program differs from the known version. Nothing was changed.",
	 "Das Programm weicht von der bekannten Version ab. Nichts wurde geändert."},
	/* S_E_WRITE */ {"game.ini could not be written.", "game.ini konnte nicht geschrieben werden."},
	/* S_E_ALREADY */ {"The game is already running.", "Das Spiel läuft bereits."},
	/* S_HOLE */
	{"A minute up there, a whole night down here.", "Dort oben eine Minute, hier unten eine ganze Nacht."},
	/* S_COPY_CODE */ {"Copy code", "Code kopieren"},
	/* S_COPY */ {"Copy", "Kopieren"},
	/* S_COPIED */ {"Copied", "Kopiert"},
	/* S_RETRY */ {"Retry", "Erneut"},
};
