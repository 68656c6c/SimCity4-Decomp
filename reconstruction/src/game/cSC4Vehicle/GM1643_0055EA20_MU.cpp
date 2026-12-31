extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
extern float g4b_m1_0055EA20;
struct G4b_P_0055EA20 { char pad_u1[8]; float f8; float fc; char pad_0x10[0x18 - 0x10]; float f18; float f1c; };
struct G4b_O_0055EA20 { char pad_u2[0x28]; float f28; float f2c; char pad_0x30[0x7c - 0x30]; float f7c; float f80; char pad_0x84[0x228 - 0x84]; char b228; };
struct G4b_Tw_0055EA20 { float start, target, t, dur; float GetCurrent(); };
struct G4b_Sub_0055EA20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual bool Has(int); };
struct G4b_This_0055EA20 {
    virtual void vfn_0x00();
    G4b_Sub_0055EA20 sub; char pad_0x8[0x5c - 8]; float f5c; char pad_0x60[0x1a0 - 0x60]; G4b_Tw_0055EA20 tw;
    float Update(G4b_O_0055EA20* o, G4b_P_0055EA20* p, char a, char b, float dt);
};
#pragma code_seg(".text$0055EA20")
float G4b_This_0055EA20::Update(G4b_O_0055EA20* o, G4b_P_0055EA20* p, char a, char b, float dt)
{
    float speed = o->f2c;
    float maxv = p->f8;
    if (!b)
    {
        maxv = maxv * p->f18;
    }
    float minv = p->fc;
    if (!b)
    {
        minv = minv * p->f18;
    }
    if ((speed < 0.0f && o->b228) || (o->f2c == 0.0f && a))
    {
        float v = dt * o->f28 + speed;
        speed = v < minv ? minv : (v > maxv ? maxv : v);
    }
    else
    {
        float v = dt * o->f28 + speed;
        if (v < 0.0f)
        {
            v = 0.0f;
        }
        else
        {
            if (v > maxv)
            {
                v = maxv;
            }
        }
        speed = v;
    }
    if (o->f7c == g4b_m1_0055EA20 && o->f80 == g4b_m1_0055EA20)
    {
        if (speed > 0.0f)
        {
            speed = speed - p->f1c * (dt * 0.001f);
            if (speed < 0.0f)
            {
                speed = 0.0f;
            }
        }
        else
        {
            speed = speed + p->f1c * (dt * 0.001f);
            if (speed > 0.0f)
            {
                speed = 0.0f;
            }
        }
    }
    o->f2c = speed;
    float r = f5c;
    float ar = (float)fabs(r);
    if (ar > 0.2f)
    {
        if (b)
        {
            if ((speed < 0.0f) == (r < 0.0f))
            {
                speed = (4.0f - ar) * speed * 0.25f;
            }
        }
        else
        {
            if ((speed < 0.0f) == (r < 0.0f))
            {
                if (ar > 0.8f)
                {
                    speed = 0.0f;
                }
                else
                {
                    speed = (2.0f - ar) * speed * 0.5f;
                }
            }
        }
        speed = (ar * r * -0.0003f) * dt + speed;
    }
    if (sub.Has(0x4202))
    {
        if ((speed < 0.0f) != (o->f2c < 0.0f))
        {
            speed = 0.0f;
        }
    }
    if (!o->b228 && speed < 0.0f)
    {
        speed = 0.0f;
    }
    G4b_Tw_0055EA20* t = &tw;
    if (speed != t->target)
    {
        t->start = t->GetCurrent();
        t->target = speed;
        t->t = 0.0f;
        t->dur = 0.0f;
    }
    return speed;
}
#pragma code_seg()











