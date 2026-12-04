typedef void* HWND;

extern HWND g_774940;
extern char g_6a3448[];




int sprintf(char*, const char*, ...);
__declspec(dllimport) int __stdcall CreateDirectoryA(const char*, void*);
void InitializeLogAndErrorHandler(void*, void*, int, int);
void m_init(int);
int tr_AllocTraceBuffer(unsigned short count);
void vfs_init(char*, int);
void tb_StartTimer(int, int);
void main_ShutdownEngine(void);
void main_NoopCrashCallback(void);

/* ADDRESS: GOLDDE 0x0051ff10 */
int main_InitRuntime(void)
{
	char path[0x104];

	InitializeLogAndErrorHandler((void*) main_ShutdownEngine, (void*) main_NoopCrashCallback, (int) g_774940, 0x10);
	m_init(0xbb80);
	tr_AllocTraceBuffer(0x80);
	sprintf(path, "%sgamedata\\Screenshots", g_6a3448);
	CreateDirectoryA(path, 0);
	vfs_init(g_6a3448, 0);
	tb_StartTimer(0xe, 0);
	return 1;
}
