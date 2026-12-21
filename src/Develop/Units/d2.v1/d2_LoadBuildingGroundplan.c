#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
extern char* lpGebaeudePROT;
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
void d2_ReleaseSurface(int);
void d2_LockSurface(int);
void d2_UnlockSurface(int);
int d2_LoadBmp24Surface(char*);
char* d2_LoadGroundplanTexture(char*);
int gm_GetBuildingTypeCategory(int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int d2_CompareRgb(void*, void*);
void d2_ReadSurfacePixel(int, int, int, void*);
#if defined(REBREW_GOLD)
int d2_WriteSurfacePixel(int, int, unsigned char, unsigned char, unsigned char, int);
#endif
int gm_GetWareIconId(void*);
#if defined(REBREW_GOLD)
int d2_CreateElement(short, short, int);
#else
int d2_CreateElement(int, int, int);
#endif
int sprintf(char*, const char*, ...);
char* strrchr(const char*, int);

extern char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern int d2_GroundplanElements[15];
extern char d2_ResourceBaseDir[256];
#if !defined(REBREW_GOLD)
extern char* d2_GroundplanMaskSurface;
extern int tp_d2_GroundplanSurface;
#endif
/* ADDRESS: GOLD 0x005224e0 */
/* ADDRESS: GOLDDE 0x005224a0 */
void d2_LoadBuildingGroundplan(void)
{
#define GROUNDPLAN_VISITED_BUILDING ((int) &d2_VisitedBuilding)
#define GROUNDPLAN_INTERIOR_BUILDING ((int) &d2_InteriorBuilding)
#define GROUNDPLAN_ELEMENT_IDS ((int) d2_GroundplanElements)
#define GROUNDPLAN_RESOURCE_DIR ((int) d2_ResourceBaseDir)
#define GROUNDPLAN_VIEWPORT_WIDTH ((int) &d2_ViewportWidth)
#if defined(REBREW_GOLD)
#define GROUNDPLAN_MARKER_COLORS_BEGIN 0x62379c
#define GROUNDPLAN_MARKER_COLORS_END 0x6237c9
#define GROUNDPLAN_MASK_SURFACE 0x6f22c4
#define GROUNDPLAN_DISPLAY_SURFACE 0x6f22c8
#elif defined(REBREW_GOLDDETL)
#define GROUNDPLAN_MARKER_COLORS_BEGIN 0x64ca24
#define GROUNDPLAN_MARKER_COLORS_END 0x64ca51
#define GROUNDPLAN_MASK_SURFACE ((int) &d2_GroundplanMaskSurface)
#define GROUNDPLAN_DISPLAY_SURFACE ((int) &tp_d2_GroundplanSurface)
#else
#define GROUNDPLAN_MARKER_COLORS_BEGIN 0x6a24ec
#define GROUNDPLAN_MARKER_COLORS_END 0x6a2519
#define GROUNDPLAN_MASK_SURFACE ((int) &d2_GroundplanMaskSurface)
#define GROUNDPLAN_DISPLAY_SURFACE ((int) &tp_d2_GroundplanSurface)
#endif
	char bitmap_path[256];
	char pixel_rgb[3];
	unsigned char white[3] = {0xff, 0xff, 0xff};
	char* resource_root;
	char* category_or_path_or_palette_cursor;
	char* prototype_name;
	char* building_prototype;
	unsigned char* building_record;
	int surface_or_category_or_y;
	int ware_icon_id;
	int pixel_coordinate;
	int prototype_item_index;
	int matching_item_index;
	int groundplan_element_count;
	int mask_surface;
	OBJECT_INSTANCE* ware_instance;
	short* prototype_item_cursor;
	int prototype_item_id;
	int created_element_id;
	int pixel_or_color_index;

	surface_or_category_or_y = 0;

	resource_root = (char*) GROUNDPLAN_RESOURCE_DIR;
	groundplan_element_count = 0;
	matching_item_index = 0;
	ware_icon_id = 0;
	building_record = *(int*) GROUNDPLAN_VISITED_BUILDING ? (unsigned char*) *(int*) GROUNDPLAN_VISITED_BUILDING
														  : (unsigned char*) *(int*) GROUNDPLAN_INTERIOR_BUILDING;
#if defined(REBREW_GOLD)
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
#else
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
	surface_or_category_or_y = *(int*) GROUNDPLAN_DISPLAY_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_DISPLAY_SURFACE = 0;
	}
#endif
	building_prototype = (((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *building_record]));
	category_or_path_or_palette_cursor = building_prototype;
	prototype_name = category_or_path_or_palette_cursor + 1;
	sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
	surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
	*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
	if (surface_or_category_or_y) {
		goto have_surface;
	}
	surface_or_category_or_y = gm_GetBuildingTypeCategory(*building_record);
	if (surface_or_category_or_y == 1) {
		if (*category_or_path_or_palette_cursor == 0x16) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_wirtshaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x0e) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_parfuemerie.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 8) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_tinkturei.bmp", resource_root);
		}
		else {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
			surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
			*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
			if (surface_or_category_or_y) {
				goto have_surface;
			}
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", resource_root);
		}
		goto have_image;
	}
	else if (surface_or_category_or_y == 3) {
		if (*category_or_path_or_palette_cursor == 0x0f) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_rathaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x01) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\Riss_Arbeiterunterkunft.bmp", resource_root);
		}
		goto have_image;
	}
	else if (surface_or_category_or_y == 5) {
		sprintf(bitmap_path, "%sbmp\\groundplans\\riss_zunfthaus.bmp", resource_root);
	}
	else {
		if (*category_or_path_or_palette_cursor == 0x05) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_geldleihe.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x09) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_lagerhaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x07) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_kirche.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x13) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_stadtwache.bmp", resource_root);
		}
		else {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
			surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
			*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
			if (surface_or_category_or_y) {
				goto have_surface;
			}
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", resource_root);
		}
	}
