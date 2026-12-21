#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/script_token_kinds.h"
#include "Develop/DieGildeAddOn/game/script_value_types.h"

#include <string.h>
struct tok_428d50 {
	int type;
	union {
		char text[0x60];
		int num;
	} u;
};
/* SIZE 0x64 */

struct var_428d50 {
	int type : 4;
	int pad4 : 28;
	char pad4b[0x28];
	char* data;
};
/* SIZE 0x30 */

extern char* evt_CurrentScript;
extern char evt_StringResult[];

void evt_ReadToken(int lex, struct tok_428d50* t);
int evt_EvaluateExpression(int a);

/* Parses an assignment, increment or decrement on a script variable. */
/* ADDRESS: GOLD 0x0042a480 */
/* ADDRESS: GOLDTL 0x00428d50 */
/* ADDRESS: GOLDDETL 0x00423770 */
/* ADDRESS: GOLDDE 0x0042a480 */
int evt_ParseVariableAssignment(struct var_428d50* v)
{
	struct tok_428d50 t;
	int idx;

	idx = 0;
	evt_ReadToken((((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32), &t);
	if (t.type != evt_TOKEN_DELIMITER) {
		goto done;
	}
	if (t.u.num == 0x1b) {
		idx = evt_EvaluateExpression(idx);
		evt_ReadToken((((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32), &t);
	}
	switch (t.u.num) {
	case 2:
		if (v->type == evt_TYPE_INT) {
			((int*) v->data)[idx] = evt_EvaluateExpression(0);
		}
		else if (v->type == evt_TYPE_BYTE) {
			v->data[idx] = evt_EvaluateExpression(0);
		}
		else if (v->type == evt_TYPE_FLOAT) {
			((float*) v->data)[idx] = evt_EvaluateExpression(0);
		}
		else if (v->type == evt_TYPE_STRING) {
			if (evt_EvaluateExpression(0) != 0) {
				strcpy(v->data + idx * 0x60, evt_StringResult);
			}
		}
		break;
	case 3:
		if (v->type == evt_TYPE_INT) {
			((int*) v->data)[idx]++;
		}
		else if (v->type == evt_TYPE_BYTE) {
			v->data[idx]++;
		}
		break;
	case 5:
		if (v->type == evt_TYPE_INT) {
			((int*) v->data)[idx]--;
		}
		else if (v->type == evt_TYPE_BYTE) {
			v->data[idx]--;
		}
		break;
	}
done:
	return 0;
}
