 typedef unsigned short wchar_t;
#define true 1
#define false 0
extern "C" __declspec(dllimport) int __stdcall FindCloseChangeNotification_005C0DC0(void *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle_005C0DC0(void *);
struct IV_005C0DC0 { virtual int s0_005C0DC0(); virtual void Lock(); virtual void Unlock(); };
struct Inner_005C0DC0 { char flag; char unknown_0x01[0xf]; IV_005C0DC0 iv; char unknown_0x14[4]; void *h18; void *h1c; };
struct Outer_005C0DC0 { char unknown_0x00[0x1c]; IV_005C0DC0 *p1c; char unknown_0x20[8]; Inner_005C0DC0 *in; void M_005c0d20_005C0DC0(); char Close(); };
#pragma code_seg(".text$005C0DC0")
char Outer_005C0DC0::Close()
{
    Inner_005C0DC0 *p = in;
    p->iv.Lock();
    if (p->flag != 0)
    {
        M_005c0d20_005C0DC0();
    }
    if (p->h18 != 0)
    {
        CloseHandle_005C0DC0(p->h18);
        p->h18 = 0;
    }
    if (p->h1c != 0)
    {
        FindCloseChangeNotification_005C0DC0(p->h1c);
        p->h1c = 0;
    }
    if (p1c != 0)
    {
        p1c->Unlock();
        p1c = 0;
    }
    p->iv.Unlock();
    return 1;
}
#pragma code_seg()




