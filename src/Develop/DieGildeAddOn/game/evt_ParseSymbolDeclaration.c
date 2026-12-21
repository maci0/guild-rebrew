#include <string.h>

/* SIZE 0x64 */
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/script_token_kinds.h"
struct tok_425fe0 {
	int type;
	union {
		char text[0x60];
		char* sym;
		int num;
	} u;
};

void evt_ReadToken(int lex, struct tok_425fe0* t);
void evt_LogScriptError(char* g, int h, const char* msg);
void evt_RequestScriptExit(char* g);
char* evt_AllocateLocalVariable(char* obj, int mode, int size, char* name);

/* ADDRESS: GOLD 0x004277c0 */
/* ADDRESS: GOLDTL 0x00425fe0 */
/* ADDRESS: GOLDDETL 0x00420ab0 */
/* ADDRESS: GOLDDE 0x004277c0 */
int evt_ParseSymbolDeclaration(char* g, int arg)
{
	struct tok_425fe0 t;
	char name[0x20];
	int kind;
	int r;

	kind = 1;
	r = 0;
	evt_ReadToken((((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32), &t);
	if (t.type != evt_TOKEN_TEXT && (t.type != evt_TOKEN_SYMBOL || *(int*) (t.u.sym + 0x28) != 0)) {
		if (t.type == evt_TOKEN_SYMBOL) {
			evt_LogScriptError(
				g,
				(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32),
				"Syntax error: Propably duplicate symbol..."
			);
		}
		else {
			evt_LogScriptError(g, (((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32), "Syntax error: unknown");
		}
		evt_RequestScriptExit(g);
	}
	else {
		if (t.type == evt_TOKEN_TEXT) {
			strcpy(name, t.u.text);
		}
		else {
			strcpy(name, t.u.sym + 4);
		}
		evt_ReadToken((((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32), &t);
		if (t.type == evt_TOKEN_DELIMITER && t.u.num == 0x1b) {
			evt_ReadToken((((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32), &t);
			if (t.type == evt_TOKEN_INTEGER) {
				kind = t.u.num;
			}
		}
		r = (int) evt_AllocateLocalVariable(g, arg, kind, name);
	}
	return r;
}
