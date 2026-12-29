//@@block 006647F0
#include <map>
struct P0_6647 { virtual void a0(); char pad_0x4[0xd8 - 4]; };
struct Pd8_6647 { virtual void b0(); char pad_0x4[0x28 - 4]; };
struct B6647 : P0_6647, Pd8_6647 { B6647(); };
struct I6647 { virtual void c0(); };
struct T6647 : B6647, I6647 {
    std::map<int, int> m;
    T6647();
    virtual void a0();
    virtual void b0();
    virtual void c0();
};
#pragma code_seg(".text$006647F0")
T6647::T6647()
{
}
#pragma code_seg()







