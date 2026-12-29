//@@block 0060D030
typedef unsigned bool undefined;
int __stdcall GetZoneTypeForNetwork_0060D030(int arg1, int arg2);
extern undefined DAT_00aa76e8;
extern undefined DAT_00aa7858;
extern undefined DAT_00aa7878;
extern undefined DAT_00b43cec;
extern undefined DAT_00b43d14;

struct S60D { virtual int vfn_0x0(); virtual int vfn_0x4(); virtual int vfn_0x8(); virtual int vfn_0xc(); virtual int vfn_0x10(); virtual int vfn_0x14(); virtual int vfn_0x18(); virtual int vfn_0x1c(); virtual int vfn_0x20(); virtual int vfn_0x24(); virtual int vfn_0x28(); virtual int vfn_0x2c(); virtual int vfn_0x30(); virtual int vfn_0x34(); virtual int vfn_0x38(); virtual int vfn_0x3c(); virtual int vfn_0x40(); virtual int vfn_0x44(); virtual int vfn_0x48(); virtual int vfn_0x4c(); virtual int vfn_0x50(); virtual int vfn_0x54(); virtual int vfn_0x58(); virtual int vfn_0x5c(); virtual int vfn_0x60(); virtual int vfn_0x64();
 virtual int vfn_0x68(); virtual int vfn_0x6c(); virtual int vfn_0x70(); virtual int vfn_0x74(); virtual int vfn_0x78(); virtual int vfn_0x7c(); virtual int vfn_0x80(); virtual int vfn_0x84(); virtual int vfn_0x88(); virtual int vfn_0x8c(); virtual int vfn_0x90(); virtual int vfn_0x94(); virtual int vfn_0x98(); virtual int vfn_0x9c(); virtual int vfn_0xa0(); virtual int vfn_0xa4(); virtual int vfn_0xa8(); virtual int vfn_0xac(); virtual int vfn_0xb0(); virtual int vfn_0xb4(); virtual int vfn_0xb8(); virtual int vfn_0xbc(); virtual int vfn_0xc0(); virtual int vfn_0xc4(); virtual int vfn_0xc8();
 virtual int vfn_0xcc(); virtual int vfn_0xd0(); virtual int vfn_0xd4(); virtual int vfn_0xd8(); virtual int vfn_0xdc(); virtual int vfn_0xe0(); virtual int vfn_0xe4(); virtual int vfn_0xe8(); virtual int vfn_0xec(); virtual int vfn_0xf0(); virtual int vfn_0xf4(); virtual int vfn_0xf8(); virtual int vfn_0xfc(); virtual int vfn_0x100(); virtual int vfn_0x104(); virtual int vfn_0x108(); virtual int vfn_0x10c(); virtual int vfn_0x110(); virtual int vfn_0x114(); virtual int vfn_0x118(); virtual int vfn_0x11c(); virtual int vfn_0x120(); virtual int vfn_0x124(); virtual int vfn_0x128(); virtual int vfn_0x12c();
 virtual int vfn_0x130(); virtual int vfn_0x134(); virtual int vfn_0x138(); virtual int vfn_0x13c(); virtual int vfn_0x140(); virtual int vfn_0x144(); virtual int vfn_0x148(); virtual int vfn_0x14c(); virtual int vfn_0x150(); virtual int vfn_0x154(); virtual int vfn_0x158(); virtual int vfn_0x15c(); virtual int vfn_0x160(); virtual int vfn_0x164(); virtual int vfn_0x168(); virtual int vfn_0x16c(); virtual int vfn_0x170(); virtual int vfn_0x174(); virtual int vfn_0x178(); };
#pragma code_seg(".text$0060D030")
int __stdcall GetZoneTypeForNetwork_0060D030(int arg1, int arg2)
{
    char c1;
    bool b2;
    int *pi3;
    int i4;
    int i5;
    int i6;
    int i7;
    int i8;
    int i9;
    pi3 = (int *)(*(S60D**)&DAT_00b43d14)->vfn_0x14();
    pi3 = (int *)((S60D*)pi3)->vfn_0x64();
    c1 = *(char *)(arg2 + *(int *)(*pi3 + arg1 * 0xc));
    if (c1 != '\0')
    {
        return (int)c1;
    }
    i4 = (*(S60D**)&DAT_00b43cec)->vfn_0x174();
    i5 = (*(S60D**)&DAT_00b43cec)->vfn_0x178();
    i6 = 0;
    b2 = false;
    i9 = 0;
    while ((i9 < 4 || ((i9 < 8 && (b2)))))
    {
        i7 = ((int*)&DAT_00aa7858)[i9] + arg1;
        i8 = ((int*)&DAT_00aa7878)[i9] + arg2;
        if ((((-1 < i7) && (i7 < i4)) && (-1 < i8)) &&
       ((i8 < i5 &&
        (i7 = (int)*(char *)(*(int *)(*pi3 + i7 * 0xc) + i8),
        ((int*)&DAT_00aa76e8)[i7] < ((int*)&DAT_00aa76e8)[i6]))))
        {
            i6 = i7;
        }
        if (3 == i9 && (((i6 == 0 || (i6 == 7)) || (i6 == 0xe))))
        {
            b2 = true;
        }
        i9 = i9 + 1;
    }
    return i6;
}
#pragma code_seg()





