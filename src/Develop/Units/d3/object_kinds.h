#ifndef D3_OBJECT_KIND_H
#define D3_OBJECT_KIND_H

/* Inferred names; evidence: SetObjectVisible saves original kind and assigns 1 when hidden; CreateSceneCameras spawns 3; CreateSceneModelObject spawns 4. Legacy on-disk type values intentionally excluded. */
typedef enum D3_OBJECT_KIND {
    d3_OBJECT_HIDDEN = 0x1,
    d3_OBJECT_CAMERA = 0x3,
    d3_OBJECT_MODEL = 0x4
} D3_OBJECT_KIND;

#endif
