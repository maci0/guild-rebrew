#ifndef CH_MOTION_H
#define CH_MOTION_H

/* Inferred names; declarations describe accessed fields, not storage owners. */
extern int ch_MorphFrameValue;
void ch_PreloadModelMotions(char* model, int n, ...);
void ch_FinishAni(char* obj);

/* Provisional game views; extern declarations allocate no storage. */
extern const float d3_ZeroVec4[4];
extern unsigned char ch_DefaultMirrorFlag;
extern int d3_ActiveScene;
extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;
extern int evt_ActiveContextId;

void ch_SetPosition(char* obj, float* position, int flag);
void ch_UpdatePendingPositions(void);
void ch_UpdateAttachedModelPosition(char* obj, unsigned char force);
void ch_Updatelowpoly(char* obj);

int ch_MoveCharacter2Universe(char* obj, void* universe);


/* Reconstructed model byte view and floating-point position contracts. */
int ch_CreateMesh(char* model, char* resource, float* position);
char* ch_CreateAtPosition(char* resource, float* position);
char* cut_CreateCharacterAtPosition(char* resource, float* position);

/* Character camera adapters use a game-object byte view and float vectors. */
void ch_GetCameraView(char* object, int view, float* position, float* rotation);
void ch_SetCameraView(char* object, int view);
void ch_AnimateCameraView(char* object, int view, int mode);
#ifndef REBREW_SERVER
void ch_WalkOnPath58(char* obj);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
void ch_DequeueIfIdle(char* a);
void ch_HideAttachedCharacter(char* entity);
#endif

#endif
