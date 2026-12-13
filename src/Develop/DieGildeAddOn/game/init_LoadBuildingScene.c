/* ADDRESS: GOLD 0x0050dc30 */
int init_LoadBuildingScene(void)
{
	typedef int(__cdecl * F0)(void);
	typedef int(__cdecl * F1)(int);
	typedef int(__cdecl * F2)(int, int);
	typedef int(__cdecl * F3)(int, int, int);
	typedef int(__cdecl * F4)(int, int, int, int);
	typedef int(__cdecl * F7)(int, int, int, int, int, int, int);
	extern int d3_CurrentContextIndex;
	extern unsigned char gm_ClientModeFlags;
	extern int gm_AdvanceGameClock;
	extern int g_entity_type_table;
	extern unsigned char d3_BuildingCategorySceneIndices;
	extern unsigned char gm_InWorldHud;
	extern int d2_SceneOverlayModalCount;
	extern int d2_InsideBuildingActive;
	extern short d2_ScreenHeight;
	extern short d2_ViewportWidth;
	extern int main_LoopFlags;
	extern char str_BLACK;
	extern int d2_UpdateProgressOverlay;
	extern int d3_CurrentFloor;
	extern int d3_ActiveScene;
	extern int d3_ResolveSceneObjectProtoId;
	extern int d3_InitBuildingSceneAnimRates;
	extern unsigned char d3_Universes;
	extern int ch_CharacterSlots;
	extern int ch_WalkPathState;
	extern int d3_ZeroVec4;
	extern char str_dummy_TRANSPORTER;
	extern char str_dummy_EINGANG;
	extern char str_dummy_TRANSPORTER_ENTRY;
	char buf[920];
	int node;
	int mode;
	int sel;
	int idx;
	int flag;
	int tmp;
	int ch;
	int scene;
	mode = 0;
	flag = mode;
	tmp = d3_CurrentContextIndex;
	if ((gm_ClientModeFlags & 8) != 0) {
		if (((F1) (unsigned long) 0xfff20e20)((int) &gm_AdvanceGameClock) == 0) {
			((F2) (unsigned long) 0xfff20de0)((int) &gm_AdvanceGameClock, 1);
			flag = 1;
		}
	}
	idx = *(int*) ((int) buf + 924);
	scene = (int) ((unsigned char*) &d3_BuildingCategorySceneIndices +
				   *(unsigned char*) ((int) g_entity_type_table + idx * 589));
	if (*(unsigned char*) scene == 0xff) {
		if (gm_InWorldHud != 0) {
			if (d2_SceneOverlayModalCount <= 0 || d2_InsideBuildingActive != 0) {
				mode = (main_LoopFlags & 0xfffffff7) | 128;
				node =
					((F7) (unsigned long) 0xfff68b90)(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) &str_BLACK, 50, 1);
				while ((*(unsigned char*) node & 4) == 0) {
					((F2) (unsigned long) 0x22da0)(0, mode);
				}
				((F0) (unsigned long) 0xfff60d50)();
				((F1) (unsigned long) 0xfff68c20)(node);
				mode = (int) &d2_UpdateProgressOverlay;
			}
		}
		sel = ((F0) (unsigned long) 0xfff03f80)();
		if (sel == -1) {
			((F1) (unsigned long) 0xfff14680)(0x622f84);
		}
		((F2) (unsigned long) 0xfff39cb0)(sel, 0);
		((F2) (unsigned long) 0xffffff70)(idx, (int) (buf + 440));
		((F3) (unsigned long) 0xd0b72)((int) (buf + 52), 0x622f70, (int) (buf + 440));
		((F1) (unsigned long) 0xdcea6)((int) (buf + 64));
		((F3) (unsigned long) 0xd0b72)((int) (buf + 456), 0x622f54, (int) (buf + 68));
		if ((unsigned char) ((F3) (unsigned long) 0xfff3e230)((int) (buf + 68), 0, mode) == 0) {
			goto cleanup;
		}
		((F2) (unsigned long) 0xfff39cb0)(sel, 0);
		if (d3_CurrentFloor != 0) {
			((F2) (unsigned long) 0x5990)(d3_CurrentFloor, 1);
		}
		((F2) (unsigned long) 0xfff39cb0)(d3_CurrentContextIndex, 0);
		((F4) (unsigned long) 0xfff2b230)(d3_ActiveScene, 0, 352, (int) &d3_ResolveSceneObjectProtoId);
		((F4) (unsigned long) 0xfff2b230)(d3_ActiveScene, 0, 6, (int) &d3_InitBuildingSceneAnimRates);
		*(unsigned char*) (*(int*) (buf + 64)) = (unsigned char) sel;
		((F2) (unsigned long) 0xfff39cb0)(*(int*) (buf + 60), 0);
		goto done;
	}
	sel = *(signed char*) scene;
	if (*(unsigned char*) ((int) &d3_Universes + sel * 992) == 0) {
		goto done;
	}
	if (gm_InWorldHud != 0 && d2_SceneOverlayModalCount <= 0) {
		mode = (main_LoopFlags & 0xfffffff7) | 128;
		node = ((F7) (unsigned long) 0xfff68b90)(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) &str_BLACK, 50, 1);
		while ((*(unsigned char*) node & 4) == 0) {
			((F2) (unsigned long) 0x22da0)(0, mode);
		}
		((F0) (unsigned long) 0xfff60d50)();
		((F1) (unsigned long) 0xfff68c20)(node);
		mode = (int) &d2_UpdateProgressOverlay;
	}
	sel = *(signed char*) scene;
	((F2) (unsigned long) 0xfff39cb0)(sel, 0);
	((F2) (unsigned long) 0xffffff70)(idx, (int) (buf + 312));
	((F3) (unsigned long) 0xd0b72)((int) (buf + 52), 0x622f70, (int) (buf + 312));
	((F1) (unsigned long) 0xdcea6)((int) (buf + 64));
	if ((unsigned char) ((F3) (unsigned long) 0xfff3e230)((int) (buf + 68), 0, mode) != 0) {
		if (d3_CurrentFloor != 0) {
			((F2) (unsigned long) 0x5990)(d3_CurrentFloor, 1);
		}
		((F2) (unsigned long) 0xfff39cb0)(d3_CurrentContextIndex, 0);
		node = *(int*) ((int) d3_ActiveScene + 176);
		((F1) (unsigned long) 0xfff51320)(node);
		*(int*) ((int) d3_ActiveScene + 176) = 0;
		((F1) (unsigned long) 0xffef45f0)(d3_ActiveScene);
		((F2) (unsigned long) 0xfff509e0)(*(int*) ((int) d3_ActiveScene + 176), d3_CurrentFloor);
		((F4) (unsigned long) 0xfff2b230)(d3_ActiveScene, 0, 352, (int) &d3_ResolveSceneObjectProtoId);
		((F4) (unsigned long) 0xfff2b230)(d3_ActiveScene, 0, 6, (int) &d3_InitBuildingSceneAnimRates);
		idx = (int) &ch_CharacterSlots;
		do {
			ch = *(int*) idx;
			if (ch != 0 && *(int*) (ch + 136) == (int) &d3_Universes + sel * 992) {
				if (((F3) (unsigned long) 0xfff46240)(ch + 56, (int) &d3_ZeroVec4, 0x3f000000) != 0) {
					node = *(int*) (ch + 292);
					if (node != 0) {
						node = ((F4) (unsigned long) 0xfff3ba60)(0, 256, 0, (int) &str_dummy_TRANSPORTER);
					}
					if (node == 0) {
						node = ((F0) (unsigned long) 0xffef8b60)();
						if (node == 0) {
							node = ((F4) (unsigned long) 0xfff3ba60)(node, 256, node, (int) &str_dummy_EINGANG);
							if (node == 0) {
								node = ((F4) (unsigned long
								) 0xfff3ba60)(node, 256, node, (int) &str_dummy_TRANSPORTER_ENTRY);
							}
						}
					}
					if (node != 0) {
						((F3) (unsigned long) 0xfff4ade0)(node, node + 76, (int) (buf + 28));
						((F3) (unsigned long) 0xffef4990)(ch, (int) (buf + 36), 1);
					}
				}
				else {
					((F3) (unsigned long) 0xffef4990)(ch, ch + 56, 1);
				}
			}
			idx += 4;
		} while (idx < (int) &ch_WalkPathState);
		*(unsigned char*) ((int) &d3_Universes + *(signed char*) scene * 992) = 0;
	}
cleanup:
	((F2) (unsigned long) 0xfff39cb0)(tmp, 0);
done:
	if ((gm_ClientModeFlags & 8) != 0 && flag != 0) {
		((F2) (unsigned long) 0xfff20de0)((int) &gm_AdvanceGameClock, 0);
	}
	return tmp * 0;
}
