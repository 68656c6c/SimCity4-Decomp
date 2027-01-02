typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
extern unsigned char DAT_00b43dd0;

/* mac: cSC4WinMiniMap::SetArea (mac 004006a6, fp) */

struct G1305R_7AB520 { virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct G1305H_7AB520 { char unknown_0x00[0xd8]; G1305R_7AB520 *p; void Init(); void F_0099c2c3(); };
#define G1305G_7AB520 (*(G1305R_7AB520 **)&DAT_00b43dd0)
#pragma code_seg(".text$007AB520")
void G1305H_7AB520::Init()
{
    G1305R_7AB520 *n = G1305G_7AB520;
    G1305R_7AB520 *old = p;
    if (G1305G_7AB520 != old)
    {
        if (G1305G_7AB520) G1305G_7AB520->AddRef();
        p = n;
        if (old) old->Release();
    }
    F_0099c2c3();
}
#pragma code_seg()




