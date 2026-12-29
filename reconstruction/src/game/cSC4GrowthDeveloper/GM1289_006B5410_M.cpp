//@@block 006B5410
#include <vector>
struct cSC4GrowthDeveloper_gm1289 {
    char pad_0xad0[0x124];
    std::vector<int> v124;
    std::vector<int> v130;
    void GetSubjectiveThresholds(int i, int *lo, int *hi);
};
#pragma code_seg(".text$006B5410")
void cSC4GrowthDeveloper_gm1289::GetSubjectiveThresholds(int i, int *lo, int *hi)
{
    if (i >= 0 && (unsigned)i < v124.size())
        *lo = v124[i];
    else
        *lo = -4;
    if (i >= 0 && (unsigned)i < v130.size())
        *hi = v130[i];
    else
        *hi = 20;
}
#pragma code_seg()











