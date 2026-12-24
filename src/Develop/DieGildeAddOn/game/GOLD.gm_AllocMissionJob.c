typedef struct {
	int f0;
	int f4;
	int f8;
	char pad[0x14];
	char f20;
	char pad2[3];
} rec24;
/* SIZE 0x24 */

extern signed char gm_SelectedMissionIndex;
extern char gm_MissionJobs[];

void sim_SetSyncParams(int*, int, int, int);

/* ADDRESS: GOLD 0x004b3ca0 */
/* ADDRESS: GOLDDE 0x004b3ca0 */
void* gm_AllocMissionJob(int entityId, int missionId)
{
	int i;

	if ((*(char*) &gm_SelectedMissionIndex) == 5) {
		((rec24*) gm_MissionJobs)[0].f0 = missionId;
		((rec24*) gm_MissionJobs)[0].f4 = entityId;
		((rec24*) gm_MissionJobs)[0].f8 = 0;
		sim_SetSyncParams(&((rec24*) gm_MissionJobs)[0].f8, 0, 0, 0);
		((rec24*) gm_MissionJobs)[0].f20 = 0;
		return &((rec24*) gm_MissionJobs)[0];
	}
	for (i = 0; i < 128; i++) {
		if (((rec24*) gm_MissionJobs)[i].f0 == 0) {
			((rec24*) gm_MissionJobs)[i].f0 = missionId;
			((rec24*) gm_MissionJobs)[i].f4 = entityId;
			((rec24*) gm_MissionJobs)[i].f8 = 0;
			sim_SetSyncParams(&((rec24*) gm_MissionJobs)[i].f8, 0, 0, 0);
			((rec24*) gm_MissionJobs)[i].f20 = 0;
			return &((rec24*) gm_MissionJobs)[i];
		}
	}
	return 0;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
#endif
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
#endif
