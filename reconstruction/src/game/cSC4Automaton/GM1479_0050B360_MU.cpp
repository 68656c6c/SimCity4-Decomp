struct R18Tw_0050B360 { float cur; float tgt; float dur; int t; float GetCurrent(); };
struct R18Sub_0050B360 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void Fade(int, float); };
struct R18Obj_0050B360 { char p[0x110]; R18Sub_0050B360** b; R18Sub_0050B360** e; char pad_u1[0x98]; R18Tw_0050B360 tw; void SetFade(float, float); };
#pragma code_seg(".text$0050B360")
void R18Obj_0050B360::SetFade(float target, float dur)
{
    R18Tw_0050B360* p = &tw;
    if (target != p->tgt)
    {
        p->cur = p->GetCurrent();
        p->tgt = target;
        p->dur = dur;
        p->t = 0;
    }
    if (dur < 0.001f)
    {
        R18Sub_0050B360** it = b;
        for (; it != e; ++it)
        {
            if (*it)
            {
                if (target < 1.0f)
                {
                    (*it)->Fade(1, target);
                }
                else
                {
                    (*it)->Fade(0, 1.0f);
                }
            }
        }
    }
}
#pragma code_seg()




