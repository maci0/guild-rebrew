typedef struct Device Device;
typedef struct Mesh Mesh;
typedef struct Texture {
    char pad[0x50];
    int handle;
} Texture;
typedef struct Camera {
    char pad0[0x4c];
    float pos[3];
    char pad1[0x134];
    float matrix[16];
} Camera;
typedef struct DeviceVtbl {
    void *pad0[0x94 / 4];
    long (__stdcall *set_transform)(Device *, int, float *);
    void *pad1[(0xc8 - 0x98) / 4];
    long (__stdcall *set_state)(Device *, int, int);
    void *pad2[(0xf4 - 0xcc) / 4];
    long (__stdcall *set_texture)(Device *, int, int);
} DeviceVtbl;
struct Device {
    DeviceVtbl *v;
};
typedef struct MeshVtbl {
    void *pad[3];
    void (__stdcall *draw)(Mesh *, int);
} MeshVtbl;
struct Mesh {
    MeshVtbl *v;
};

typedef struct Occupancy {
    Mesh *a;
    Mesh *b;
    int state;
    char pad0[8];
    unsigned flag;
    char pad1[0x1c];
} Occupancy;
typedef struct Cell {
    char pad0[0x14];
    Occupancy occ[8];
    char pad1[0x3a];
    unsigned char on;
    char pad2[5];
} Cell;
typedef struct Terrain {
    char pad0[0x30];
    Texture *textures[8];
    float pos[3];
    char pad1[0x44];
    Cell cells[8][8];
} Terrain;

#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
float *__stdcall D3DXMatrixTranslationDispatch(float *, float, float, float);
float *__stdcall D3DXMatrixMultiplyDispatch(float *, float *, float *);
void d3_SetRenderMaterialState(unsigned char, unsigned char, int, unsigned char, unsigned char);

/* ADDRESS: GOLDDE 0x00439dc0 */
/* ADDRESS: GOLDTL 0x00441400 */
void d3_RenderFloorTerrain(Terrain *terrain)
{
    float matrix[16];
    Texture *texture;
    unsigned offset;
    Cell *cell;
    int rows;
    int cols;
    Mesh *mesh;

    if (d3_ActiveCamera == 0)
        return;

    D3DXMatrixTranslationDispatch(matrix, terrain->pos[0] - ((Camera *)d3_ActiveCamera)->pos[0],
                         terrain->pos[1] - ((Camera *)d3_ActiveCamera)->pos[1],
                         terrain->pos[2] - ((Camera *)d3_ActiveCamera)->pos[2]);
    D3DXMatrixMultiplyDispatch(matrix, matrix, ((Camera *)d3_ActiveCamera)->matrix);
    ((Device *)d3_Direct3DDevice8)->v->set_transform(((Device *)d3_Direct3DDevice8), 0x100, matrix);
    d3_SetRenderMaterialState(0xff, 0, 0, 0, 0);

    for (offset = 0; offset < 8; ++offset) {
        texture = terrain->textures[offset];
        if (texture != 0) {
            ((Device *)d3_Direct3DDevice8)->v->set_texture(((Device *)d3_Direct3DDevice8), 0, texture->handle);
            for (rows = 0; rows < 8; ++rows) {
                for (cols = 0; cols < 8; ++cols) {
                    cell = &terrain->cells[rows][cols];
                    if (cell->on > 0 &&
                        cell->occ[offset].a != 0) {
                        mesh = cell->occ[offset].a;
                        mesh->v->draw(mesh, 0);
                    }
                }
            }
        }
    }

    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0x1b, 1);
    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0x8d, 1);
    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0x13, 5);

    for (offset = 0; offset < 8; ++offset) {
        texture = terrain->textures[offset];
        if (texture != 0) {
            ((Device *)d3_Direct3DDevice8)->v->set_texture(((Device *)d3_Direct3DDevice8), 0, texture->handle);
            for (rows = 0; rows < 8; ++rows) {
                for (cols = 0; cols < 8; ++cols) {
                    cell = &terrain->cells[rows][cols];
                    if (cell->on > 0 &&
                        cell->occ[offset].b != 0 &&
                        cell->occ[offset].state == 1) {
                        mesh = cell->occ[offset].b;
                        mesh->v->draw(mesh, 0);
                    }
                }
            }
        }
    }

    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0xe, 0);
    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0x14, 2);

    {
        unsigned offset_third;
        Texture *texture_third;
        Mesh *mesh_third;
        int rows_third;
        int cols_third;
        Cell *cell_third;

        for (offset_third = 0; offset_third < 8; ++offset_third) {
            texture_third = terrain->textures[offset_third];
            if (texture_third != 0) {
                ((Device *)d3_Direct3DDevice8)->v->set_texture(((Device *)d3_Direct3DDevice8), 0, texture_third->handle);
                for (rows_third = 0; rows_third < 8; ++rows_third) {
                    for (cols_third = 0; cols_third < 8; ++cols_third) {
                        cell_third = &terrain->cells[rows_third][cols_third];
                        if (cell_third->on > 0 &&
                            cell_third->occ[offset_third].b != 0) {
                            if (cell_third->occ[offset_third].state != 1) {
                                mesh_third = cell_third->occ[offset_third].b;
                                mesh_third->v->draw(mesh_third, 0);
                            }
                            if (cell_third->occ[offset_third].flag > 0) {
                                mesh_third = cell_third->occ[offset_third].b;
                                mesh_third->v->draw(mesh_third, 1);
                            }
                        }
                    }
                }
            }
        }
    }

    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0x1b, 0);
    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0x13, 2);
    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0x14, 1);
    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0x8d, 0);
    ((Device *)d3_Direct3DDevice8)->v->set_state(((Device *)d3_Direct3DDevice8), 0xe, 1);
}
