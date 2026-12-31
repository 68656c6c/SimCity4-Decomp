typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
int FUN_00913c1a(...);
extern unsigned char DAT_00b43c9c;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b4e1dc;
extern unsigned char PTR_FUN_00aba118;
extern unsigned char PTR_FUN_00aba190;
extern unsigned char PTR_FUN_00aba420;
extern unsigned char PTR_FUN_00aba430;
extern unsigned char PTR_FUN_00aba68c;
extern unsigned char PTR_FUN_00aba700;
extern unsigned char PTR_FUN_00aba740;
extern unsigned char PTR_FUN_00aba770;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00aba3f8;
extern unsigned char PTR_PTR_00aba6c0;































#define P7B_(a,b) a##b
#define P7B(a,b) P7B_(a,b)
#define X1 virtual void P7B(x7bslot,__COUNTER__)();
#define X4 X1 X1 X1 X1
#define X16 X4 X4 X4 X4
struct R7B { virtual void v0(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void SetColor(int); };
struct G7B { X16 X16 X1 X1 virtual int Color(int, int, int); };
struct S7B { X16 X16 X16 X16 X16 X4 X4 X4 virtual void Refresh(); };
class cSC4WinTrendBar_007BEEB0
{
public:
  void SetArtwork(R7B *first, R7B *second);

  char unknown_0x00[0x4];
  S7B sub;
  char unknown_0x08[0xe8];
  R7B *unknown_0xf0;
  R7B *unknown_0xf4;
};

#pragma code_seg(".text$007BEEB0")
void cSC4WinTrendBar_007BEEB0::SetArtwork(R7B *first, R7B *second)
{
    R7B *n = first;
    R7B *old = unknown_0xf0;
    if (n != old)
    {
        if (n)
        {
            n->AddRef();
        }
        unknown_0xf0 = n;
        if (old)
        {
            old->Release();
        }
    }
    old = unknown_0xf4;
    n = second;
    if (n != old)
    {
        if (n)
        {
            n->AddRef();
        }
        unknown_0xf4 = n;
        if (old)
        {
            old->Release();
        }
    }
    if ((unknown_0xf4))
    {
        G7B * g = (G7B *)FUN_00913c1a();
        R7B * c_128 = *(R7B * *)&(unknown_0xf4);
        c_128->SetColor(g->Color(0xff, 0, 0xff));
    }
    sub.Refresh();
}



















































































#pragma code_seg()
#pragma code_seg()
