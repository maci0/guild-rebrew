#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_object.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_wb[3];
extern char* d3_MegaCamera;
extern int g_fc52f0;
#include "Develop/client_types.h"
extern VECTOR3 d3_SceneAmbientColor;
extern void* vfs_RootDir;
int vfs_Tfopen(char*, const char*, int);
void vfs_WriteDword(int, unsigned int);
void vfs_WriteCString(int, char*);
void vfs_WriteVec3(int, int*);
void vfs_WriteByte(int, unsigned char);
int d3_GetNextSceneNode(int);
void wr_object(int, int);
void d3_SaveFloor(int, char*);
struct Event;
void d3_WriteEventTable(int, struct Event*);
void CloseVfsStream(int);

/* ADDRESS: GOLD 0x0044aa10 */
void d3_WriteSceneFile(char* path, int supplied)
{
    int stream;
    int node;
    int count;
    int i;
    int k;
    unsigned int* p;

    stream = supplied;
    if (!stream && !(stream = vfs_Tfopen(path, str_wb, *(int*) &vfs_RootDir)))
        return;
    vfs_WriteDword(stream, 0x3a6c00bb);
    vfs_WriteCString(stream, d3_MegaCamera);
    vfs_WriteDword(stream, *(unsigned int*) 0x5fcc74);
    vfs_WriteVec3(stream, (int*) &d3_SceneAmbientColor);
    vfs_WriteVec3(stream, (int*) 0x633b1c);
    vfs_WriteDword(stream, *(unsigned int*) (d3_ActiveScene + 0xb4));
    vfs_WriteDword(stream, *(unsigned int*) 0x6334a0);
    vfs_WriteDword(stream, *(unsigned int*) 0xfc29bc);
    vfs_WriteDword(stream, *(unsigned int*) 0xfc5340);
    for (k = 0; k < 7; k++) {
        vfs_WriteVec3(stream, (int*) &((D3_SCENE_SLOT*) 0xfba9c0)[k].a);
        vfs_WriteVec3(stream, (int*) &((D3_SCENE_SLOT*) 0xfba9c0)[k].b);
        p = (unsigned int*) &((D3_SCENE_SLOT*) 0xfba9c0)[k].pal[0].f4;
        for (i = 0; i < 6; i++) {
            vfs_WriteDword(stream, p[-1]);
            vfs_WriteDword(stream, p[0]);
            vfs_WriteDword(stream, p[1]);
            p += 3;
        }
    }
    count = 0;
    for (node = g_fc52f0; node != (int) d3_SceneRootSentinel; node = d3_GetNextSceneNode(node))
        count++;
    vfs_WriteDword(stream, count);
    node = g_fc52f0;
    while (node != (int) d3_SceneRootSentinel) {
        wr_object(stream, node);
        node = d3_GetNextSceneNode(node);
    }
    vfs_WriteByte(stream, d3_CurrentFloor != 0);
    if (d3_CurrentFloor)
        d3_SaveFloor(stream, (char*) d3_CurrentFloor);
    d3_WriteEventTable(stream, *(struct Event**) (d3_ActiveScene + 0x3c8));
    if (!supplied)
        CloseVfsStream(stream);
}
