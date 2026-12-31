#include <vector>
#include <string>
extern char PTR_FUN_00a80810_00419490[];
struct G1313E_419_00419490 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual ~G1313E_419_00419490();
    int x[4];
};
struct G1313S_419_00419490 { void *vt; std::string s; int rc; ~G1313S_419_00419490() { vt = PTR_FUN_00a80810_00419490; } };
struct G1313C_419_00419490 {
    virtual void c0_00419490();
    int f4;
    std::vector<G1313E_419_00419490> v;
    G1313S_419_00419490 s14;
    G1313S_419_00419490 s28;
    ~G1313C_419_00419490();
};
#pragma code_seg(".text$00419490")
G1313C_419_00419490::~G1313C_419_00419490()
{
}
#pragma code_seg()





