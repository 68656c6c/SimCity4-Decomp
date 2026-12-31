#include <vector>
struct I4F19_004F19E0 { virtual void a0_004F19E0(); virtual void a1_004F19E0(); virtual void Release(); };
struct R4F19_004F19E0 { I4F19_004F19E0 *p; ~R4F19_004F19E0() { if (p) p->Release(); } };
class C4F19E0_004F19E0 {
public:
    virtual ~C4F19E0_004F19E0();
    char unknown_0x04[0x38];
    std::vector<int> v3c; std::vector<int> v48; std::vector<int> v54; std::vector<int> v60; char unknown_0x6c[8];
    R4F19_004F19E0 r74;
    R4F19_004F19E0 r78;
};
#pragma code_seg(".text$004F19E0")
C4F19E0_004F19E0::~C4F19E0_004F19E0()
{
}
#pragma code_seg()
