int vfs_ReadDword(int, void *);

/* ADDRESS: GOLD 0x0044f390 */
/* ADDRESS: GOLDTL 0x0044dcc0 */
/* ADDRESS: GOLDDE 0x00443a00 */
int d3_ReadMatUvwRotate(int a1, int *a2)
{
	return vfs_ReadDword(a1, ((char *) a2[4] + a2[2] * 0xe0 + 0xdc));
}
