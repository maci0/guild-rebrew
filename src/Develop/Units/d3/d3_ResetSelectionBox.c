#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"

typedef struct D3_VEC4 {
	float x;
	float y;
	float z;
	float w;
} D3_VEC4;

typedef struct D3_VERTEX80 {
	float x;
	float y;
	float z;
	char pad[0x44];
} D3_VERTEX80;
/* A mesh header is 0x1d0 bytes long; its last word points to the corner list. */
static const int d3_MeshHeaderWords = 116;

int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);

/* Inferred: update character highlight flags inside the active drag rectangle. */
/* ADDRESS: GOLD 0x0052ef10 */
/* ADDRESS: GOLDDE 0x0052eee0 */
void d3_UpdateSelectionBoxHighlights(void)
{
	int screen_x, screen_y, left, top, right, bottom, character_index, vertex_index;
	int flags;
	int inverse_depth;
	char *character, *owner;
	D3_VERTEX80* vertex;
	D3_VEC4 center;
	if (d3_SelectionBoxActive != 0) {
		d3_SelectionBoxEndX =
			((d3_ViewportRect[0] > io_CursorXGold ? d3_ViewportRect[0] : io_CursorXGold) < d3_ViewportRect[2] - 1
				 ? (d3_ViewportRect[0] > io_CursorXGold ? d3_ViewportRect[0] : io_CursorXGold)
				 : d3_ViewportRect[2] - 1);
		d3_SelectionBoxEndY =
			((d3_ViewportRect[1] > io_CursorYGold ? d3_ViewportRect[1] : io_CursorYGold) < d3_ViewportRect[3] - 1
				 ? (d3_ViewportRect[1] > io_CursorYGold ? d3_ViewportRect[1] : io_CursorYGold)
				 : d3_ViewportRect[3] - 1);
		left = (d3_SelectionBoxStartX < d3_SelectionBoxEndX ? d3_SelectionBoxStartX : d3_SelectionBoxEndX);
		top = (d3_SelectionBoxStartY < d3_SelectionBoxEndY ? d3_SelectionBoxStartY : d3_SelectionBoxEndY);
		right = (d3_SelectionBoxStartX > d3_SelectionBoxEndX ? d3_SelectionBoxStartX : d3_SelectionBoxEndX);
		bottom = (d3_SelectionBoxStartY > d3_SelectionBoxEndY ? d3_SelectionBoxStartY : d3_SelectionBoxEndY);
		for (character_index = 0; character_index < 32; character_index++) {
			character = ch_ContextCharacters[character_index];
			if (character == 0 || character[8] == 0) {
				continue;
			}
			flags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, (int) character);
			character[0x188] = 0;
			if ((flags & 0x800) == 0) {
				continue;
			}
			owner = *(char**) (character + 0x184);
			if (owner == 0 || *(int*) (owner + 0x88) != d3_ActiveScene) {
				continue;
			}
			owner = *(char**) (owner + 0x34);
			if (((char**) owner)[d3_MeshHeaderWords - 1] == 0) {
				continue;
			}
			center.x = 0.0f;
			center.y = 0.0f;
			center.z = 0.0f;
			vertex = **(D3_VERTEX80***) (owner + 0x1cc);
			for (vertex_index = 0; vertex_index < 8; vertex_index++) {
				center.x += vertex->x;
				center.y += vertex->y;
				center.z += vertex->z;
				vertex++;
			}
			center.x *= 0.125;
			center.y *= 0.125;
			/* Gold 0x52f081 converts inverse depth to int before projection. */
			inverse_depth = (int) (1.0 / (center.z * 0.125));
			screen_x = (d3_ProjectionDist * inverse_depth * center.x + d3_ViewportCenterX);
			screen_y = (d3_ProjectionScaleY * inverse_depth * center.y + d3_ViewportCenterY);
			if (screen_x >= left && screen_x <= right && screen_y >= top && screen_y <= bottom) {
				character[0x188] = 1;
			}
		}
	}
}

int gm_GetEntityControlMask(int, char*);