have_image:
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (!surface_or_category_or_y) {
		surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
		*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
		if (!surface_or_category_or_y) {
			return;
		}
	}
have_surface:
#if defined(REBREW_GOLD)
	d2_LockSurface(surface_or_category_or_y);
	d2_LockSurface(*(int*) GROUNDPLAN_DISPLAY_SURFACE);
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	for (pixel_coordinate = 0; pixel_coordinate < *(int*) (surface_or_category_or_y + 8); pixel_coordinate++) {
		for (pixel_or_color_index = 0; pixel_or_color_index < *(int*) (surface_or_category_or_y + 4);
			 pixel_or_color_index++) {
			d2_ReadSurfacePixel(pixel_or_color_index, pixel_coordinate, surface_or_category_or_y, pixel_rgb);
			d2_WriteSurfacePixel(
				pixel_or_color_index,
				pixel_coordinate,
				pixel_rgb[0],
				pixel_rgb[1],
				pixel_rgb[2],
				*(int*) GROUNDPLAN_DISPLAY_SURFACE
			);
			surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
		}
	}
	d2_UnlockSurface(*(int*) GROUNDPLAN_DISPLAY_SURFACE);
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
#else
	d2_LockSurface(surface_or_category_or_y);
	*(int*) GROUNDPLAN_DISPLAY_SURFACE = d2_LoadBmp24Surface(bitmap_path);
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
#endif
	category_or_path_or_palette_cursor = strrchr(bitmap_path, '.');
	*category_or_path_or_palette_cursor = 0;
	strcat(bitmap_path, "_C.bmp");
	*(int*) GROUNDPLAN_MASK_SURFACE = d2_LoadBmp24Surface(bitmap_path);
	groundplan_element_count = 0;
	d2_LockSurface(*(int*) GROUNDPLAN_MASK_SURFACE);
	mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
	surface_or_category_or_y = 0;
#if !defined(REBREW_GOLD)
	if (!mask_surface) {
		return;
	}
