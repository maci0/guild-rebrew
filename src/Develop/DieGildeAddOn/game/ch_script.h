#ifndef CH_SCRIPT_H
#define CH_SCRIPT_H

/* Inferred declaration home; signatures follow the native callback providers. */
char* CreateCharacter(char** resource, float* x, float* y, float* z);
char* CreateCharacterAtDummy(char** file, char** dummy, char** name);
int KillCharacter(char** character);
int WalkToDummy(char** character, char** dummy);
int WalkToDummyRotate(char** character, char** dummy);
int WalkToDummyVerified(char** character, char** dummy, int* range);
int WalkToDummyRotateVerified(char** character, char** dummy, int* range);
int PlayAnimation(char** character, char** name, int* param);
int PlayCharacterAniSound(char** ch, char** ani, int* kind, unsigned char* level, char** sound);
int PlayCharacterAniScript(char** ch, char** script, int* kind, unsigned char* level, char** func);
int PlayCharacterAniScriptInt(char** ch, char** script, int* kind, unsigned char* level, char** func, int* param);
int GetCharacterHandle(int* character_name);
int TakeObject(char** character, char** name, int* param, char** src);
int TakeObjectLeft(char** character, char** name, int* param, char** src);
int TakeObjectScript(char** ch, char** ani, int* kind, char** dummy, unsigned char* level, char** func);
int GiveObject(int* character, int* model_name);
int DropObject(char** character, char** name, int* param, char** scene_object_name);
int DropObjectLeft(char** character, char** name, int* param, char** scene_object_name);
int SitDown(char** character, char** animation_name);
int SitDownAtOnce(char** character, char** animation_name);
int GetUp(char** character, int* animation_name);
int SetCharacterCamera(char** ch, char** view);
int MoveCharacterCamera(char** character, char** view, int* mode);
int PreloadAnimation(void** objectRef, int* motion_name_1, int* motion_name_2, int* motion_name_3, int* motion_name_4);
int PreloadSitMesh(char** character);
int CharacterIdle(int** charakter_argument);
int StopCharacter(void* actorRef);
int KillCharacterAnimations(char** target);
char* DummyBlocked(char** dummy, int* range);
int CharacterCount(void);
int LookAtCharacter(char** character, char** target_character);
int LookAtObject(char** character, char** target_object);
int SetCharacterToDummy(char** character, char** dummy);
int CharacterSitting(char** object);
int GetCharacterSubObjectHandle(char** character, int* selector);
int SetCharacterStepSample(char** sample_name);
int SetLowPoly(char** target, int* on);
int AttachObject(char** character, const char* name, int* model_name);
int SetCharacterTransperancy(char** character, unsigned char* transparency);
int CharacterSitsDown(char** object);
int FindInCharacterName(char** character, int* needle);

void ch_RegisterScriptCommands(void);

#ifndef REBREW_SERVER
void ch_RunAnimationScript(char* task);
#endif

#endif
