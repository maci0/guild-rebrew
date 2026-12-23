#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
#include <string.h>
#include <windows.h>

extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_data.h"

typedef struct HMT_HIST_REC {
	int id;
	int begin;
	int end;
	char nname[16];
	char vname[16];
} HMT_HIST_REC;
/* SIZE 0x2c */

typedef struct HMT_HIST_PAIR {
	int n0;
	int n1;
	HMT_HIST_REC* r0;
	HMT_HIST_REC* r1;
} HMT_HIST_PAIR;
/* SIZE 0x10 */

int hmt_WriteHistoricalDfn(HMT_HIST_PAIR* p);

/* ADDRESS: GOLD 0x004ac440 */
/* ADDRESS: GOLDTL 0x004ac560 */
/* ADDRESS: GOLDDETL 0x0049a8a0 */
/* ADDRESS: GOLDDE 0x004ac440 */
unsigned int hmt_CreateBinaryFile(void)
{
	char path[0x104];
	char buf[0x100];
	char key[0x20];

	int i;
	int id;
	char* p;
	HMT_HIST_PAIR hist;

	memset(&hist, 0, sizeof(hist));

	GetModuleFileNameA((HMODULE) main_Instance, path, 0x104);
	p = strrchr(path, '\\');
	p[1] = 0;
	strcat(path, "historical.ini");
	GetPrivateProfileStringA("main", "kcnt", str_empty, buf, 0x100, path);
	hist.n1 = atoi(buf);
	if (hist.n1 <= 0) {
		return 0xffffffff;
	}
	GetPrivateProfileStringA("main", "pcnt", str_empty, buf, 0x100, path);
	hist.n0 = atoi(buf);
	if (hist.n0 <= 0) {
		return 0xffffffff;
	}
	hist.r1 = m_alloc((unsigned int) hist.n1 * sizeof(HMT_HIST_REC), "hmt_CreateBinaryFile");
	if (hist.r1 == 0) {
		goto err;
	}
	hist.r0 = m_alloc((unsigned int) hist.n0 * sizeof(HMT_HIST_REC), "hmt_CreateBinaryFile");
	if (hist.r0 == 0) {
		goto err;
	}
	memset(hist.r1, 0, (unsigned int) hist.n1 * sizeof(HMT_HIST_REC));
	memset(hist.r0, 0, (unsigned int) hist.n0 * sizeof(HMT_HIST_REC));
	id = 0;
	for (i = 0; i < hist.n1; i++) {
		hist.r1[i].id = id;
		id++;
		sprintf(key, "k_%i", i);
		GetPrivateProfileStringA(key, "begin", "-1", buf, 0x100, path);
		hist.r1[i].begin = atoi(buf);
		GetPrivateProfileStringA(key, "vname", str_empty, buf, 0x100, path);
		strncpy(hist.r1[i].nname, buf, 0xf);
		GetPrivateProfileStringA(key, "nname", str_empty, buf, 0x100, path);
		strncpy(hist.r1[i].vname, buf, 0xf);
		GetPrivateProfileStringA(key, "end", "-1", buf, 0x100, path);
		hist.r1[i].end = atoi(buf);
	}
	for (i = 0; i < hist.n0; i++) {
		hist.r0[i].id = id;
		id++;
		sprintf(key, "p_%i", i);
		GetPrivateProfileStringA(key, "begin", "-1", buf, 0x100, path);
		hist.r0[i].begin = atoi(buf);
		GetPrivateProfileStringA(key, "vname", str_empty, buf, 0x100, path);
		strncpy(hist.r0[i].nname, buf, 0xf);
		GetPrivateProfileStringA(key, "nname", str_empty, buf, 0x100, path);
		strncpy(hist.r0[i].vname, buf, 0xf);
		GetPrivateProfileStringA(key, "end", "-1", buf, 0x100, path);
		hist.r0[i].end = atoi(buf);
	}
	if (hmt_WriteHistoricalDfn(&hist) != 0) {
		goto err;
	}
	m_FreeTracked(hist.r1);
	hist.r1 = 0;
	m_FreeTracked(hist.r0);
	return 0;
err:
	if (hist.r1 != 0) {
		m_FreeTracked(hist.r1);
		hist.r1 = 0;
	}
	if (hist.r0 != 0) {
		m_FreeTracked(hist.r0);
	}
	return 0xffffffff;
}
