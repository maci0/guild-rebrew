

#include <string.h>

extern char* evt_CurrentScript;
extern char g_6795b4[];
extern char g_6795a8[];
extern char g_679584[];
extern char g_679564[];
extern char g_679554[];
extern char g_679540[];

void* __cdecl m_alloc(int size, char* tag);
void __cdecl m_FreeTracked(void* p);
void __cdecl evt_ReadToken(int, int*);
int __cdecl evt_ParseVarDecl(char* g, int v);
void __cdecl evt_IncludeScript(void);
void __cdecl evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDE 0x00422960 */
/* ADDRESS: GOLD 0x00429670 */
int __cdecl evt_ParseScript(char* g)
{
	int tok[0x19];
	int* a;
	int* b;
	char* saved;
	int depth;

	depth = 0;
	a = (int*) m_alloc(0x5300, g_6795b4);
	b = (int*) m_alloc(0x1800, g_6795a8);
	*a = 0;
	*b = 0;
	*(void**) (g + 0x108) = m_alloc(0x1800, g_6795a8);
	*(void**) (g + 0x10c) = m_alloc(0x5300, g_6795b4);
	saved = evt_CurrentScript;
	evt_CurrentScript = g;
	*(int*) (g + 0x118) = *(int*) (g + 0x11c);
	for (;;) {
		evt_ReadToken(*(int*) (evt_CurrentScript + 0x118), tok);
		if (tok[0] == 8 && depth == 0) {
			if (evt_ParseVarDecl(g, tok[1]) == 0) {
				m_FreeTracked(a);
				m_FreeTracked(b);
				m_FreeTracked(*(void**) (g + 0x108));
				*(void**) (g + 0x108) = 0;
				m_FreeTracked(*(void**) (g + 0x10c));
				*(void**) (g + 0x10c) = 0;
				return 0;
			}
			continue;
		}
		if (tok[0] == 1) {
			if (tok[1] == 8) {
				depth++;
			} else if (tok[1] == 9) {
				depth--;
			}
		}
		if (depth < 0) {
			evt_LogScriptError(g, *(int*) (g + 0x118), g_679564);
			m_FreeTracked(a);
			m_FreeTracked(b);
			m_FreeTracked(*(void**) (g + 0x108));
			*(void**) (g + 0x108) = 0;
			m_FreeTracked(*(void**) (g + 0x10c));
			*(void**) (g + 0x10c) = 0;
			return 0;
		}
		if (tok[0] == 0xa) {
			if (tok[1] == 5) {
				evt_IncludeScript();
			}
		} else if (tok[0] == 0xc) {
			break;
		}
	}
	if (depth != 0) {
		evt_LogScriptError(g, 0, g_679584);
		m_FreeTracked(a);
		m_FreeTracked(b);
		m_FreeTracked(*(void**) (g + 0x108));
		*(void**) (g + 0x108) = 0;
		m_FreeTracked(*(void**) (g + 0x10c));
		*(void**) (g + 0x10c) = 0;
		return 0;
	}
	if (*(int*) (g + 0x114) != 0) {
		memcpy(b, *(void**) (g + 0x108), *(int*) (g + 0x114) * 0x30);
		m_FreeTracked(*(void**) (g + 0x108));
		*(void**) (g + 0x108) = 0;
		*(void**) (g + 0x108) = m_alloc(*(int*) (g + 0x114) * 0x30, g_679554);
		memcpy(*(void**) (g + 0x108), b, *(int*) (g + 0x114) * 0x30);
	} else {
		m_FreeTracked(*(void**) (g + 0x108));
		*(void**) (g + 0x108) = 0;
	}
	if (*(int*) (g + 0x110) != 0) {
		memcpy(a, *(void**) (g + 0x10c), *(int*) (g + 0x110) * 0x14c);
		m_FreeTracked(*(void**) (g + 0x10c));
		*(void**) (g + 0x10c) = 0;
		*(void**) (g + 0x10c) = m_alloc(*(int*) (g + 0x110) * 0x14c, g_679540);
		memcpy(*(void**) (g + 0x10c), a, *(int*) (g + 0x110) * 0x14c);
	} else {
		m_FreeTracked(*(void**) (g + 0x10c));
		*(void**) (g + 0x10c) = 0;
	}
	evt_CurrentScript = saved;
	m_FreeTracked(a);
	m_FreeTracked(b);
	return 1;
}
