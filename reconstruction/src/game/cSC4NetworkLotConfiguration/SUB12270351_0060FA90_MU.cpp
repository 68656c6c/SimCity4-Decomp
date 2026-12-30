#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"
#include <vector>
#include <algorithm>
#include <string.h>
#include <string>
#include "cRZString.h"
struct cGZPersistResourceKey
{
    uint32_t type, group, instance;
    cGZPersistResourceKey() : type(0), group(0), instance(0) {}
};
// cSC4NetworkLotConfiguration (Mac name); TODO(layout): fields named by offset
class C6_0060FA90 {
public:
    virtual void vfn_0x00_0060FA90();
    cGZPersistResourceKey key;   // +0x04
    int f10;
    cRZString name;          // +0x14
    int f28;
    char f2c[4];
    unsigned char f30;
    std::vector<bool> v34;
    std::vector<bool> v48;
    int f5c_0060FA90;
    float f60_0060FA90;
    unsigned char f64_0060FA90, f65_0060FA90;
    int f68_0060FA90;
    C6_0060FA90();
};
#pragma code_seg(".text$0060FA90")
C6_0060FA90::C6_0060FA90() : f10(0), f28(0), f30(4), f5c_0060FA90(0), f60_0060FA90(64.0f), f64_0060FA90(0xf), f65_0060FA90(0), f68_0060FA90(0)
{
    v34.assign(16, false);
    v48.assign(4, false);
    std::fill(f2c, f2c + 4, 0xf);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
