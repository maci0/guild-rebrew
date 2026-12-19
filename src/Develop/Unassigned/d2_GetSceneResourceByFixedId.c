extern int g_62e110;
int __fastcall ctrandisp2(int id, int* out);
int __fastcall d2_GetSceneResourceByFixedId(int id, int unused)
{
	return ctrandisp2(id, &g_62e110);
}