#endif
	if (mask_surface) {
		while (1) {
			if (surface_or_category_or_y >= *(int*) (mask_surface + 8)) {
				break;
			}
			for (pixel_coordinate = 0; pixel_coordinate < *(int*) (mask_surface + 4); pixel_coordinate++) {
				d2_ReadSurfacePixel(pixel_coordinate, surface_or_category_or_y, mask_surface, pixel_rgb);
				if (d2_CompareRgb(pixel_rgb, white)) {
					goto next_pixel;
				}
				d2_ReadSurfacePixel(
					pixel_coordinate + 1,
					surface_or_category_or_y,
					*(int*) GROUNDPLAN_MASK_SURFACE,
					pixel_rgb
				);
				pixel_or_color_index = 0;
				category_or_path_or_palette_cursor = (char*) GROUNDPLAN_MARKER_COLORS_BEGIN;
				while ((int) category_or_path_or_palette_cursor < (int) GROUNDPLAN_MARKER_COLORS_END) {
					if (!d2_CompareRgb(pixel_rgb, category_or_path_or_palette_cursor)) {
						if (pixel_or_color_index >= 0xf) {
							goto next_pixel;
						}
						matching_item_index = 0;
						if (*building_prototype == 2) {
							ware_instance = gm_QueryEntities(*(unsigned int*) (building_record + 0x5d), 1, 4, 2);
							while (ware_instance) {
								if (ware_instance->type.s16 != 0xfd) {
									if (matching_item_index == pixel_or_color_index) {
										goto found;
									}
									matching_item_index++;
								}
								ware_instance = gm_NextEntityQueryMatch();
							}
							goto next_pixel;
						}
						prototype_item_index = 0;
						prototype_item_cursor = (short*) (building_prototype + 0x23);
						while (prototype_item_index < 0x40) {
							if (*prototype_item_cursor != -1) {
								resource_root =
									(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*prototype_item_cursor & 0x7fff].kind;
								prototype_item_id = *prototype_item_cursor & 0x7fff;
								if ((*resource_root == 2 || *resource_root == 6) && prototype_item_id != 0xfd) {
									if (matching_item_index == pixel_or_color_index) {
										goto found2;
									}
									matching_item_index++;
								}
							}
							prototype_item_index++;
							prototype_item_cursor++;
						}
						goto next_pixel;
					}
					category_or_path_or_palette_cursor += 3;
					pixel_or_color_index++;
				}
				goto next_pixel;
			found2:
				ware_instance = gm_QueryEntities(*(unsigned int*) (building_record + 0x5d), 1, 0, prototype_item_id);
			found:
				if (ware_instance != 0) {
					ware_icon_id = gm_GetWareIconId(ware_instance);
					if (ware_icon_id != -1) {
#if defined(REBREW_GOLD)
						created_element_id = d2_CreateElement(
							(short) (*(short*) GROUNDPLAN_VIEWPORT_WIDTH + (short) pixel_coordinate - 0x7e),
							(surface_or_category_or_y + 0x4c),
							ware_icon_id
						);
#else
						created_element_id = d2_CreateElement(
							(short) (*(int*) GROUNDPLAN_VIEWPORT_WIDTH + pixel_coordinate - 0x7e),
							(short) (surface_or_category_or_y + 0x4c),
							ware_icon_id
						);
#endif
						*(int*) (groundplan_element_count * 4 + GROUNDPLAN_ELEMENT_IDS) = created_element_id;
						groundplan_element_count++;
					}
				}
			next_pixel:
				mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
			}
			surface_or_category_or_y++;
		}
	}
#if defined(REBREW_GOLD)
	surface_or_category_or_y = *(int*) GROUNDPLAN_DISPLAY_SURFACE;
	if (surface_or_category_or_y) {
		d2_UnlockSurface(surface_or_category_or_y);
		mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
	}
	if (mask_surface) {
		d2_UnlockSurface(mask_surface);
	}
