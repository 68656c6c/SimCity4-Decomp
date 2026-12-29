//@@block 007B63D0
#ifndef VP_
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#endif
bool __cdecl A5_IsToggleKeySet(int k);
struct A5Win {
    V16 V4 V1 V1 V1 virtual void Refresh();
    V16 V4 V4 V4 V1 V1 V1 virtual void SetArea(int a, int b, int c, int d);
    V4 V1 V1 V1 virtual int Style(int a, int b);
    V64 V16 virtual void Notify(int a, unsigned id, int c);
    V4 V1 V1 virtual void S25c(int a); virtual void S260(unsigned char a); virtual void S264(int a); virtual void S268(int a);
    char pad_0x4[0x4c - 4]; int f4c; char pad_0x50[0x140 - 0x50]; unsigned char f140; unsigned char f141; char pad_0x142[2];
    int r1[4]; int r2[4];
    bool SetSizeInOut(unsigned char b);
};
#pragma code_seg(".text$007B63D0")
bool A5Win::SetSizeInOut(unsigned char b)
{
    if (b != f141) {
        f141 = b;
        Refresh();
        if (f141) {
            S260(f140);
            S25c(1);
            S264(0);
            S268(0);
            SetArea(r1[0], r1[1], r1[2], r1[3]);
        } else {
            if (A5_IsToggleKeySet(0x91)) S260(0);
            else S260(f140);
            S25c(1);
            S264(0);
            S268(0);
            SetArea(r2[0], r2[1], r2[2], r2[3]);
        }
        Notify(f4c, 0x9127484a, Style(f141, 0));
    }
    return true;
}
#pragma code_seg()
















