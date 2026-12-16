#ifndef D3_GOLD_SCENE_LOOKUP_H
#define D3_GOLD_SCENE_LOOKUP_H

#ifdef REBREW_GOLD
char* d3_FindSceneObjectGold(char* rootObj, int flags, char* matchPtr, char* matchName);

/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObjectGold((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif

#endif
