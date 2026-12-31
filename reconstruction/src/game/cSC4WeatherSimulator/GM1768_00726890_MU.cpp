#include <vector>
struct G68b_Map_00726890 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual float F38(int, int); };
int FUN_007259b0_00726890(float);
struct G68b_Sim_00726890 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual float F5c_00726890(int, int, int);
    char pad_0x4[0x28 - 4]; G68b_Map_00726890* m28; char pad_0x2c[0x64 - 0x2c]; float m64; char pad_0x68[0x70 - 0x68]; float m70;
    char pad_0x74[0x80 - 0x74]; std::vector<std::vector<bool> > m80; char pad_0x8c[0xd0 - 0x8c]; float md0, md4, md8;
    unsigned Write(int, int, int);
    void Simulate(int x, int y);
};
#pragma code_seg(".text$00726890")
void G68b_Sim_00726890::Simulate(int x, int y)
{
    bool bit = m80[x][y];
    float a = m28->F38(x, y);
    float b = m64 - m70;
    float c = F5c_00726890(x, y, 0);
    float t = m70 + 273.0f;
    if (bit)
        t += b * md0;
    Write(x, y, FUN_007259b0_00726890(t - a * md4 - c * md8 - 273.0f));
}
#pragma code_seg()
