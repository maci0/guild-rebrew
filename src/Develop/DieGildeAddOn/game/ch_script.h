#ifndef CH_SCRIPT_H
#define CH_SCRIPT_H

/* Inferred declaration home; signatures follow the native callback providers. */
char* CreateCharacter(char** a, float* b, float* c, float* d);
char* CreateCharacterAtDummy(char** file, char** dummy, char** name);
int KillCharacter(char** a);
int WalkToDummy(char** character, char** dummy);
int WalkToDummyRotate(char** a, char** b);
int WalkToDummyVerified(char** a, char** b, int* c);
int WalkToDummyRotateVerified(char** a, char** b, int* c);
int PlayAnimation(char** a, char** name, int* param);
int PlayCharacterAniSound(char** ch, char** ani, int* kind, unsigned char* level, char** sound);
int PlayCharacterAniScript(char** ch, char** script, int* kind, unsigned char* level, char** func);
int PlayCharacterAniScriptInt(char** ch, char** script, int* kind, unsigned char* level, char** func, int* param);
int GetCharacterHandle(int* a1);
int TakeObject(char** a, char** name, int* param, char** src);
int TakeObjectLeft(char** a, char** name, int* param, char** src);
int TakeObjectScript(char** ch, char** ani, int* kind, char** dummy, unsigned char* level, char** func);
int GiveObject(int* a1, int* a2);
int DropObject(char** a, char** name, int* param, char** name2);
int DropObjectLeft(char** a, char** name, int* param, char** name2);
int SitDown(char** a, char** v);
int SitDownAtOnce(char** a, char** v);
int GetUp(char** a, int* v);
int SetCharacterCamera(char** ch, char** view);
int MoveCharacterCamera(char** character, char** view, int* mode);
int PreloadAnimation(void** a1, int* a2, int* a3, int* a4, int* a5);
int PreloadSitMesh(char** character);
int CharacterIdle(int** charakter_argument);
int StopCharacter(void* a1);
int KillCharacterAnimations(char** a1);
char* DummyBlocked(char** a, int* range);
int CharacterCount(void);
int LookAtCharacter(char** a, char** b);
int LookAtObject(char** a, char** b);
int SetCharacterToDummy(char** a, char** b);
int CharacterSitting(char** object);
int GetCharacterSubObjectHandle(char** a1, int* a2);
int SetCharacterStepSample(char** p);
int SetLowPoly(char** pp, int* on);
int AttachObject(char** a, const char* name, int* v);
int SetCharacterTransperancy(char** a, unsigned char* v);
int CharacterSitsDown(char** object);
int FindInCharacterName(char** a1, int* a2);

void ch_RegisterScriptCommands(void);

#ifndef REBREW_SERVER
void ch_RunAnimationScript(char* task);
#endif

#endif
