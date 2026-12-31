#include <string>
#include "cRZVariant.h"
struct __declspec(novtable) cIGZString_G { virtual void s0() = 0; };
struct cRZString_G : cIGZString_G, std::string {
    int refCount;
    cRZString_G() : refCount(0) {}
    virtual ~cRZString_G();
    virtual void s0();
};
struct tPropertyInfo {
    char unknown_0x00[0x10]; cRZString_G s1; cRZString_G s2; char unknown_0x38[8]; cRZString_G s3; char unknown_0x54[8]; cRZVariant v;
    tPropertyInfo();
};
#pragma code_seg(".text$0066E900")
tPropertyInfo::tPropertyInfo()
{
}
#pragma code_seg()






