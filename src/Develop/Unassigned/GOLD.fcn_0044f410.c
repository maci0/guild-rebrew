int __cdecl vfs_ReadDword(int handle, int *out);

typedef struct tagREC {
    int a[6];
    int x;
    int y;
    int z;
    int b[5];
} REC;

typedef struct tagLOAD {
    int p0[6];
    int index;
    int p1;
    REC *recs;
    int p2[2];
    int base;
} LOAD;
/* ADDRESS: GOLD 0x0044f410 */
void __cdecl d3_ReadObjectPosition(int fp, LOAD *ld)
{
    int v;

    vfs_ReadDword(fp, &v);
    ld->recs[ld->index].x = ld->base + v;

    vfs_ReadDword(fp, &v);
    ld->recs[ld->index].y = ld->base + v;

    vfs_ReadDword(fp, &v);
    ld->recs[ld->index].z = ld->base + v;
}
