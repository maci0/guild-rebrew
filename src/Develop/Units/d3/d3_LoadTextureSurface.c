#include "Develop/Units/d3/client_scene_resources.h"

/* ADDRESS: GOLD 0x00460e40 */
void d3_LoadTextureSurface(SCENE_RESOURCE* resource, int selector)
{
	extern int d3_DefaultMipLevels;
	extern int d3_TextureBankCount;
	extern int dd_ComResult;
	int zero;
	unsigned int i;
	SCENE_RESOURCE* entry;
	void* p;
	void* q;
	void** p60;
	void** p64;
	unsigned char saved;
	int res;
	int mip;
	int store;
	unsigned char flags;
	unsigned char tmp;
	zero = 0;
	if (resource == (SCENE_RESOURCE*) zero) {
		return;
	}
	if (*(int*) ((char*) resource + 64) <= zero) {
		return;
	}
	if (*(unsigned char*) ((char*) resource + 104) & 2) {
		resource = (SCENE_RESOURCE*) ((char*) d3_TextureBank + ((*(int*) ((char*) resource + 76)) << 7));
	}
	saved = *(unsigned char*) 0x63342c;
	if (*(unsigned char*) 0x633450) {
		p60 = (void**) ((char*) resource + 96);
		p = *p60;
		if (p != (void*) zero) {
			if ((unsigned char) selector == 0) {
				goto tail;
			}
			p = *p60;
			if (p != (void*) zero) {
				dd_ComResult = ((int(__stdcall**)(void*))(*(void***) p))[2](p);
				*p60 = (void*) zero;
			}
		}
		p64 = (void**) ((char*) resource + 100);
		q = *p64;
		if (q != (void*) zero) {
			dd_ComResult = ((int(__stdcall**)(void*))(*(void***) q))[2](q);
			*p64 = (void*) zero;
		}
		if ((unsigned char) selector != 0) {
			p = *(void**) ((char*) resource + 68);
			if (p != (void*) zero) {
				((void(__cdecl*)(void*)) 0x4226bb)(p);
				*(void**) ((char*) resource + 68) = (void*) zero;
			}
		}
		if (*(int*) ((char*) resource + 76) == zero) {
			goto tail;
		}
		if ((unsigned char) *(char*) resource == 42) {
			goto tail;
		}
		res = ((int(__cdecl*)(SCENE_RESOURCE*)) 0x45fa92)(resource);
		if (res == zero) {
			goto tail;
		}
		flags = *(unsigned char*) ((char*) resource + 104);
		mip = (flags & 8) ? 0 : d3_DefaultMipLevels;
		store = (flags & 64) ? 0 : *(int*) &saved;
		*(unsigned char*) 0x63342c = store;
		if (*(unsigned char*) ((char*) resource + 104) & 4) {
			((void(__cdecl*)(int, char*, void**, void**, int, int, int, int)) 0x4365af)(
				res,
				(char*) 0xfe79ec,
				p60,
				p64,
				mip,
				*(int*) ((char*) resource + 120),
				*(int*) ((char*) resource + 120),
				*(unsigned char*) ((char*) resource + 125)
			);
			tmp = *(unsigned char*) 0xfe79e8;
		}
		else {
			((void(__cdecl*)(int, char*, void**, void**, int, int, int, int)) 0x4365af)(
				res,
				(char*) 0xfe79c8,
				p60,
				p64,
				mip,
				*(int*) ((char*) resource + 120),
				*(int*) ((char*) resource + 120),
				*(unsigned char*) ((char*) resource + 125)
			);
			tmp = *(unsigned char*) 0xfe79c0;
		}
		*(unsigned char*) ((char*) resource + 124) = tmp;
		*(unsigned int*) ((char*) resource + 116) =
			*(unsigned int*) ((char*) resource + 120) >> *(unsigned char*) 0x63342c;
		zero = 0;
	}
	else {
		if (*(void**) ((char*) resource + 96) == (void*) zero && *(void**) ((char*) resource + 100) == (void*) zero &&
			*(void**) ((char*) resource + 68) != (void*) zero && *(volatile unsigned char*) &selector == 0) {
			goto tail;
		}
		p = *(void**) ((char*) resource + 96);
		if (p != (void*) zero) {
			dd_ComResult = ((int(__stdcall**)(void*))(*(void***) p))[2](p);
			*(void**) ((char*) resource + 96) = (void*) zero;
		}
		q = *(void**) ((char*) resource + 100);
		if (q != (void*) zero) {
			dd_ComResult = ((int(__stdcall**)(void*))(*(void***) q))[2](q);
			*(void**) ((char*) resource + 100) = (void*) zero;
		}
		if (*(volatile unsigned char*) &selector == 0) {
			p = *(void**) ((char*) resource + 68);
			if (p != (void*) zero) {
				((void(__cdecl*)(void*)) 0x4226bb)(p);
			}
		}
		*(void**) ((char*) resource + 68) = (void*) zero;
		if ((unsigned char) *(char*) resource == 42) {
			((void(__cdecl*)(SCENE_RESOURCE*)) 0x45fe60)(resource);
			goto tail;
		}
		if (*(int*) ((char*) resource + 76) == zero) {
			goto tail;
		}
		((void(__cdecl*)(int, SCENE_RESOURCE*)
		) 0x4604a0)(((int(__cdecl*)(SCENE_RESOURCE*)) 0x45fa92)(resource), resource);
		*(unsigned char*) ((char*) resource + 124) = 8;
	}
tail:
	((void(__cdecl*)(SCENE_RESOURCE*)) 0x460f9c)(resource);
	tmp = *(volatile unsigned char*) &selector;
	*(unsigned char*) 0x63342c = tmp;
	if (*(unsigned char*) ((char*) resource + 112) <= 1) {
		return;
	}
	if (*(unsigned char*) ((char*) resource + 113) != 0) {
		return;
	}
	entry = d3_TextureBank;
	i = 0;
	if ((unsigned int) d3_TextureBankCount > 0) {
		do {
			/**/
			if (*(int*) ((char*) entry + 64) > 0 && *(int*) ((char*) resource + 80) == *(int*) ((char*) entry + 80) &&
				*(unsigned char*) ((char*) entry + 113) > 0) {
				d3_LoadTextureSurface(entry, *(volatile int*) &selector);
			}
			i++;
			entry = (SCENE_RESOURCE*) ((char*) entry + 128);
		} while (i < (unsigned int) d3_TextureBankCount);
	}
}
