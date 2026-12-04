#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
int __cdecl d3_GetMeshMemorySize(char* a);
int __cdecl d3_GetAnimMemorySize(char* a);


/* Sums into *size the bytes the parts of o selected by flags occupy. */
/* ADDRESS: GOLDTL 0x00459ea0 */
unsigned char __cdecl d3_CalculateObjectMemorySize(D3_OBJECT_VIEW_TL* o, unsigned int flags, int* size)
{
	unsigned char r;
	int i;
	int j;
	int n;
	char* p;

	r = 0;
	if (o != 0 && size != 0) {
		d3_ResetMemoryCountFlags(flags);
		*size = 0;
		if (flags & 1) {
			*size = 0x228;
			if (*(int*) (((char *) o) + 0x1e8) != 0) {
				*size = 0x3d4;
			}
		}
		if (o->zeichendaten.p != 0) {
			if (flags & 1) {
				*size += 0x1640;
				for (i = 0; i < *(unsigned char*) (o->zeichendaten.p + 0x163c); i++) {
					if (*(int*) (o->zeichendaten.p + i * 0x4a4 + 0x410) != 0 &&
					    (p = *(char**) (o->zeichendaten.p + i * 0x4a4 + 0x40c)) != 0) {
						*size += *(int*) (p + 0x1e4) * 4;
					}
				}
			}
			if (flags & 2) {
				for (i = 0; i < *(unsigned char*) (o->zeichendaten.p + 0x163c); i++) {
					p = *(char**) (o->zeichendaten.p + i * 0x4a4 + 0x40c);
					if (p != 0) {
						*size += d3_GetMeshMemorySize(p);
					}
				}
				p = *(char**) (o->zeichendaten.p + 0x11f8);
				if (p != 0) {
					*size += d3_GetMeshMemorySize(p);
				}
			}
			if (flags & 8) {
				for (i = 0; i < *(unsigned char*) (o->zeichendaten.p + 0x163c); i++) {
					if (*(o->zeichendaten.p + i * 0x4a4 + 0x594) != 0) {
						for (j = 0; j < 3; j++) {
							p = *(char**) (o->zeichendaten.p + i * 0x4a4 + j * 0x7c + 0x484);
							if (p != 0) {
								*size += d3_GetAnimMemorySize(p);
							}
						}
					}
				}
			}
			if (flags & 0x80) {
				for (i = 0; i < *(unsigned char*) (o->zeichendaten.p + 0x163c); i++) {
					n = 0;
					if ((p = *(char**) (o->zeichendaten.p + i * 0x4a4 + 0x40c)) != 0 &&
					    *(int*) (o->zeichendaten.p + i * 0x4a4 + 0x410) != 0) {
						n = *(int*) (p + 0x1e4);
					}
					for (j = 0; j < n; j++) {
						*size += d3_GetTextureMemorySize(
							(*(char***) (o->zeichendaten.p + i * 0x4a4 + 0x410))[j], 1);
					}
				}
			}
		}
		if ((flags & 0x20) && o->f_1d0.ip != 0) {
			*size += 0x44;
			*size += *o->f_1d0.ip * 0x58;
		}
		if ((flags & 0x40) && o->f_1d4.s32 != 0) {
			*size += 0x39c;
		}
		r = 1;
	}
	return r;
}
