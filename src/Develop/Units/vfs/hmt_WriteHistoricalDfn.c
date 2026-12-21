unsigned int vfs_fwrite(void*, int, int, void*);
#include "Develop/Units/vfs/vfs.h"

struct rec_4ac9c0 {
	int id;
	int begin;
	int end;
	char nname[16];
	char vname[16];
};
/* SIZE 0x2c */

struct hist_4ac9c0 {
	int n0;
	int n1;
	struct rec_4ac9c0* r0;
	struct rec_4ac9c0* r1;
};
/* SIZE 0x10 */

/* ADDRESS: GOLD 0x004ac8a0 */
/* ADDRESS: GOLDTL 0x004ac9c0 */
/* ADDRESS: GOLDDETL 0x0049ad00 */
/* ADDRESS: GOLDDE 0x004ac8a0 */
int hmt_WriteHistoricalDfn(struct hist_4ac9c0* h)
{
	int magic;
	void* f;
	int i;

	magic = 0x68466153;
	f = vfs_Tfopen("/gamedata/ai/historical.dfn", "wb", vfs_RootDir);
	if (f == 0) {
		goto out;
	}
	if (vfs_fwrite(&magic, 4, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&h->n0, 4, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&h->n1, 4, 1, f) <= 0) {
		goto fail;
	}
	for (i = 0; i < h->n0; i++) {
		if (vfs_fwrite(&h->r0[i].id, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&h->r0[i].begin, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&h->r0[i].end, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(h->r0[i].nname, 0x10, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(h->r0[i].vname, 0x10, 1, f) <= 0) {
			goto fail;
		}
	}
	for (i = 0; i < h->n1; i++) {
		if (vfs_fwrite(&h->r1[i].id, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&h->r1[i].begin, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&h->r1[i].end, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(h->r1[i].nname, 0x10, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(h->r1[i].vname, 0x10, 1, f) <= 0) {
			goto fail;
		}
	}
	CloseVfsStream(f);
	return 0;
fail:
	CloseVfsStream(f);
out:
	return -1;
}
