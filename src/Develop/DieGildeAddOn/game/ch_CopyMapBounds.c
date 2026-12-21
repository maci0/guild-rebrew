typedef struct Vec3i {
	int x;
	int y;
	int z;
} Vec3i;

/* ADDRESS: GOLD 0x004076c0 */
/* ADDRESS: GOLDTL 0x00408250 */
/* ADDRESS: GOLDDETL 0x004073f0 */
/* ADDRESS: GOLDDE 0x004076c0 */
void ch_CopyMapBounds(Vec3i* dst, Vec3i* src)
{
	*dst = *src;
}
