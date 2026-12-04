extern unsigned char gm_CitySkillAverages[16];
extern unsigned char g_slot_table[];
void __cdecl gm_PostPeriodicCityReport(void);
extern float gm_CityPopulation, gm_TargetCityPopulation;
extern char gm_CityStatsBuffer[];
extern float gm_LastCityPopTime[1];
/* ADDRESS: GOLD 0x004f9020 */
int __cdecl gm_UnpackEconomyStats(char* src)
{
    int totals[5] = {0};
    int count;
    int sum = 0;
    int i;
    float a;
    float b;
    unsigned char* e;
    count = 0;
    *(int*) gm_CityStatsBuffer = *(int*) src;
    src += 0x2c;
    *(int*) 0x91b4c4 = *(int*) (src - 0x28);
    *(int*) 0x91b4c8 = *(int*) (src - 0x24);
    *(int*) 0x91b4cc = *(int*) (src - 0x20);
    *(int*) 0x91b4d0 = *(int*) (src - 0x1c);
    a = *(float*) (src - 0x18);
    *(float*) 0x91b4d4 = a;
    b = *(float*) (src - 0x14);
    *(float*) 0x91b4d8 = b;
    *(int*) 0x91b4dc = *(int*) (src - 0x10);
    *(int*) 0x91b4e0 = *(int*) (src - 0xc);
    *(int*) 0x91b4e4 = *(int*) (src - 0x8);
    *(int*) 0x91aaf4 = *(int*) (src - 0x4);
    *(int*) gm_LastCityPopTime = *(int*) src;
    *(int*) ((char*) gm_LastCityPopTime + 0x4) = *(int*) (src + 0x4);
    *(int*) ((char*) gm_LastCityPopTime + 0x8) = *(int*) (src + 0x8);
    *(unsigned short*) ((char*) gm_LastCityPopTime + 0xc) = *(unsigned short*) (src + 0xc);
    gm_CityPopulation = b;
    gm_TargetCityPopulation = a;
    for (e = g_slot_table + 2;
         (int) e < (int) g_slot_table + 0x65402; e += 0x21c) {
        if (*(unsigned short*) (e - 2) != 0xffff && e[0] < 10 && e[6] > 0) {
            count++;
            sum += e[0xb] * 5;
            for (i = 0; i < 5; i++)
                totals[i] += e[0x7e + i];
        }
    }
    for (i = 0; i < 5; i++)
        gm_CitySkillAverages[i] = (int) ((float) totals[i] / count);
    gm_CitySkillAverages[0x5] = (int) ((float) sum / count);
    gm_PostPeriodicCityReport();
    return 0;
}
