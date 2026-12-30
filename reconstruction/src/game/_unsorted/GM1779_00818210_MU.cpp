#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

#include <new>
void* FUN_0090cf54_00818210(unsigned n);
extern const char* DAT_00b0ee4c_00818210;
extern char PTR_FUN_00abfca8_00818210;
struct VB818_00818210 { void* vt; VB818_00818210() { vt = &PTR_FUN_00abfca8_00818210; } };
struct Thr818_00818210 { int a, b; Thr818_00818210(); };
struct CS818_00818210 { int a, b; CS818_00818210(); };
struct Addr818_00818210 { int a[4]; Addr818_00818210(int, int); };
struct LN818_00818210 { LN818_00818210* next; LN818_00818210* prev; char v[0x20]; };
struct L818_00818210 { LN818_00818210* h; L818_00818210() { h = 0; LN818_00818210* n = (LN818_00818210*)FUN_0090cf54_00818210(sizeof(LN818_00818210)); n->next = n; n->prev = n; h = n; } };
struct X818_00818210 { char pad_u1[0x24]; X818_00818210(); };
struct T818_00818210 : VB818_00818210 {
    unsigned char f4_00818210; int f8_00818210, fc_00818210, f10;
    cRZString s14; cRZString s28; int f3c_00818210; cRZString s40;
    cRZString str54_00818210; unsigned char f68_00818210;
    cRZString s6c; cRZString s80; int f94_00818210, f98_00818210;
    Thr818_00818210 thr9c; CS818_00818210 csa4; int fac_00818210; L818_00818210 lst; X818_00818210* fb4_00818210; Addr818_00818210 addrb8_00818210;
    cRZString sc8; unsigned short fdc_00818210; int fe0_00818210, fe4_00818210, fe8_00818210;
    T818_00818210();
};
#pragma code_seg(".text$00818210")
T818_00818210::T818_00818210()
    : f4_00818210(0), f8_00818210(0), fc_00818210(0), f10(0), f3c_00818210(0), str54_00818210(DAT_00b0ee4c_00818210), f68_00818210(0), f94_00818210(0), f98_00818210(0), fac_00818210(0), fb4_00818210(0),
      addrb8_00818210(0, 0), fdc_00818210(0), fe0_00818210(0xf), fe4_00818210(0), fe8_00818210(0)
{
    fb4_00818210 = new X818_00818210;
}
#pragma code_seg()
