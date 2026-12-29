//@@block 007B5300
extern char PTR_00ab9630;
extern char PTR_00ab9618;
int __cdecl F1241_005e5620(int);
struct R1241_7B53 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual int f(); };
struct T1241_007b3bd0 { int m(); };
struct T1241_0090d990 { int m(); };
struct V1241_007B5300 { int m(int a0); };
#pragma code_seg(".text$007B5300")
int V1241_007B5300::m(int a0)
{
    *(int volatile*)this =(int)&PTR_00ab9630;
    *(int volatile*)((char*)this + 4) =(int)&PTR_00ab9618;
    int p40 = *(int volatile*)((char*)this + 64);
    if (p40) {
        int r3 = ((R1241_7B53*)p40)->f();
    }
    int r4 = ((T1241_007b3bd0*)((char*)this + 12))->m();
    int r5 = ((T1241_0090d990*)((char*)this + 4))->m();
    if ((a0 & 1)) {
        int r6 = F1241_005e5620((int)this);
    }
    return (int)this;
}
#pragma code_seg()





