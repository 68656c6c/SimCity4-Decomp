//@@block 004FC910
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct DP_E_004FC910 { float v[18]; };
struct Grp_E_004FC910 { DP_E_004FC910* GetDriveParams(); };
struct Tmpl_E_004FC910 { char pad_0xad[0xc]; Grp_E_004FC910* grp; char pad_0xad2[0x50]; DP_E_004FC910* dp; };
struct Air_E_004FC910 { V64 V1 V1 V1 virtual Tmpl_E_004FC910* GetTemplate_004FC910(); void Load(); };
#define FM_004FC910(o) (*(float*)((char*)this + (o)))
#pragma code_seg(".text$004FC910")
void Air_E_004FC910::Load()
{
    Tmpl_E_004FC910* t = GetTemplate_004FC910();
    DP_E_004FC910* d;
    if (t != 0 && ((d = t->dp) != 0 || (t->grp != 0 && (d = t->grp->GetDriveParams()) != 0)))
    {
        struct F1_E_004FC910 { float v; };
        struct { float a, b; F1_E_004FC910 c; float g; } L;
        float f;
        f = d->v[0];
        if (f == 0.0f)
        {
            f = 100.0f;
        }
        FM_004FC910(0x24c) = f;
        f = d->v[1];
        if (f == 0.0f)
        {
            f = 1.0f;
        }
        FM_004FC910(0x250) = f;
        f = d->v[2] * 1000.0f;
        if (f == 0.0f)
        {
            f = 25.0f;
        }
        FM_004FC910(0x254) = f;
        f = d->v[3] * 1000.0f;
        if (f == 0.0f)
        {
            f = 150.0f;
        }
        FM_004FC910(0x258) = f;
        f = d->v[4];
        if (f == 0.0f)
        {
            f = 0.2617994f;
        }
        L.a = f;
        FM_004FC910(0x274) = f;
        f = d->v[6];
        if (f == 0.0f)
        {
            f = 0.7853982f;
        }
        L.b = f;
        FM_004FC910(0x278) = f;
        f = d->v[8];
        if (f == 0.0f)
        {
            f = 0.5235988f;
        }
        L.c.v = f;
        FM_004FC910(0x27c) = f;
        float e = d->v[10];
        if (e == 0.0f)
        {
            e = 10000.0f;
        }
        FM_004FC910(0x280) = e;
        f = d->v[12];
        if (f == 0.0f)
        {
            f = 0.4f;
        }
        L.g = f;
        FM_004FC910(0x284) = f;
        f = d->v[5];
        if (f == 0.0f)
        {
            f = L.a * 0.25f;
        }
        FM_004FC910(0x25c) = f;
        f = d->v[7];
        if (f == 0.0f)
        {
            f = L.b * 0.5f;
        }
        FM_004FC910(0x260) = f;
        f = d->v[9];
        if (f == 0.0f)
        {
            f = L.c.v * 0.083333336f;
        }
        FM_004FC910(0x264) = f;
        L.c = *(F1_E_004FC910*)&d->v[11];
        if (L.c.v != 0.0f)
        {
            e = L.c.v;
        }
        FM_004FC910(0x268) = e;
        f = d->v[13];
        if (f == 0.0f)
        {
            f = L.g * 0.1f;
        }
        FM_004FC910(0x26c) = f;
        f = d->v[14];
        if (f == 0.0f)
        {
            f = 0.5235988f;
        }
        FM_004FC910(0x298) = f;
        f = d->v[15];
        if (f == 0.0f)
        {
            f = 0.08f;
        }
        FM_004FC910(0x29c) = f;
        f = d->v[16];
        if (f == 0.0f)
        {
            f = 0.68f;
        }
        FM_004FC910(0x2a0) = f;
        f = d->v[17];
        if (f == 0.0f)
        {
            f = 0.0f;
        }
        FM_004FC910(0x2a4) = f;
        return;
    }
    FM_004FC910(0x24c) = 100.0f;
    FM_004FC910(0x250) = 1.0f;
    FM_004FC910(0x254) = 25.0f;
    FM_004FC910(0x258) = 150.0f;
    FM_004FC910(0x274) = 0.2617994f;
    FM_004FC910(0x278) = 0.7853982f;
    FM_004FC910(0x27c) = 0.5235988f;
    FM_004FC910(0x280) = 10000.0f;
    FM_004FC910(0x284) = 0.4f;
    FM_004FC910(0x25c) = 0.06544985f;
    FM_004FC910(0x260) = 0.39269909f;
    FM_004FC910(0x264) = 0.043633234f;
    FM_004FC910(0x268) = 10000.0f;
    FM_004FC910(0x26c) = 0.04f;
    FM_004FC910(0x298) = 0.5235988f;
    FM_004FC910(0x29c) = 0.08f;
    FM_004FC910(0x2a0) = 0.68f;
    FM_004FC910(0x2a4) = 0.0f;
}
#pragma code_seg()


