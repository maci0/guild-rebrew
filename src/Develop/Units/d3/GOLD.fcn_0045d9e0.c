#include "client_scene_resources.h"

/* ADDRESS: GOLD 0x0045d9e0 */
void __cdecl d3_ReplaceOwnerTexture(char* owner, const char* name)
{
    SCENE_RESOURCE* resource;
    d3_ReleaseSceneResourceRef(*(SCENE_RESOURCE**) (owner + 0x1c));
    resource = d3_LoadTexture(name, *(unsigned int*) (owner + 0x20), 0, 0);
    *(SCENE_RESOURCE**) (owner + 0x1c) = resource;
    if (resource != 0)
        d3_LoadTextureSurface(resource, 0);
}
