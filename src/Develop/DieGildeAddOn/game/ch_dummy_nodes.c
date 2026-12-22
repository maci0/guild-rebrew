#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

typedef struct CH_DUMMY_PICKS {
	char* item[0x20];
	int count;
} CH_DUMMY_PICKS;
/* Inferred 32-pointer result view; native stack allocation is 0x84 bytes. */

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, void* callback, CH_DUMMY_PICKS* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
int ch_CollectMatchingDummyNodes(char*, CH_DUMMY_PICKS*);

/* Original source-unit home is unproved; retained beside its selection caller. */
/* ADDRESS: GOLD 0x00406340 */
/* ADDRESS: GOLDTL 0x00406ee0 */
/* ADDRESS: GOLDDETL 0x00406080 */
/* ADDRESS: GOLDDE 0x00406340 */
int ch_CollectMatchingDummyNodes(char* object, CH_DUMMY_PICKS* picks)
{
	char names[15][64] = {
		"dummy_WAIT",
		"dummy_FEGEN1",
		"dummy_FEGEN2",
		"dummy_FEGEN3",
		"dummy_FEGEN4",
		"dummy_PAUSE",
		"dummy_PAUSE2",
		"dummy_AUSGANGdummy_LAUFEN1",
		"dummy_LAUFEN2",
		"dummy_LAUFEN3",
		"dummy_LAUFEN4",
		"dummy_STEHPLATZ_01",
		"dummy_STEHPLATZ_02",
		"dummy_STEHPLATZ_03"
	};
	int i;

	for (i = 0; i < 15; i++) {
		if (names[i][0] != 0 && strstr(object, names[i]) != 0) {
			picks->item[picks->count] = object;
			picks->count++;
			break;
		}
	}
	return picks->count < 32;
}

/* Block fill: zero (or, for the value variant, fill with the low byte of eax)
 * the ebx bytes at edi: bytewise up to a 4-byte boundary, then dwords, then
 * the tail. Inputs: edi destination, ebx byte count. Clobbers eax, ebx, ecx
 * and edi; the compiler saves the ebx and edi it sees used. Asm because the
 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling
 * emits this sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x00406790 */
/* ADDRESS: GOLDTL 0x00407330 */
/* ADDRESS: GOLDDETL 0x004064d0 */
/* ADDRESS: GOLDDE 0x00406790 */
char* ch_SelectRandomDummy(void)
{
	CH_DUMMY_PICKS p;

	memset(&p, 0, sizeof(p));
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0x100, (void*) ch_CollectMatchingDummyNodes, &p);
	if (p.count == 0) {
		return 0;
	}
	return p.item[(unsigned short) ch_RandomIndex(p.count)];
}
