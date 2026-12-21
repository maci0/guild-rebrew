/* clang-format off */
#include "../Error/error.h"
#include "../m_alloc/m_alloc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "rebrew_types.h"
#include "rebrew_globals.h"
/* clang-format on */

#pragma intrinsic(memcpy, memset)

int gm_EntityAccumulate(void*);
int gm_RemoveLinkedNodeById(int*, int);

int d3_RemoveObjectAnim(int);

/* ADDRESS: GOLDDETL 0x0040e1d0 */
/* ADDRESS: GOLDDE 0x0040e4c0 */
char d3_RemoveAnimationIfNameContains(int a, int b)
{
	if (strstr((char*) a, (char*) b) != 0) {
		d3_RemoveObjectAnim(a);
	}
	return 1;
}
