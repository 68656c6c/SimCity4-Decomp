#include <vector>
struct G994_OS_005DAC40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void WriteBool(bool); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void WriteU32(int); };
#pragma code_seg(".text$005DAC40")
G994_OS_005DAC40* __cdecl G994_WriteBVV_005DAC40(G994_OS_005DAC40* s, const std::vector< std::vector<bool> >& v)
{
    s->WriteU32(v.size());
    s->WriteU32(v.size() ? v[0].size() : 0);
    int n = v.size();
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            s->WriteBool(v[i][j]);
    return s;
}
#pragma code_seg()
