#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cIGZString.h"
#include <vector>
#include "cRZString.h"
extern char G310_a8ceb8_004797A0[];
struct G310_R_004797A0 {
    void *vt_004797A0; int f4_004797A0, f8_004797A0; cRZString s;
    char b20_004797A0, b21_004797A0; int f24, f28, f2c_004797A0; float f30; int f34; float f38;
    char b3c_004797A0; short s3e_004797A0; short s40_004797A0; char b42_004797A0;
    std::vector<bool> q0, q1, q2;
    std::vector<int> v80; char b8c_004797A0, b8d_004797A0, b8e_004797A0; std::vector<int> v90, v9c, va8, vb4;
    G310_R_004797A0();
};
#pragma code_seg(".text$004797A0")
G310_R_004797A0::G310_R_004797A0()
    : vt_004797A0(G310_a8ceb8_004797A0), f4_004797A0(0), f8_004797A0(0), b20_004797A0(0), b21_004797A0(0), f24(0), f28(0), f2c_004797A0(0), f30(90.0f), f34(0), f38(90.0f),
      b3c_004797A0(1), s3e_004797A0(-1), s40_004797A0(0), b42_004797A0(0), b8c_004797A0(0), b8d_004797A0(0), b8e_004797A0(8)
{
    q0.resize(0x10, false);
    q1.resize(4, false);
    q2.resize(9, false);
}
#pragma code_seg()