#else
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	d2_UnlockSurface(mask_surface);
#endif
#undef GROUNDPLAN_MARKER_COLORS_BEGIN
#undef GROUNDPLAN_MARKER_COLORS_END
#undef GROUNDPLAN_MASK_SURFACE
#undef GROUNDPLAN_DISPLAY_SURFACE
#undef GROUNDPLAN_VISITED_BUILDING
#undef GROUNDPLAN_INTERIOR_BUILDING
#undef GROUNDPLAN_ELEMENT_IDS
#undef GROUNDPLAN_RESOURCE_DIR
#undef GROUNDPLAN_VIEWPORT_WIDTH
}
#else
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
extern char* lpGebaeudePROT;
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
void d2_ReleaseSurface(int);
void d2_LockSurface(int);
void d2_UnlockSurface(int);
int d2_LoadBmp24Surface(char*);
char* d2_LoadGroundplanTexture(char*);
int gm_GetBuildingTypeCategory(int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int d2_CompareRgb(void*, void*);
void d2_ReadSurfacePixel(int, int, int, void*);
#if defined(REBREW_GOLD)
int d2_WriteSurfacePixel(int, int, unsigned char, unsigned char, unsigned char, int);
#endif
int gm_GetWareIconId(void*);
#if defined(REBREW_GOLD)
int d2_CreateElement(short, short, int);
#else
int d2_CreateElement(int, int, int);
#endif
int sprintf(char*, const char*, ...);
char* strrchr(const char*, int);

extern char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern int d2_GroundplanElements[15];
extern char d2_ResourceBaseDir[256];
#if !defined(REBREW_GOLD)
extern char* d2_GroundplanMaskSurface;
extern int tp_d2_GroundplanSurface;
#endif
/* ADDRESS: GOLDTL 0x00527540 */
/* ADDRESS: GOLDDETL 0x00510750 */
void d2_LoadBuildingGroundplan(void)
{
#define GROUNDPLAN_VISITED_BUILDING ((int) &d2_VisitedBuilding)
#define GROUNDPLAN_INTERIOR_BUILDING ((int) &d2_InteriorBuilding)
#define GROUNDPLAN_ELEMENT_IDS ((int) d2_GroundplanElements)
#define GROUNDPLAN_RESOURCE_DIR ((int) d2_ResourceBaseDir)
#define GROUNDPLAN_VIEWPORT_WIDTH ((int) &d2_ViewportWidth)
#if defined(REBREW_GOLD)
#define GROUNDPLAN_MARKER_COLORS_BEGIN 0x62379c
#define GROUNDPLAN_MARKER_COLORS_END 0x6237c9
#define GROUNDPLAN_MASK_SURFACE 0x6f22c4
#define GROUNDPLAN_DISPLAY_SURFACE 0x6f22c8
#elif defined(REBREW_GOLDDETL)
#define GROUNDPLAN_MARKER_COLORS_BEGIN 0x64ca24
#define GROUNDPLAN_MARKER_COLORS_END 0x64ca51
#define GROUNDPLAN_MASK_SURFACE ((int) &d2_GroundplanMaskSurface)
#define GROUNDPLAN_DISPLAY_SURFACE ((int) &tp_d2_GroundplanSurface)
#else
#define GROUNDPLAN_MARKER_COLORS_BEGIN 0x6a24ec
#define GROUNDPLAN_MARKER_COLORS_END 0x6a2519
#define GROUNDPLAN_MASK_SURFACE ((int) &d2_GroundplanMaskSurface)
#define GROUNDPLAN_DISPLAY_SURFACE ((int) &tp_d2_GroundplanSurface)
#endif
	char bitmap_path[256];
	char pixel_rgb[3];
	unsigned char white[3] = {0xff, 0xff, 0xff};
	char* resource_root;
	char* category_or_path_or_palette_cursor;
	char* prototype_name;
	char* building_prototype;
	unsigned char* building_record;
	int surface_or_category_or_y;
	int ware_icon_id;
	int pixel_coordinate;
	int prototype_item_index;
	int matching_item_index;
	int groundplan_element_count;
	int mask_surface;
	OBJECT_INSTANCE* ware_instance;
	short* prototype_item_cursor;
	int prototype_item_id;
	int created_element_id;
	int pixel_or_color_index;

	resource_root = (char*) GROUNDPLAN_RESOURCE_DIR;
	surface_or_category_or_y = 0;

	groundplan_element_count = 0;
	matching_item_index = 0;
	ware_icon_id = 0;
	building_record = *(int*) GROUNDPLAN_VISITED_BUILDING ? (unsigned char*) *(int*) GROUNDPLAN_VISITED_BUILDING
														  : (unsigned char*) *(int*) GROUNDPLAN_INTERIOR_BUILDING;
#if defined(REBREW_GOLD)
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
#else
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
	surface_or_category_or_y = *(int*) GROUNDPLAN_DISPLAY_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_DISPLAY_SURFACE = 0;
	}
#endif
	building_prototype = (((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *building_record]));
	category_or_path_or_palette_cursor = building_prototype;
	prototype_name = category_or_path_or_palette_cursor + 1;
	sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
	surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
	*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
	if (surface_or_category_or_y) {
		goto have_surface;
	}
	surface_or_category_or_y = gm_GetBuildingTypeCategory(*building_record);
	if (surface_or_category_or_y == 1) {
		if (*category_or_path_or_palette_cursor == 0x16) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_wirtshaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x0e) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_parfuemerie.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 8) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_tinkturei.bmp", resource_root);
		}
		else {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
			surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
			*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
			if (surface_or_category_or_y) {
				goto have_surface;
			}
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", resource_root);
		}
		goto have_image;
	}
	else if (surface_or_category_or_y == 3) {
		if (*category_or_path_or_palette_cursor == 0x0f) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_rathaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x01) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\Riss_Arbeiterunterkunft.bmp", resource_root);
		}
		goto have_image;
	}
	else if (surface_or_category_or_y == 5) {
		sprintf(bitmap_path, "%sbmp\\groundplans\\riss_zunfthaus.bmp", resource_root);
	}
	else {
		if (*category_or_path_or_palette_cursor == 0x05) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_geldleihe.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x09) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_lagerhaus.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x07) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_kirche.bmp", resource_root);
		}
		else if (*category_or_path_or_palette_cursor == 0x13) {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_stadtwache.bmp", resource_root);
		}
		else {
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_%s.bmp", resource_root, prototype_name);
			surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
			*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
			if (surface_or_category_or_y) {
				goto have_surface;
			}
			sprintf(bitmap_path, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", resource_root);
		}
	}
