//@@block 0050C330
#include <vector>
struct G149Holder_0050C330_0050C330;
struct G149Sec_0050C330_0050C330 {
    virtual void v0_0050C330(); virtual void v1_0050C330(); virtual void v2_0050C330(); virtual void v3(); virtual void v4(); virtual void v5_0050C330();
    virtual G149Holder_0050C330_0050C330* GetHolder();
};
typedef std::vector<unsigned long> G149Vec_0050C330_0050C330;
bool __cdecl G149Get_005ff510_0050C330(G149Holder_0050C330_0050C330* h, unsigned id, G149Vec_0050C330_0050C330* v);
struct G149Auto_0050C330_0050C330 {
    char pad_0xad0[4];
    G149Sec_0050C330_0050C330 sec;
    char pad_0x8[0x1c8 - 8];
    G149Vec_0050C330_0050C330 vec;
    char pad_0xad2[0x1dc - 0x1c8 - 12];
    unsigned char active;
    void EnableActiveSound(bool on);
};
#pragma code_seg(".text$0050C330")
void G149Auto_0050C330_0050C330::EnableActiveSound(bool on)
{
    if (!active && on)
    {
        vec.clear();
        G149Get_005ff510_0050C330(sec.GetHolder(), 0x6c044bb5, &vec);
    }
    active = on;
}
#pragma code_seg()



