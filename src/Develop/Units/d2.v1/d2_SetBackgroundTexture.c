/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/Error/error_message.h"
#include <stdio.h>
/* clang-format on */

#ifdef REBREW_GOLD
/* Offset of the texture and the opacity of the window background. */
#define WINDOW_BACKGROUND 0x390
void d3_ReleaseSceneResource(void* resource);
void* d3_CreateSceneResource(const char* name, int flag);
#define RELEASE_TEXTURE d3_ReleaseSceneResource
#define LOAD_TEXTURE d3_CreateSceneResource
#else
#define WINDOW_BACKGROUND 0x3a0
void d3_SafeReleaseSceneResource(void* tex);
void* d3_LoadTextureWithDefaultTint(const char* name, int force_full_resolution);
#define RELEASE_TEXTURE d3_SafeReleaseSceneResource
#define LOAD_TEXTURE d3_LoadTextureWithDefaultTint
#endif

typedef struct WINDOW_BACKGROUND_VIEW {
	char pad0[WINDOW_BACKGROUND];
	void* texture;
	float opacity;
	char pad1[sizeof(d2_Windows[0]) - WINDOW_BACKGROUND - 8];
} WINDOW_BACKGROUND_VIEW;

/* ADDRESS: GOLD 0x004721d0 */
/* ADDRESS: GOLDTL 0x0046e7a0 */
/* ADDRESS: GOLDDETL 0x00461dd0 */
/* ADDRESS: GOLDDE 0x004721e0 */
void d2_SetBackgroundTexture(const char* name, int index)
{
	char message[0x400];
	WINDOW_BACKGROUND_VIEW* window;

	window = &((WINDOW_BACKGROUND_VIEW*) d2_Windows)[index];
	if (window->texture) {
		RELEASE_TEXTURE(window->texture);
		window->texture = 0;
	}
	if (name && *name) {
		window->texture = LOAD_TEXTURE(name, 1);
		if (!window->texture) {
			sprintf(message, "d2_SetBackgroundTexture(): Could not open %s.BMP name");
			ReportMessage(message);
		}
		window->opacity = 0.5f;
	}
}