have_image:
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (!surface_or_category_or_y) {
		surface_or_category_or_y = d2_LoadBmp24Surface(bitmap_path);
		*(int*) GROUNDPLAN_MASK_SURFACE = surface_or_category_or_y;
		if (!surface_or_category_or_y) {
			return;
		}
	}
have_surface:
#if defined(REBREW_GOLD)
	d2_LockSurface(surface_or_category_or_y);
	d2_LockSurface(*(int*) GROUNDPLAN_DISPLAY_SURFACE);
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	for (pixel_coordinate = 0; pixel_coordinate < *(int*) (surface_or_category_or_y + 8); pixel_coordinate++) {
		for (pixel_or_color_index = 0; pixel_or_color_index < *(int*) (surface_or_category_or_y + 4);
			 pixel_or_color_index++) {
			d2_ReadSurfacePixel(pixel_or_color_index, pixel_coordinate, surface_or_category_or_y, pixel_rgb);
			d2_WriteSurfacePixel(
				pixel_or_color_index,
				pixel_coordinate,
				pixel_rgb[0],
				pixel_rgb[1],
				pixel_rgb[2],
				*(int*) GROUNDPLAN_DISPLAY_SURFACE
			);
			surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
		}
	}
	d2_UnlockSurface(*(int*) GROUNDPLAN_DISPLAY_SURFACE);
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
#else
	d2_LockSurface(surface_or_category_or_y);
	*(int*) GROUNDPLAN_DISPLAY_SURFACE = d2_LoadBmp24Surface(bitmap_path);
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_ReleaseSurface(surface_or_category_or_y);
		*(int*) GROUNDPLAN_MASK_SURFACE = 0;
	}
#endif
	category_or_path_or_palette_cursor = strrchr(bitmap_path, '.');
	*category_or_path_or_palette_cursor = 0;
	strcat(bitmap_path, "_C.bmp");
	*(int*) GROUNDPLAN_MASK_SURFACE = d2_LoadBmp24Surface(bitmap_path);
	groundplan_element_count = 0;
	d2_LockSurface(*(int*) GROUNDPLAN_MASK_SURFACE);
	mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
	surface_or_category_or_y = 0;
#if !defined(REBREW_GOLD)
	if (!mask_surface) {
		return;
	}
