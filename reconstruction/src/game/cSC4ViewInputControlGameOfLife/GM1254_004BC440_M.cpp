#include <string>
#include <vector>
struct gm1254_B4BC { char unknown_0x00[0x50]; ~gm1254_B4BC(); };
struct gm1254_Str4BC { virtual void i0(); std::string s; ~gm1254_Str4BC() {} };
struct gm1254_M4BC { void *p50; void *p54; ~gm1254_M4BC() { operator delete(p50); p50 = 0; operator delete(p54); p54 = 0; } };
struct gm1254_D4BC : gm1254_B4BC {
    gm1254_M4BC m50;
    char unknown_0x58[0x10];
    std::vector<char> v68;
    gm1254_Str4BC s74;
    ~gm1254_D4BC();
};
#pragma code_seg(".text$004BC440")
gm1254_D4BC::~gm1254_D4BC()
{
}
#pragma code_seg()
