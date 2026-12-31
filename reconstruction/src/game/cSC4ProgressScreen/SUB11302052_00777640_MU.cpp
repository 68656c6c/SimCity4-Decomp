#include <vector>
#include <string>
struct IStr_00777640 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void s22(int, int);
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c();
    virtual ~IStr_00777640(); };
struct RS3_00777640 : IStr_00777640, std::string {
    int rc;
    RS3_00777640(const RS3_00777640&);
    ~RS3_00777640();
    RS3_00777640& operator=(const RS3_00777640& o) { std::string::operator=(o); return *this; }
};
struct O3_00777640 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void s13(int); };
struct Tmr3_00777640 { unsigned GetElapsed(); void SetElapsed(int); };
struct P3_00777640 {
    char pad_u1[0x20];
    std::vector<RS3_00777640> vec;
    O3_00777640 o; char po[0x10];
    RS3_00777640 s[2];
    char pad_0x68[0xa0 - 0x68]; Tmr3_00777640 t;
    void Refresh_00777640();
    void F(int a, int b);
};
#pragma code_seg(".text$00777640")
void P3_00777640::F(int a, int b)
{
    if ((t.GetElapsed() >= 1000.0f || s[0].empty()) && !vec.empty())
    {
        t.SetElapsed(0);
        s[0] = vec.back();
        vec.pop_back();
    }
    if (a == 0)
    {
        o.s13(b);
        for (int i = 0; i < 2; ++i)
            s[i].s22(0, -1);
    }
    Refresh_00777640();
}
#pragma code_seg()