#endif
	if (mask_surface) {
		while (1) {
			if (surface_or_category_or_y >= *(int*) (mask_surface + 8)) {
				break;
			}
			for (pixel_coordinate = 0; pixel_coordinate < *(int*) (mask_surface + 4); pixel_coordinate++) {
				d2_ReadSurfacePixel(pixel_coordinate, surface_or_category_or_y, mask_surface, pixel_rgb);
				if (d2_CompareRgb(pixel_rgb, white)) {
					goto next_pixel;
				}
				d2_ReadSurfacePixel(
					pixel_coordinate + 1,
					surface_or_category_or_y,
					*(int*) GROUNDPLAN_MASK_SURFACE,
					pixel_rgb
				);
				pixel_or_color_index = 0;
				category_or_path_or_palette_cursor = (char*) GROUNDPLAN_MARKER_COLORS_BEGIN;
				while ((int) category_or_path_or_palette_cursor < (int) GROUNDPLAN_MARKER_COLORS_END) {
					if (!d2_CompareRgb(pixel_rgb, category_or_path_or_palette_cursor)) {
						if (pixel_or_color_index >= 0xf) {
							goto next_pixel;
						}
						matching_item_index = 0;
						if (*building_prototype == 2) {
							ware_instance = gm_QueryEntities(*(unsigned int*) (building_record + 0x5d), 1, 4, 2);
							while (ware_instance) {
								if (ware_instance->type.s16 != 0xfd) {
									if (matching_item_index == pixel_or_color_index) {
										goto found;
									}
									matching_item_index++;
								}
								ware_instance = gm_NextEntityQueryMatch();
							}
							goto next_pixel;
						}
						prototype_item_index = 0;
						prototype_item_cursor = (short*) (building_prototype + 0x23);
						while (prototype_item_index < 0x40) {
							if (*prototype_item_cursor != -1) {
								resource_root =
									(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*prototype_item_cursor & 0x7fff].kind;
								prototype_item_id = *prototype_item_cursor & 0x7fff;
								if ((*resource_root == 2 || *resource_root == 6) && prototype_item_id != 0xfd) {
									if (matching_item_index == pixel_or_color_index) {
										goto found2;
									}
									matching_item_index++;
								}
							}
							prototype_item_index++;
							prototype_item_cursor++;
						}
						goto next_pixel;
					}
					category_or_path_or_palette_cursor += 3;
					pixel_or_color_index++;
				}
				goto next_pixel;
			found2:
				ware_instance = gm_QueryEntities(*(unsigned int*) (building_record + 0x5d), 1, 0, prototype_item_id);
			found:
				if (ware_instance != 0) {
					ware_icon_id = gm_GetWareIconId(ware_instance);
					if (ware_icon_id != -1) {
#if defined(REBREW_GOLD)
						created_element_id = d2_CreateElement(
							(*(short*) GROUNDPLAN_VIEWPORT_WIDTH + pixel_coordinate - 0x7e),
							(surface_or_category_or_y + 0x4c),
							ware_icon_id
						);
#else
						created_element_id = d2_CreateElement(
							(short) (*(int*) GROUNDPLAN_VIEWPORT_WIDTH + pixel_coordinate - 0x7e),
							(short) (surface_or_category_or_y + 0x4c),
							ware_icon_id
						);
#endif
						*(int*) (groundplan_element_count * 4 + GROUNDPLAN_ELEMENT_IDS) = created_element_id;
						groundplan_element_count++;
					}
				}
			next_pixel:
				mask_surface = *(int*) GROUNDPLAN_MASK_SURFACE;
			}
			surface_or_category_or_y++;
		}
	}
#if defined(REBREW_GOLD)
	if (*(int*) GROUNDPLAN_DISPLAY_SURFACE) {
		d2_UnlockSurface(*(int*) GROUNDPLAN_DISPLAY_SURFACE);
	}
	surface_or_category_or_y = *(int*) GROUNDPLAN_MASK_SURFACE;
	if (surface_or_category_or_y) {
		d2_UnlockSurface(surface_or_category_or_y);
	}
#else
	d2_UnlockSurface(mask_surface);
#endif
#undef GROUNDPLAN_MARKER_COLORS_BEGIN
#undef GROUNDPLAN_MARKER_COLORS_END
#undef GROUNDPLAN_MASK_SURFACE
#undef GROUNDPLAN_DISPLAY_SURFACE
#undef GROUNDPLAN_VISITED_BUILDING
#undef GROUNDPLAN_INTERIOR_BUILDING
#undef GROUNDPLAN_ELEMENT_IDS
#undef GROUNDPLAN_RESOURCE_DIR
#undef GROUNDPLAN_VIEWPORT_WIDTH
}
#endif
