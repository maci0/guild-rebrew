#ifndef D3_SCENE_VISIT_H
#define D3_SCENE_VISIT_H

#ifdef REBREW_GOLD
char d3_EnumObjectsUniverse(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);

/* Gold 0x438d40 follows children at +0x1fc and siblings at +0x1f0. */
#define d3_EnumObjectsUniverse(scene, node, flags, callback, context)                                                  \
	d3_EnumObjectsUniverse(                                                                                            \
		(char*) (scene),                                                                                               \
		(char*) (node),                                                                                                \
		(flags),                                                                                                       \
		(char (*)(char*, void*))(callback),                                                                            \
		(void*) (context)                                                                                              \
	)
#endif

#endif
