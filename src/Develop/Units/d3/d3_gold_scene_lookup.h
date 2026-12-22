#ifndef D3_GOLD_SCENE_LOOKUP_H
#define D3_GOLD_SCENE_LOOKUP_H

#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object.h"

/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif

#endif