/* Inferred: update character highlight flags inside the active drag rectangle. */
/* ADDRESS: GOLD 0x0052f100 */
/* ADDRESS: GOLDDE 0x0052f0d0 */
void d3_UpdateControllableBoxHighlights(void)
{
	int screen_x, screen_y, left, top, right, bottom, character_index, vertex_index;
	int flags;
	int inverse_depth;
	char *character, *owner;
	D3_VERTEX80* vertex;
	D3_VEC4 center;
	if (d3_SelectionBoxActive != 0) {
		d3_SelectionBoxEndX =
			((d3_ViewportRect[0] > io_CursorXGold ? d3_ViewportRect[0] : io_CursorXGold) < d3_ViewportRect[2] - 1
				 ? (d3_ViewportRect[0] > io_CursorXGold ? d3_ViewportRect[0] : io_CursorXGold)
				 : d3_ViewportRect[2] - 1);
		d3_SelectionBoxEndY =
			((d3_ViewportRect[1] > io_CursorYGold ? d3_ViewportRect[1] : io_CursorYGold) < d3_ViewportRect[3] - 1
				 ? (d3_ViewportRect[1] > io_CursorYGold ? d3_ViewportRect[1] : io_CursorYGold)
				 : d3_ViewportRect[3] - 1);
		left = (d3_SelectionBoxStartX < d3_SelectionBoxEndX ? d3_SelectionBoxStartX : d3_SelectionBoxEndX);
		top = (d3_SelectionBoxStartY < d3_SelectionBoxEndY ? d3_SelectionBoxStartY : d3_SelectionBoxEndY);
		right = (d3_SelectionBoxStartX > d3_SelectionBoxEndX ? d3_SelectionBoxStartX : d3_SelectionBoxEndX);
		bottom = (d3_SelectionBoxStartY > d3_SelectionBoxEndY ? d3_SelectionBoxStartY : d3_SelectionBoxEndY);
		for (character_index = 0; character_index < 32; character_index++) {
			character = ch_ContextCharacters[character_index];
			if (character == 0 || character[8] == 0) {
				continue;
			}
			flags = gm_GetEntityControlMask(gm_LocalPlayerSlot, character);
			character[0x188] = 0;
			if ((flags & 0x800) == 0) {
				continue;
			}
			owner = *(char**) (character + 0x184);
			if (owner == 0 || *(int*) (owner + 0x88) != d3_ActiveScene) {
				continue;
			}
			owner = *(char**) (owner + 0x34);
			if (((char**) owner)[d3_MeshHeaderWords - 1] == 0) {
				continue;
			}
			center.x = 0.0f;
			center.y = 0.0f;
			center.z = 0.0f;
			vertex = **(D3_VERTEX80***) (owner + 0x1cc);
			for (vertex_index = 0; vertex_index < 8; vertex_index++) {
				center.x += vertex->x;
				center.y += vertex->y;
				center.z += vertex->z;
				vertex++;
			}
			center.x *= 0.125;
			center.y *= 0.125;
			/* Gold 0x52f26d converts inverse depth to int before projection. */
			inverse_depth = (int) (1.0 / (center.z * 0.125));
			screen_x = (d3_ProjectionDist * inverse_depth * center.x + d3_ViewportCenterX);
			screen_y = (d3_ProjectionScaleY * inverse_depth * center.y + d3_ViewportCenterY);
			if (screen_x >= left && screen_x <= right && screen_y >= top && screen_y <= bottom) {
				character[0x188] = 1;
			}
		}
	}
}

/* Inferred: draw the four edges of the active Gold drag-selection rectangle. */
/* ADDRESS: GOLD 0x0052f2f0 */
/* ADDRESS: GOLDDE 0x0052f2c0 */
void d3_DrawDragSelectionBox(void)
{
	if (d3_SelectionBoxActive) {
		dd_DrawLine(d3_SelectionBoxStartX, d3_SelectionBoxStartY, d3_SelectionBoxEndX, d3_SelectionBoxStartY, -1);
		dd_DrawLine(d3_SelectionBoxEndX, d3_SelectionBoxStartY, d3_SelectionBoxEndX, d3_SelectionBoxEndY + 1, -1);
		dd_DrawLine(d3_SelectionBoxEndX, d3_SelectionBoxEndY, d3_SelectionBoxStartX, d3_SelectionBoxEndY, -1);
		dd_DrawLine(d3_SelectionBoxStartX, d3_SelectionBoxEndY, d3_SelectionBoxStartX, d3_SelectionBoxStartY, -1);
	}
}
